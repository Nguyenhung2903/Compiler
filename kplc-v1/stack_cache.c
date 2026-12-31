#include <stdlib.h>
#include <string.h>
#include "stack_cache.h"
/* Theo dõi toán hạng trong lúc biên dịch và phát lệnh khi cần đọc/ghi RAM. */
/* Bốn thanh ghi cache; t0/t1 là scratch, t2 hỗ trợ tính địa chỉ lớn. */
static const char *regs[] = {"t3", "t4", "t5", "t6"};
/* Immediate của addi và offset lw/sw có miền signed 12 bit. */
static int small(int offset) { return offset >= -2048 && offset <= 2047; }
/* Sinh mã tính địa chỉ d = b + offset; offset lớn cần li rồi add. */
void nativeAddress(FILE *f, const char *d, const char *b, int offset) {
    if (small(offset)) fprintf(f, "    addi %s, %s, %d\n", d, b, offset);
    else fprintf(f, "    li t2, %d\n    add %s, %s, t2\n", offset, d, b);
}
/* Đọc từ địa chỉ b + offset vào d; dùng t2 nếu offset không vừa lw. */
void nativeLoad(FILE *f, const char *d, const char *b, int offset) {
    if (small(offset)) fprintf(f, "    lw %s, %d(%s)\n", d, offset, b);
    else { nativeAddress(f, "t2", b, offset); fprintf(f, "    lw %s, 0(t2)\n", d); }
}
/* Ghi giá trị trong s vào địa chỉ b + offset. */
void nativeStore(FILE *f, const char *s, const char *b, int offset) {
    if (small(offset)) fprintf(f, "    sw %s, %d(%s)\n", s, offset, b);
    else { nativeAddress(f, "t2", b, offset); fprintf(f, "    sw %s, 0(t2)\n", s); }
}
/* Tạo bảng theo dõi đủ độ sâu đã phân tích; chưa cấp frame khi chạy. */
void cacheInit(StackCache *c, FILE *out, int frameWords, int capacity) {
    memset(c, 0, sizeof(*c)); c->out = out; c->frameWords = frameWords;
    c->capacity = capacity + 1; c->regAt = malloc((size_t)c->capacity * sizeof(int));
    if (!c->regAt) { fprintf(stderr, "V1: không đủ bộ nhớ cache\n"); exit(EXIT_FAILURE); }
    cacheReset(c, 0);
}
/* Chỉ giải phóng bảng theo dõi trong bộ nhớ compiler. */
void cacheFree(StackCache *c) { free(c->regAt); c->regAt = NULL; }
/* Đánh dấu mọi thanh ghi trống và các toán hạng nằm ở ô nhớ chuẩn.
 * Hàm này không ghi dữ liệu; cần flush trước nếu còn giá trị trong cache. */
void cacheReset(StackCache *c, int depth) {
    c->depth = depth; memset(c->used, 0, sizeof(c->used));
    for (int i = 0; i < c->capacity; ++i) c->regAt[i] = -1;
}
/* Thêm vị trí toán hạng, chọn thanh ghi trống; hết thì dùng t0 để tạo giá trị.
 * Bên gọi sinh lệnh tạo giá trị rồi gọi cacheCommit để hoàn tất. */
const char *cachePush(StackCache *c) {
    if (c->depth >= c->capacity) { fprintf(stderr, "V1: độ sâu cache không hợp lệ\n"); exit(EXIT_FAILURE); }
    int reg = -1;
    /* regAt giữ vị trí logic nên phần tử RAM/thanh ghi có thể xen kẽ.
     * Luôn pop theo chỉ số đỉnh, không theo số hiệu thanh ghi. */
    for (int i = 0; i < 4; ++i) if (!c->used[i]) { reg = i; break; }
    c->regAt[c->depth++] = reg;
    if (reg < 0) return "t0";
    c->used[reg] = 1; return regs[reg];
}
/* Nếu toán hạng vừa push không có thanh ghi cache, phát sw để spill.
 * Ô chuẩn của vị trí i là fp - 4*(frameWords+i); i ở đây bằng depth-1. */
void cacheCommit(StackCache *c, const char *reg) {
    if (c->regAt[c->depth - 1] < 0)
        nativeStore(c->out, reg, "fp", -4 * (c->frameWords + c->depth - 1));
}
/* Lấy toán hạng trên đỉnh. Nếu ở RAM, phát lw vào scratch do bên gọi chọn.
 * Nếu ở thanh ghi, trả tên và đánh dấu có thể tái sử dụng thanh ghi đó. */
const char *cachePop(StackCache *c, const char *scratch) {
    if (c->depth <= 0) { fprintf(stderr, "V1: lấy từ stack rỗng\n"); exit(EXIT_FAILURE); }
    int index = --c->depth, reg = c->regAt[index];
    c->regAt[index] = -1;
    if (reg >= 0) { c->used[reg] = 0; return regs[reg]; }
    nativeLoad(c->out, scratch, "fp", -4 * (c->frameWords + index)); return scratch;
}
/* Ghi toán hạng đang cache về đúng ô chuẩn, rồi đánh dấu thanh ghi trống.
 * Giữ nguyên độ sâu; toán hạng vốn ở RAM không cần ghi lại. */
void cacheFlush(StackCache *c) {
    for (int i = 0; i < c->depth; ++i) if (c->regAt[i] >= 0)
        nativeStore(c->out, regs[c->regAt[i]], "fp", -4 * (c->frameWords + i));
    cacheReset(c, c->depth);
}
/* Đồng bộ dữ liệu rồi đổi độ sâu logic theo INT/DCT. */
void cacheResize(StackCache *c, int depth) {
    /* INT/DCT cũng dùng cho staging đối số: ghi trước rồi mới đổi độ sâu.
     * DCT không xóa dữ liệu RAM; CALL vẫn đọc được các đối số vừa chuẩn bị. */
    cacheFlush(c); cacheReset(c, depth);
}
