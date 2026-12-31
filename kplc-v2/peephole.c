#include <stdint.h>
#include <limits.h>
#include "peephole.h"

static int enabled = 1;
static PeepholeStats stats;
/* Xóa thống kê trước mỗi lần sinh mã. */
void peepholeReset(void) { stats = (PeepholeStats){0}; }
/* Lấy thống kê để tùy chọn -stats in ra sau khi biên dịch. */
const PeepholeStats *peepholeStats(void) { return &stats; }
/* Bật/tắt peephole; tắt để đối chiếu với cách sinh mã V1 (-no-opt). */
void peepholeEnable(int value) { enabled = value != 0; }

/* Chỉ gộp trong thân routine, không bỏ qua điểm nhập nhánh ở giữa nhóm.
 * Không sửa CodeBlock hoặc metadata; nhãn và chỉ số Opcode vẫn giữ nguyên. */
static int canOptimizeRange(const CodeBlock *b, const RoutinePlan *p, int pc, int count) {
    if (count <= 0 || pc < p->body || pc > p->end-count+1 || pc > b->codeSize-count) return 0;
    for (int i = 0; i < count; ++i)
        if (p->state[pc+i].depth < 0 || (i && p->target[pc+i])) return 0;
    return 1;
}
/* Kiểm tra đỉnh stack trước lệnh pc là giá trị, không phải địa chỉ. */
static int numericTop(const RoutinePlan *p, int pc) {
    const OperandState *s = &p->state[pc];
    return s->depth > 0 && !s->kind[s->depth-1];
}
/* Chỉ nhận ô thuộc frame hiện tại và offset WORD đổi sang byte không tràn int. */
static int localSlot(Instruction in) {
    return in.p == 0 && in.q >= 0 && in.q <= INT_MAX/4;
}
/* Diễn giải 32 bit kết quả thành số có dấu RV32, không gây tràn signed trong C. */
static int32_t bits32(uint32_t n) {
    return n <= INT32_MAX ? (int32_t)n : (int32_t)((int64_t)n-INT64_C(4294967296));
}
/* Tính trước a op b cho cộng/trừ/nhân/chia hằng; trả 1 khi tính được.
 * Dùng unsigned để tránh tràn signed; chia 0 hoặc INT_MIN/-1 trả 0 để dùng V1. */
static int foldPair(enum OpCode op, int32_t a, int32_t b, int32_t *result) {
    switch (op) {
    case OP_AD: *result = bits32((uint32_t)a+(uint32_t)b); return 1;
    case OP_SB: *result = bits32((uint32_t)a-(uint32_t)b); return 1;
    case OP_ML: *result = bits32((uint32_t)a*(uint32_t)b); return 1;
    case OP_DV:
        if (!b || (a == INT32_MIN && b == -1)) return 0;
        *result = a/b; return 1;
    default: return 0;
    }
}
/* Sinh một hằng vào stack cache; cacheCommit ghi spill nếu hết thanh ghi. */
static void pushConstant(FILE *f, StackCache *c, int32_t value) {
    const char *dest = cachePush(c);
    fprintf(f, "    li %s, %d\n", dest, (int)value); cacheCommit(c, dest);
}

/* Ưu tiên mẫu dài: LA;LC;LC;op;ST, rồi các mẫu truy cập/ghi bộ nhớ.
 * Ghi thẳng vào offset của biến, không cần thanh ghi riêng giữ địa chỉ đích.
 * Các nhóm này có hiệu ứng stack bằng 0, nên giữ nguyên cache bên dưới.
 * t0 và a0 là scratch/IO, không nằm trong cache t3-t6.
 * Trả số Opcode đã xử lý; không khớp an toàn thì trả 0. */
