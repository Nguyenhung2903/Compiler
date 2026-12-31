#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "parser.h"
#include "reader.h"
#include "codegen.h"
#include "riscv_codegen.h"
#include "routine_info.h"
extern CodeBlock *codeBlock;

/* Giữ -dump cho IR, thêm -dump-asm để xem hợp ngữ mà không mở file riêng. */
int main(int argc, char **argv) {
    int dump = 0, assembly = 0;
    if (argc < 3 || argc > 5) goto usage;
    for (int i = 3; i < argc; ++i) {
        if (!strcmp(argv[i], "-dump")) dump = 1;
        else if (!strcmp(argv[i], "-dump-asm")) assembly = 1;
        else goto usage;
    }
    const char *ext = strrchr(argv[2], '.');
    if (!ext || strcmp(ext, ".s") || !strcmp(argv[1], argv[2])) goto usage;
    initCodeBuffer();
    if (compile(argv[1]) == IO_ERROR) {
        fprintf(stderr, "Không đọc được mã nguồn KPL.\n");
        cleanCodeBuffer(); return EXIT_FAILURE;
    }
    /* Phát vào file tạm: lỗi phân tích backend không ghi đè đầu ra hiện có. */
    FILE *temp = tmpfile();
    int ok = temp && riscvWriteCode(codeBlock, temp);
    FILE *out = NULL;
    if (ok) {
        out = fopen(argv[2], "w"); ok = out != NULL;
        if (ok) {
            if (dump) printCodeBuffer();
            rewind(temp);
            int ch;
            while ((ch = fgetc(temp)) != EOF) {
                if (fputc(ch, out) == EOF) { ok = 0; break; }
                if (assembly) putchar(ch);
            }
            if (ferror(temp)) ok = 0;
            if (fclose(out) != 0) ok = 0;
        }
    }
    if (temp) fclose(temp);
    routinesFree(); cleanCodeBuffer();
    if (!ok) fprintf(stderr, "Không xuất được mã RISC-V V1.\n");
    return ok ? EXIT_SUCCESS : EXIT_FAILURE;
usage:
    fprintf(stderr, "Cách dùng: %s input.kpl output.s [-dump] [-dump-asm]\n", argv[0]);
    return EXIT_FAILURE;
}
