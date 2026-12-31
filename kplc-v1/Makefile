# Chỉ build compiler C; không tự chạy chương trình KPL hay RARS.
CC = cc
CFLAGS = -std=c11 -Wall -Wextra -O2

# Mỗi file .c tạo một .o; file .d ghi các phụ thuộc header để make biết cần build lại.
SOURCES = main.c parser.c symtab.c semantics.c debug.c instructions.c codegen.c \
          riscv_codegen.c routine_info.c backend_analysis.c stack_cache.c \
          scanner.c token.c reader.c charcode.c error.c
OBJECTS = $(SOURCES:.c=.o)
DEPS = $(SOURCES:.c=.d)

.PHONY: all clean
all: kplc

# Liên kết các module thành chương trình dòng lệnh kplc của V1.
kplc: $(OBJECTS)
	$(CC) $(LDFLAGS) $(OBJECTS) $(LDLIBS) -o $@

# -MMD -MP tạo phụ thuộc header; quy tắc này chỉ biên dịch, chưa liên kết.
%.o: %.c
	$(CC) $(CPPFLAGS) $(CFLAGS) -MMD -MP -c $< -o $@

-include $(DEPS)

# Xóa sản phẩm build; giữ mã nguồn, ví dụ KPL và file .s đã sinh.
clean:
	rm -f $(OBJECTS) $(DEPS) kplc