static int tryMemoryFusion(FILE *f, const CodeBlock *b, const RoutinePlan *p, StackCache *c, int pc) {
    Instruction first = b->code[pc];
    if (first.op != OP_LA || !localSlot(first)) return 0;
    int offset = -4*first.q;
    if (canOptimizeRange(b, p, pc, 5)) {
        const Instruction *x = &b->code[pc]; int32_t result;
        if (x[1].op == OP_LC && x[2].op == OP_LC && x[4].op == OP_ST &&
            foldPair(x[3].op, x[1].q, x[2].q, &result)) {
            fprintf(f, "    li t0, %d\n", (int)result); nativeStore(f, "t0", "fp", offset);
            ++stats.constantFolds; ++stats.memoryFusions; return 5;
        }
    }
    if (canOptimizeRange(b, p, pc, 4)) {
        const Instruction *x = &b->code[pc];
        if (x[1].op == OP_LV && localSlot(x[1]) && x[2].op == OP_LI &&
            x[3].op == OP_ST && p->state[pc+2].kind[p->state[pc+2].depth-1]) {
            nativeLoad(f, "t0", "fp", -4*x[1].q);
            nativeLoad(f, "t0", "t0", 0); nativeStore(f, "t0", "fp", offset);
            ++stats.memoryFusions; return 4;
        }
        if (x[1].op == OP_LC && x[2].op == OP_NEG && x[3].op == OP_ST) {
            int32_t result = bits32(0u-(uint32_t)x[1].q);
            fprintf(f, "    li t0, %d\n", (int)result); nativeStore(f, "t0", "fp", offset);
            ++stats.constantFolds; ++stats.memoryFusions; return 4;
        }
    }
    if (!canOptimizeRange(b, p, pc, 3)) return 0;
    Instruction value = b->code[pc+1];
    if (b->code[pc+2].op != OP_ST) return 0;
    if (value.op == OP_LC) {
        fprintf(f, "    li t0, %d\n", value.q); nativeStore(f, "t0", "fp", offset);
    } else if (value.op == OP_LV && localSlot(value) && numericTop(p, pc+2)) {
        nativeLoad(f, "t0", "fp", -4*value.q); nativeStore(f, "t0", "fp", offset);
    } else if (value.op == OP_RI || value.op == OP_RC) {
        fprintf(f, "    li a7, %d\n    ecall\n", value.op == OP_RI ? 5 : 12);
        nativeStore(f, "a0", "fp", offset);
    } else return 0;
    (void)c; ++stats.memoryFusions; return 3;
}

/* LC/LV rồi WRI/WRC: đưa thẳng giá trị vào a0, không tạo toán hạng tạm.
 * Không đổi cache bên dưới; khớp trả 2, không khớp trả 0. */
static int tryIOFusion(FILE *f, const CodeBlock *b, const RoutinePlan *p, int pc) {
    if (!canOptimizeRange(b, p, pc, 2)) return 0;
    Instruction value = b->code[pc], output = b->code[pc+1];
    if (output.op != OP_WRI && output.op != OP_WRC) return 0;
    if (value.op == OP_LC) fprintf(f, "    li a0, %d\n", value.q);
    else if (value.op == OP_LV && localSlot(value) && numericTop(p, pc+1))
        nativeLoad(f, "a0", "fp", -4*value.q);
    else return 0;
    fprintf(f, "    li a7, %d\n    ecall\n", output.op == OP_WRI ? 1 : 11);
    ++stats.ioFusions; return 2;
}
/* Gộp LC;LC;phép toán hoặc LC;NEG thành một kết quả hằng đưa vào cache.
 * Trả 3 hoặc 2 Opcode đã xử lý; không gộp được thì trả 0. */
static int tryConstantFolding(FILE *f, const CodeBlock *b, const RoutinePlan *p, StackCache *c, int pc) {
    if (b->code[pc].op != OP_LC) return 0;
    int32_t result;
    if (canOptimizeRange(b, p, pc, 3) && b->code[pc+1].op == OP_LC &&
        foldPair(b->code[pc+2].op, b->code[pc].q, b->code[pc+1].q, &result)) {
        pushConstant(f, c, result); ++stats.constantFolds; return 3;
    }
    if (canOptimizeRange(b, p, pc, 2) && b->code[pc+1].op == OP_NEG) {
        result = bits32(0u-(uint32_t)b->code[pc].q);
        pushConstant(f, c, result); ++stats.constantFolds; return 2;
    }
    return 0;
}

/* LC k;AD/SB: thay li+add/sub bằng addi, chỉ khi vế trái là giá trị.
 * Immediate phải trong [-2048,2047]; giữ đúng reload/spill qua StackCache V1.
 * Khớp trả 2 Opcode, không khớp trả 0. */
static int tryImmediateOptimization(FILE *f, const CodeBlock *b, const RoutinePlan *p, StackCache *c, int pc) {
    if (!canOptimizeRange(b, p, pc, 2) || b->code[pc].op != OP_LC || !numericTop(p, pc)) return 0;
    enum OpCode op = b->code[pc+1].op;
    if (op != OP_AD && op != OP_SB) return 0;
    int64_t value = b->code[pc].q;
    if (op == OP_SB) value = -value;
    if (value < -2048 || value > 2047) return 0;
    const char *left = cachePop(c, "t0"), *dest = cachePush(c);
    fprintf(f, "    addi %s, %s, %d\n", dest, left, (int)value);
    cacheCommit(c, dest); ++stats.immediate; return 2;
}
/* Gộp LC 2^n;ML thành slli khi hằng dương >=2 và vế trái là giá trị.
 * Không đổi phép chia; khớp trả 2 Opcode, không khớp trả 0. */
