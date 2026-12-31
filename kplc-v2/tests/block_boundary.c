/* CodeBlock nhỏ có nhánh nhảy vào giữa LC;LC;AD.
 * Không thể tạo tùy ý dạng này bằng một câu KPL, nên kiểm tra trực tiếp backend.
 * Bộ tối ưu phải từ chối gộp nhóm tại 6 vì Opcode 7 là đích J độc lập. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "codegen.h"
#include "routine_info.h"
#include "riscv_codegen.h"
#include "peephole.h"
extern SymTab *symtab;
int main(int argc, char **argv) {
    if (argc != 4) return 2;
    initSymTab();
    Object *program = createProgramObject("Boundary");
    enterBlock(program->progAttrs->scope);
    routinesCapture(symtab); cleanSymTab();
    CodeBlock *b = createCodeBlock(16);
    emitJ(b,1); emitINT(b,4); emitLC(b,atoi(argv[3])); emitFJ(b,6);
    emitLC(b,10); emitJ(b,7); emitLC(b,30); emitLC(b,20);
    emitAD(b); emitWRI(b); emitWLN(b); emitHL(b);
    Instruction before[12]; memcpy(before,b->code,sizeof(before));
    FILE *out = fopen(argv[1],"w");
    if (!out || !riscvWriteCode(b,out)) return 3;
    if (fclose(out)) return 4;
    out=fopen(argv[2],"wb");
    if (!out) return 5;
    saveCode(b,out); if (fclose(out)) return 6;
    const PeepholeStats *s=peepholeStats();
    int unchanged=memcmp(before,b->code,sizeof(before))==0;
    printf("unchanged=%d folds=%d immediate=%d\n",unchanged,s->constantFolds,s->immediate);
    int ok=unchanged && s->constantFolds==0 && s->immediate==1;
    routinesFree(); freeCodeBlock(b); return ok ? 0 : 7;
}
