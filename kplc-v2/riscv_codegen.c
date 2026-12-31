#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "riscv_codegen.h"
#include "backend_analysis.h"
#include "stack_cache.h"
#include "peephole.h"

/* V2 kế thừa V1: nhận nguyên CodeBlock, thử gộp mẫu rồi fallback từng Opcode.
 * fp trỏ ô logic 0; các offset của Symbol Table vẫn tính theo WORD.
 * Bộ nhớ của toàn frame và spill được dành một lần, căn chỉnh 16 byte.
 */
static void base(FILE *f, int level) {
    fprintf(f, "    mv t0, fp\n");
    for (int i = 0; i < level; ++i) fprintf(f, "    lw t0, -12(t0)\n");
}
static void prologue(FILE *f, const RoutineInfo *r, int maxDepth) {
    int size = (4 * (r->frameWords + maxDepth) + 15) & ~15;
    if (r->parentEntry >= 0)
        fprintf(f, "\nkpl_proc_%s_%d:\n", r->name, r->entry);
    fprintf(f, "    mv t0, fp\n");
    nativeAddress(f, "sp", "sp", -size);
    nativeAddress(f, "fp", "sp", size-4);
    nativeStore(f, "t0", "fp", -4);
    nativeStore(f, "ra", "fp", -8);
    nativeStore(f, "a1", "fp", -12);
    /* a0 là địa chỉ đối số thứ nhất, các đối số tiếp theo đi xuống RAM.
     * Truyền qua vùng staging nên không bị giới hạn ở tám tham số.
     * VAR đã là địa chỉ byte; sao chép ô không làm mất ngữ nghĩa tham biến. */
    for (int i = 0; i < r->paramCount; ++i) {
        nativeLoad(f, "t1", "a0", -4*i);
        nativeStore(f, "t1", "fp", -4*(4+i));
    }
}
static void epilogue(FILE *f, int function) {
    if (function) nativeLoad(f, "a0", "fp", 0);
    nativeLoad(f, "ra", "fp", -8);
    nativeAddress(f, "sp", "fp", 4);
    nativeLoad(f, "fp", "fp", -4);
    fprintf(f, "    ret\n");
}
static void copyTo(FILE *f, const char *dest, const char *src) {
    /* Bỏ mv cùng thanh ghi để ví dụ LA/LC/LC/AD/ST còn đúng năm lệnh. */
    if (strcmp(dest, src))
        fprintf(f, "    mv %s, %s\n", dest, src);
}
/* Sinh phép toán hai ngôi: lấy hai toán hạng, tính và giữ lại một kết quả. */
static void binary(FILE *f, StackCache *c, Instruction in, const OperandState *s) {
    /* Đỉnh stack là vế phải; lấy đúng thứ tự để phép trừ/chia không bị đảo. */
    const char *right = cachePop(c, "t1");
    const char *left = cachePop(c, "t0");
    const char *dest = cachePush(c);
    /* s là trạng thái trước Opcode: kind=1 chỉ toán hạng chứa địa chỉ. */
    if (in.op == OP_AD && (s->kind[s->depth-2] || s->kind[s->depth-1])) {
        /* Chỉ số mảng của IR theo WORD, địa chỉ native đi xuống bộ nhớ.
         * Không được cộng trực tiếp chỉ số WORD vào con trỏ byte. */
        /* Tách địa chỉ và độ dời; tính địa chỉ phần tử = địa chỉ gốc - 4*độ dời. */
        const char *address = s->kind[s->depth-2] ? left : right;
        const char *index = s->kind[s->depth-2] ? right : left;
        fprintf(f, "    slli t2, %s, 2\n    sub %s, %s, t2\n", index, dest, address);
    } else {
        /* Phép toán số thông thường: chọn lệnh RISC-V tương ứng Opcode. */
        const char *op = "add";
        switch (in.op) {
        case OP_SB: op = "sub"; break;
        case OP_ML: op = "mul"; break;
        /* Kiểm tra mẫu số trước khi chia để giữ hành vi báo lỗi của KPL. */
        case OP_DV: op = "div"; fprintf(f, "    beq %s, zero, kpl_div_zero\n", right); break;
        /* XOR bằng 0 khi hai giá trị bằng nhau. */
        case OP_EQ: case OP_NE: op = "xor"; break;
        case OP_LT: case OP_GE: op = "slt"; break;
        /* Đảo hai vế để dùng slt tính trái > phải. */
        case OP_GT: case OP_LE: op = "slt"; {
            const char *swap = left; left = right; right = swap;
        } break;
        default: break;
        }
        /* Phát lệnh chính; các phép so sánh trả kết quả 0 hoặc 1. */
        fprintf(f, "    %s %s, %s, %s\n", op, dest, left, right);
        /* Chuyển kết quả XOR thành kết quả bằng/khác. */
        if (in.op == OP_EQ) fprintf(f, "    seqz %s, %s\n", dest, dest);
        if (in.op == OP_NE) fprintf(f, "    snez %s, %s\n", dest, dest);
        /* Đảo kết quả < thành >=, hoặc > thành <=. */
        if (in.op == OP_GE || in.op == OP_LE) fprintf(f, "    xori %s, %s, 1\n", dest, dest);
    }
    /* Nếu kết quả không có thanh ghi cache thì ghi xuống ô spill. */
    cacheCommit(c, dest);
}
/* Dùng kế hoạch đã phân tích để sinh RISC-V cho một main/hàm/thủ tục. */
static void emitRoutine(FILE *f, const CodeBlock *b, int index, const RoutinePlan *p) {
    /* Khởi tạo bộ quản lý toán hạng và phát lệnh cấp frame. */
    const RoutineInfo *r = &v1Routines[index];
    StackCache c; cacheInit(&c, f, r->frameWords, p->maxDepth);
    prologue(f, r, p->maxDepth);
    /* Thân routine nằm ngay sau prologue, không cần nhảy qua nhãn IR.
     * Chỉ những đích J/FJ thực sự mới cần nhãn trong hợp ngữ. */
    unsigned char *labels = calloc((size_t)b->codeSize, 1);
    if (!labels) { fprintf(stderr, "V1: không đủ bộ nhớ nhãn\n"); exit(EXIT_FAILURE); }
    for (int pc = p->body; pc <= p->end; ++pc)
        if (p->state[pc].depth >= 0 &&
            (b->code[pc].op == OP_J || b->code[pc].op == OP_FJ))
            labels[b->code[pc].q] = 1;
    /* Duyệt từng Opcode có thể chạy tới trong thân routine. */
    for (int pc = p->body; pc <= p->end; ++pc) {
        const OperandState *s = &p->state[pc];
        if (s->depth < 0) continue;
        if (p->target[pc]) {
            /* Đường đi thẳng ghi cache trước nhãn. Đường nhảy đã flush ở nguồn.
             * Nhờ vậy mọi đường vào nhãn đều đọc cùng những ô chuẩn trong frame. */
            cacheFlush(&c); cacheReset(&c, s->depth);
        }
        Instruction in = b->code[pc];
        if (labels[pc]) fprintf(f, "kpl_label_%d:\n", pc);
        /* a: thanh ghi chứa địa chỉ/toán hạng; v: giá trị; d: đích kết quả.
         * Đây là tên thanh ghi khi sinh mã, không phải giá trị lúc chạy. */
        if (c.depth != s->depth) {
            fprintf(stderr, "V2: sai độ sâu cache trước Opcode %d\n", pc); exit(EXIT_FAILURE);
        }
        int consumed = tryOptimize(f, b, p, &c, pc);
        if (consumed) {
            int next = pc + consumed;
            if (next <= p->end && p->state[next].depth >= 0 && c.depth != p->state[next].depth) {
                fprintf(stderr, "V2: mẫu tối ưu sai tác động stack tại Opcode %d\n", pc); exit(EXIT_FAILURE);
            }
            pc += consumed - 1;
            continue;
        }
        /* Không có mẫu an toàn: giữ nguyên cách sinh từng Opcode của V1. */
        const char *a, *v, *d;
        switch (in.op) {
        /* LC: chọn chỗ giữ hằng, sinh li; nếu hết cache thì ghi xuống ô spill. */
        case OP_LC:
            d = cachePush(&c); fprintf(f, "    li %s, %d\n", d, in.q); cacheCommit(&c, d); break;
        /* LA lấy địa chỉ; LV đọc nội dung ô. Offset WORD q đổi thành -4q byte. */
        case OP_LA: case OP_LV:
            d = cachePush(&c);
            if (in.p == 0) {
                if (in.op == OP_LA) nativeAddress(f, d, "fp", -4*in.q);
                else nativeLoad(f, d, "fp", -4*in.q);
            } else {
                /* Biến ở phạm vi ngoài: đi qua static link để tìm frame chứa nó. */
                base(f, in.p);
                if (in.op == OP_LA) nativeAddress(f, d, "t0", -4*in.q);
                else nativeLoad(f, d, "t0", -4*in.q);
            }
            cacheCommit(&c, d); break;
        /* LI: thay địa chỉ trên đỉnh bằng giá trị đọc qua địa chỉ đó. */
        case OP_LI:
            a = cachePop(&c, "t0"); d = cachePush(&c);
            nativeLoad(f, d, a, 0); cacheCommit(&c, d); break;
        /* ST: lấy giá trị trước, địa chỉ đích sau, rồi phát lệnh sw. */
        case OP_ST:
            v = cachePop(&c, "t0"); a = cachePop(&c, "t1"); nativeStore(f, v, a, 0); break;
        /* Hai toán hạng vào, một kết quả ra: số học hoặc so sánh. */
        case OP_AD: case OP_SB: case OP_ML: case OP_DV: case OP_EQ:
        case OP_NE: case OP_GT: case OP_LT: case OP_GE: case OP_LE:
            binary(f, &c, in, s); break;
        /* NEG đổi dấu đỉnh stack; CV giữ lại và tạo thêm một bản sao đỉnh. */
        case OP_NEG:
            a = cachePop(&c, "t0"); d = cachePush(&c);
            fprintf(f, "    neg %s, %s\n", d, a); cacheCommit(&c, d); break;
        case OP_CV:
            a = cachePop(&c, "t0"); d = cachePush(&c); copyTo(f, d, a); cacheCommit(&c, d);
            /* Nếu bản thứ nhất spill, d=t0 vẫn giữ giá trị để tạo bản thứ hai. */
            a = d; d = cachePush(&c); copyTo(f, d, a); cacheCommit(&c, d); break;
        /* INT đầu thân đã được prologue xử lý; các INT khác chỉ đổi độ sâu logic.
         * cacheResize flush trước khi đổi độ sâu, nên DCT không xóa đối số trong RAM. */
        case OP_INT:
            if (pc != p->body) cacheResize(&c, c.depth + in.q);
            break;
        case OP_DCT: cacheResize(&c, c.depth - in.q); break;
        /* CALL: cất cache, truyền vùng đối số và static link, rồi sinh jal. */
        case OP_CALL: {
            cacheFlush(&c);
            int callee = routineFind(in.q);
            /* DCT ngay trước CALL đã hạ độ sâu logic nhưng đối số còn ở RAM. */
            /* Bỏ qua bốn ô dành sẵn để a0 trỏ tới đối số đầu tiên. */
            nativeAddress(f, "a0", "fp", -4*(r->frameWords+c.depth+4));
            base(f, in.p);
            fprintf(f, "    mv a1, t0\n    jal ra, kpl_proc_%s_%d\n",
                    v1Routines[callee].name, in.q);
            /* Hàm trả kết quả qua a0: đưa kết quả trở lại stack toán hạng. */
            if (v1Routines[callee].isFunction) {
                d = cachePush(&c); copyTo(f, d, "a0"); cacheCommit(&c, d);
            }
            break;
        }
        /* Đồng bộ cache trước nhảy; FJ nhảy khi điều kiện bằng 0. */
        case OP_J:
            cacheFlush(&c); fprintf(f, "    j kpl_label_%d\n", in.q); break;
        case OP_FJ:
            a = cachePop(&c, "t0");
            /* Lưu điều kiện vào a2 vì flush có thể dùng t2 cho offset lớn. */
            copyTo(f, "a2", a); cacheFlush(&c);
            fprintf(f, "    beq a2, zero, kpl_label_%d\n", in.q); break;
        /* Nhập từ RARS: a7 chọn dịch vụ, a0 nhận dữ liệu rồi chuyển vào cache. */
        case OP_RI: case OP_RC:
            fprintf(f, "    li a7, %d\n    ecall\n", in.op == OP_RI ? 5 : 12);
            d = cachePush(&c); copyTo(f, d, "a0"); cacheCommit(&c, d); break;
        /* Xuất ra RARS: lấy toán hạng đưa vào a0 rồi gọi ecall. */
        case OP_WRI: case OP_WRC:
            a = cachePop(&c, "t0"); copyTo(f, "a0", a);
            fprintf(f, "    li a7, %d\n    ecall\n", in.op == OP_WRI ? 1 : 11); break;
        case OP_WLN: fprintf(f, "    li a0, 10\n    li a7, 11\n    ecall\n"); break;
        /* EP/EF khôi phục frame và trở về; HL dừng chương trình. */
        case OP_EP: epilogue(f, 0); break;
        case OP_EF: epilogue(f, 1); break;
        case OP_HL: fprintf(f, "    li a7, 10\n    ecall\n"); break;
        case OP_BP: fprintf(f, "    ebreak\n"); break;
        }
    }
    /* Giải phóng dữ liệu của compiler; không sinh thêm lệnh RISC-V. */
    free(labels);
    cacheFree(&c);
}


