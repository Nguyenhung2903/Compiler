#ifndef V1_ROUTINE_INFO_H
#define V1_ROUTINE_INFO_H
#include "symtab.h"

/* Metadata riêng của backend: không thêm/sửa Opcode trong CodeBlock. */
typedef struct {
    char name[MAX_IDENT_LEN + 1];
    int entry, frameWords, paramCount, isFunction, parentEntry;
    unsigned char *referenceSlots;
} RoutineInfo;
extern RoutineInfo *v1Routines;
extern int v1RoutineCount;
void routinesCapture(const SymTab *table);
void routinesFree(void);
int routineFind(int entry);
#endif
