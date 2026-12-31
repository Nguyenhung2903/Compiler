#ifndef V1_STACK_CACHE_H
#define V1_STACK_CACHE_H
#include <stdio.h>

/* Mỗi toán hạng có một ô chuẩn trong frame. Thanh ghi chỉ là cache của ô đó.
 * regAt[i] = -1: giá trị ở ô nhớ; 0..3: ở t3..t6.
 * Với giá trị vừa tạo, ô nhớ chỉ hợp lệ sau khi spill/flush.
 */
typedef struct {
    FILE *out;
    int frameWords, depth, capacity;
    int *regAt;
    unsigned char used[4];
} StackCache;
void cacheInit(StackCache *c, FILE *out, int frameWords, int capacity);
void cacheFree(StackCache *c);
void cacheReset(StackCache *c, int depth);
const char *cachePush(StackCache *c);
void cacheCommit(StackCache *c, const char *reg);
const char *cachePop(StackCache *c, const char *scratch);
void cacheFlush(StackCache *c);
void cacheResize(StackCache *c, int depth);
/* Các helper xử lý cả offset vượt immediate 12 bit. t2 là scratch riêng. */
void nativeAddress(FILE *out, const char *dest, const char *base, int offset);
void nativeLoad(FILE *out, const char *dest, const char *base, int offset);
void nativeStore(FILE *out, const char *src, const char *base, int offset);
#endif