int riscvWriteCode(const CodeBlock *b, FILE *f) {
    peepholeReset();
    RoutinePlan *plans = calloc((size_t)v1RoutineCount, sizeof(*plans));
    if (!plans || !v1RoutineCount) { free(plans); return 0; }
    int ok = 1;
    /* Phân tích tất cả routine trước: xác định high-water mark để cấp frame. */
    for (int i = 0; i < v1RoutineCount; ++i)
        if (!planRoutine(b, i, &plans[i])) { ok = 0; break; }
    if (ok) {
        fprintf(f, ".data\nkpl_div_message: .asciz \"Loi: chia cho 0!\\n\"\n"
                   ".text\n.globl main\nmain:\n"
                   "    andi sp, sp, -16\n    li fp, 0\n    li a1, 0\n");
        for (int i = 0; i < v1RoutineCount; ++i) emitRoutine(f, b, i, &plans[i]);
        /* Chỉ phát handler khi chương trình có phép chia. */
        for (int i = 0; i < b->codeSize; ++i) if (b->code[i].op == OP_DV) {
            fprintf(f, "kpl_div_zero:\n    la a0, kpl_div_message\n    li a7, 4\n"
                       "    ecall\n    li a7, 10\n    ecall\n"); break;
        }
        ok = !ferror(f);
    }
    for (int i = 0; i < v1RoutineCount; ++i) planFree(&plans[i], b->codeSize);
    free(plans); return ok;
}