static int tryStrengthReduction(FILE *f, const CodeBlock *b, const RoutinePlan *p, StackCache *c, int pc) {
    if (!canOptimizeRange(b, p, pc, 2) || b->code[pc].op != OP_LC ||
        b->code[pc+1].op != OP_ML || !numericTop(p, pc) || b->code[pc].q <= 1) return 0;
    uint32_t value = (uint32_t)b->code[pc].q;
    if (value & (value-1)) return 0;
    int shift = 0; while ((value >>= 1) != 0) ++shift;
    const char *left = cachePop(c, "t0"), *dest = cachePush(c);
    fprintf(f, "    slli %s, %s, %d\n", dest, left, shift);
    cacheCommit(c, dest); ++stats.strength; return 2;
}

/* Chỉ gộp nhánh trong routine nhỏ: chặn trên bảo thủ 64+4*p lệnh máy cho
 * mỗi Opcode (cache chỉ có 4 thanh ghi, mỗi static-link một lw).
 * Tổng <=4000 byte bảo đảm nhánh B-type không vượt signed 13 bit.
 * Routine lớn tự động dùng nhánh V1, không phỏng đoán khoảng cách nhãn. */
static int shortRoutine(const CodeBlock *b, const RoutinePlan *p) {
    int64_t bytes = 0;
    for (int i = p->body; i <= p->end; ++i) {
        if (b->code[i].p < 0) return 0;
        bytes += 4*(INT64_C(64)+4*(int64_t)b->code[i].p);
        if (bytes > 4000) return 0;
    }
    return 1;
}
/* Gộp so sánh;FJ thành nhánh khi điều kiện sai, bỏ bước tạo kết quả 0/1.
 * Chỉ dùng hai giá trị và routine trong tầm nhảy; vẫn flush toán hạng còn lại.
 * Khớp trả 2 Opcode, không khớp trả 0. */
static int tryBranchFusion(FILE *f, const CodeBlock *b, const RoutinePlan *p, StackCache *c, int pc) {
    if (!canOptimizeRange(b, p, pc, 2) || b->code[pc+1].op != OP_FJ || !shortRoutine(b, p)) return 0;
    const OperandState *s = &p->state[pc];
    if (s->depth < 2 || s->kind[s->depth-2] || s->kind[s->depth-1]) return 0;
    const char *branch;
    switch (b->code[pc].op) {
    case OP_LT: case OP_GT: branch = "bge"; break;
    case OP_LE: case OP_GE: branch = "blt"; break;
    case OP_EQ: branch = "bne"; break;
    case OP_NE: branch = "beq"; break;
    default: return 0;
    }
    const char *right = cachePop(c, "t1"), *left = cachePop(c, "t0");
    /* Flush chỉ dùng t2 làm scratch, không đè left/right (t0/t1 hoặc t3-t6). */
    cacheFlush(c);
    if (b->code[pc].op == OP_GT || b->code[pc].op == OP_LE) {
        const char *swap = left; left = right; right = swap;
    }
    fprintf(f, "    %s %s, %s, kpl_label_%d\n", branch, left, right, b->code[pc+1].q);
    ++stats.branchFusions; return 2;
}

/* Hàm điều phối: thử các nhóm mẫu và trả số Opcode đã sinh mã thay thế.
 * Mọi điều kiện phải được kiểm tra trước khi phát lệnh hoặc sửa cache.
 * Mẫu dài/cụ thể đi trước; trả 0 để emitter dùng nguyên logic V1 nếu không khớp. */
int tryOptimize(FILE *f, const CodeBlock *b, const RoutinePlan *p, StackCache *c, int pc) {
    if (!enabled) return 0;
    int count = tryMemoryFusion(f, b, p, c, pc);
    if (!count) count = tryIOFusion(f, b, p, pc);
    if (!count) count = tryConstantFolding(f, b, p, c, pc);
    if (!count) count = tryImmediateOptimization(f, b, p, c, pc);
    if (!count) count = tryStrengthReduction(f, b, p, c, pc);
    if (!count) count = tryBranchFusion(f, b, p, c, pc);
    if (count) { ++stats.groups; stats.opcodes += count; }
    return count;
}
