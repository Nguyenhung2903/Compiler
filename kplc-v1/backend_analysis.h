#ifndef V1_BACKEND_ANALYSIS_H
#define V1_BACKEND_ANALYSIS_H
#include "routine_info.h"

/* Phân tích CFG trước khi phát mã: mỗi nhãn có độ sâu và loại toán hạng chuẩn.
 * kind=1 là địa chỉ byte, kind=0 là số nguyên/ký tự/ô dành sẵn.
 * Phân biệt này cần cho AD khi tính chỉ số mảng theo WORD của KPL.
 */
typedef struct { int depth; unsigned char *kind; } OperandState;
typedef struct {
    int body, end, maxDepth;
    OperandState *state;
    unsigned char *target;
} RoutinePlan;
int planRoutine(const CodeBlock *block, int routine, RoutinePlan *plan);
void planFree(RoutinePlan *plan, int codeSize);
#endif
