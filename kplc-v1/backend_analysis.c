#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <limits.h>
#include "backend_analysis.h"

static int fail(int pc, const char *s) {
    fprintf(stderr, "V1: CodeBlock không hợp lệ tại L%d: %s\n", pc, s); return 0;
}
static int lexicalOwner(int r, int level) {
    while (level-- > 0 && r >= 0) r = routineFind(v1Routines[r].parentEntry);
    return r;
}
static int merge(RoutinePlan *p, int pc, int depth, unsigned char *kind,
                 int *queue, int *tail) {
    if (pc < p->body || pc > p->end) return fail(pc, "nhảy ra ngoài thân routine");
    OperandState *s = &p->state[pc];
    if (s->depth >= 0) {
        if (s->depth != depth || (depth && memcmp(s->kind, kind, (size_t)depth)))
            return fail(pc, "hai nhánh có stack không tương thích");
        return 1;
    }
    s->depth = depth;
    if (depth) {
        s->kind = malloc((size_t)depth);
        if (!s->kind) return fail(pc, "không đủ bộ nhớ");
        memcpy(s->kind, kind, (size_t)depth);
    }
    queue[(*tail)++] = pc;
    if (depth > p->maxDepth) p->maxDepth = depth;
    return 1;
}
/*
 * Phân tích mã ngăn xếp của main, hàm hoặc thủ tục trước khi sinh RISC-V.
 * Tính số ô tạm cần tối đa và kiểm tra stack tại các điểm nhập nhánh.
 * Kết quả lưu vào p để backend cấp đủ frame và quản lý cache.
 * Chỉ phân tích mã, chưa chạy chương trình. Trả 1 nếu thành công, 0 nếu lỗi.
 */
