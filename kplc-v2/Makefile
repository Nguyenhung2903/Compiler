# Chỉ build compiler C; không tự chạy chương trình KPL hay RARS.
CC = cc
CFLAGS = -std=c11 -Wall -Wextra -O2

# Mỗi file .c tạo một .o; file .d ghi các phụ thuộc header để make biết cần build lại.
SOURCES = main.c parser.c symtab.c semantics.c debug.c instructions.c codegen.c \
          riscv_codegen.c routine_info.c backend_analysis.c stack_cache.c peephole.c \
          scanner.c token.c reader.c charcode.c error.c
OBJECTS = $(SOURCES:.c=.o)
DEPS = $(SOURCES:.c=.d)

.PHONY: all clean test
all: kplc

# Liên kết các module thành chương trình dòng lệnh kplc của V2.
kplc: $(OBJECTS)
	$(CC) $(LDFLAGS) $(OBJECTS) $(LDLIBS) -o $@

# -MMD -MP tạo phụ thuộc header; quy tắc này chỉ biên dịch, chưa liên kết.
%.o: %.c
	$(CC) $(CPPFLAGS) $(CFLAGS) -MMD -MP -c $< -o $@

-include $(DEPS)

# Xóa sản phẩm build; giữ mã nguồn, ví dụ KPL và file .s đã sinh.
clean:
	rm -f $(OBJECTS) $(DEPS) kplc

# Thực thi RARS và đối chiếu V0/V1/V2, chỉ chạy khi gọi make test.
test: kplc
	python3 tests/run_regression.py
