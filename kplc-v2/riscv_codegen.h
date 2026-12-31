#ifndef V1_RISCV_CODEGEN_H
#define V1_RISCV_CODEGEN_H
#include <stdio.h>
#include "instructions.h"
/* Backend nhận nguyên CodeBlock của frontend KPL. */
int riscvWriteCode(const CodeBlock *block, FILE *out);
#endif