int planRoutine(const CodeBlock *b, int routine, RoutinePlan *p) {
    /* Lấy metadata và tìm thân routine qua lệnh J bỏ qua phần khai báo. */
    memset(p, 0, sizeof(*p));
    RoutineInfo *r = &v1Routines[routine];
    if (r->entry < 0 || r->entry >= b->codeSize || b->code[r->entry].op != OP_J)
        return fail(r->entry, "thiếu nhảy qua khai báo");
    p->body = b->code[r->entry].q; p->end = p->body;
    if (p->body < 0 || p->body >= b->codeSize || b->code[p->body].op != OP_INT ||
        b->code[p->body].q != r->frameWords) return fail(p->body, "thiếu INT của frame");
    /* Thân kết thúc bằng EP (thủ tục), EF (hàm) hoặc HL (main). */
    while (p->end < b->codeSize && b->code[p->end].op != OP_EP &&
           b->code[p->end].op != OP_EF && b->code[p->end].op != OP_HL) ++p->end;
    if (p->end >= b->codeSize) return fail(p->body, "thiếu lệnh kết thúc");
    /* state lưu stack trước mỗi lệnh; target đánh dấu điểm cần đồng bộ cache.
     * queue chứa các vị trí lệnh còn phải phân tích. */
    p->state = calloc((size_t)b->codeSize, sizeof(*p->state));
    p->target = calloc((size_t)b->codeSize, 1);
    int *queue = malloc((size_t)b->codeSize * sizeof(int));
    /* Giới hạn độ sâu để phép tính kích thước frame không tràn int. */
    int limit = INT_MAX / 8 - r->frameWords;
    unsigned char *k = NULL;
    int head = 0, tail = 0, ok = 0;
    if (!p->state || !p->target || !queue) goto done;
    /* depth=-1: chưa được duyệt. Bắt đầu thân với stack toán hạng rỗng. */
    for (int i = 0; i < b->codeSize; ++i) p->state[i].depth = -1;
    p->target[p->body] = 1;
    if (!merge(p, p->body, 0, NULL, queue, &tail)) goto done;
    
    while (head < tail) {
        /* Lấy một lệnh cần phân tích và sao chép trạng thái stack đầu vào.
         * d là độ sâu; k[i]=0 là giá trị, k[i]=1 là địa chỉ. */
        int pc = queue[head++], d = p->state[pc].depth;
        Instruction in = b->code[pc];
        int grow = in.op == OP_INT && pc != p->body ? in.q : 1;
        if (grow < 0 || d > limit - grow) { fail(pc, "stack quá lớn"); goto done; }
        free(k); k = malloc((size_t)(d + grow + 1));
        if (!k) { fail(pc, "không đủ bộ nhớ"); goto done; }
        if (d) memcpy(k, p->state[pc].kind, (size_t)d);
        /* Kiểm tra stack có đủ toán hạng cho lệnh hiện tại không. */
        int need = 0;
        switch (in.op) {
        case OP_ST: case OP_AD: case OP_SB: case OP_ML: case OP_DV:
        case OP_EQ: case OP_NE: case OP_GT: case OP_LT: case OP_GE: case OP_LE: need = 2; break;
        case OP_LI: case OP_NEG: case OP_CV: case OP_FJ: case OP_WRI: case OP_WRC: need = 1; break;
        case OP_DCT: need = in.q; break;
        default: break;
        }
        if (need < 0 || d < need) { fail(pc, "stack thiếu toán hạng"); goto done; }
        /* Mô phỏng thay đổi số lượng và loại toán hạng, không tính giá trị thật. */
        switch (in.op) {
        case OP_LA: k[d++] = 1; break;
        case OP_LV: {
            /* Tìm frame chứa biến; tham số VAR chứa địa chỉ nên được đánh dấu 1. */
            int owner = lexicalOwner(routine, in.p);
            if (owner < 0 || in.q < 0 || in.q >= v1Routines[owner].frameWords) {
                fail(pc, "offset hoặc mức lồng không hợp lệ"); goto done;
            }
            k[d++] = v1Routines[owner].referenceSlots[in.q]; break;
        }
        case OP_LC: case OP_RI: case OP_RC: k[d++] = 0; break;
        case OP_LI: case OP_NEG: k[d-1] = 0; break;
        case OP_CV: k[d] = k[d-1]; ++d; break;
        case OP_AD:
            /* Số + số cho ra số; địa chỉ + độ dời cho ra địa chỉ. */
            if (k[d-2] && k[d-1]) { fail(pc, "cộng hai địa chỉ"); goto done; }
            k[d-2] = k[d-2] || k[d-1]; --d; break;
        case OP_SB: case OP_ML: case OP_DV: case OP_EQ: case OP_NE:
        case OP_GT: case OP_LT: case OP_GE: case OP_LE: k[d-2] = 0; --d; break;
        case OP_ST: d -= 2; break;
        case OP_WRI: case OP_WRC: case OP_FJ: --d; break;
        /* INT đầu thân thuộc frame cố định; INT khác vẫn dành ô trên stack. */
        case OP_INT: if (pc != p->body) { memset(k+d, 0, (size_t)in.q); d += in.q; } break;
        case OP_DCT: d -= in.q; break;
        case OP_CALL: {
            /* Kiểm tra vùng đối số đã chuẩn bị; hàm trả thêm một giá trị. */
            int callee = routineFind(in.q);
            if (callee < 0 || pc == p->body || b->code[pc-1].op != OP_DCT ||
                b->code[pc-1].q != 4 + v1Routines[callee].paramCount) {
                fail(pc, "CALL thiếu vùng đối số"); goto done;
            }
            if (v1Routines[callee].isFunction) k[d++] = 0;
            break;
        }
        case OP_EP: case OP_EF: case OP_HL: case OP_J: case OP_WLN: case OP_BP: break;
        default: fail(pc, "Opcode chưa được hỗ trợ"); goto done;
        }
        /* Ghi nhận độ sâu lớn nhất để dành đủ ô tạm trong frame. */
        if (d > p->maxDepth) p->maxDepth = d;
        /* Lệnh kết thúc routine không có đường đi tiếp. */
        if (in.op == OP_EP || in.op == OP_EF || in.op == OP_HL) continue;
        if (in.op == OP_J || in.op == OP_FJ) {
            /* Chuyển trạng thái tới đích nhảy; merge kiểm tra các đường vào khớp nhau. */
            if (!merge(p, in.q, d, k, queue, &tail)) goto done;
            p->target[in.q] = 1;
            if (in.op == OP_J) continue; /* J chỉ đi tới đích; FJ còn có đường đi thẳng. */
            if (pc + 1 <= p->end) p->target[pc+1] = 1;
        }
        /* Phân tích tiếp lệnh kế tiếp trên đường đi thẳng. */
        if (!merge(p, pc+1, d, k, queue, &tail)) goto done;
    }
    ok = 1;
done:
    /* Thu hồi dữ liệu làm việc; kết quả trong p được bên gọi giải phóng sau. */
    free(k); free(queue); return ok;
}
void planFree(RoutinePlan *p, int n) {
    if (p->state) for (int i = 0; i < n; ++i) free(p->state[i].kind);
    free(p->state); free(p->target); memset(p, 0, sizeof(*p));
}
