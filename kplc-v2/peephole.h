#ifndef KPL_V2_PEEPHOLE_H
#define KPL_V2_PEEPHOLE_H
#include "backend_analysis.h"
#include "stack_cache.h"

/* Thống kê số nhóm và số Opcode được xử lý theo nhóm, không phải Opcode bị xóa. */
typedef struct {
    int groups, opcodes, constantFolds, immediate, strength;
    int memoryFusions, ioFusions, branchFusions;
} PeepholeStats;
void peepholeReset(void);
const PeepholeStats *peepholeStats(void);
void peepholeEnable(int enabled);
int tryOptimize(FILE *f, const CodeBlock *b, const RoutinePlan *p, StackCache *c, int pc);
#endif
