# KPL V1 — Stack Caching và Native Stack Frame

V1 dùng lại frontend KPL Complete để sinh **CodeBlock không đổi**, rồi dịch
Opcode sang RISC-V RV32IM cho RARS bằng backend mới. Parser không còn giữ
thanh ghi hay phát hợp ngữ trực tiếp. V0 ở `../kplc-complete` không bị sửa.

## Build và chạy thủ công

Từ thư mục `kplc-v1`:

```sh
make
./kplc examples/swap.kpl swap.s -dump
java -jar ../kplc-complete/rars1_6.jar swap.s
```

Nhập 3 và 7; kết quả mong đợi là 7 và 3, mỗi số một dòng.
Đã chạy đúng file Swap này với đầu vào 3, 7 trên máy ảo KPL và RARS cho V0/V1; cả ba đều in 7, 3.

- `-dump`: in mã trung gian KPL trong CodeBlock.
- `-dump-asm`: in hợp ngữ RISC-V được backend mới sinh ra.
- Có thể dùng cả hai tùy chọn cùng lúc.
- Đầu ra phải có đuôi `.s`; chạy bằng RARS, không dùng máy ảo `kplrun`.

Ví dụ chỉ xem hợp ngữ:

```sh
./kplc examples/swap.kpl swap.s -dump-asm
```

Đã build và chạy riêng Swap với đầu vào 3, 7. Hai backend sinh cùng 34 Opcode KPL.
RARS đo vùng .text: V0 716 byte, V1 hiện tại 272 byte (68 lệnh, đã bỏ ba lệnh nhảy thừa). Chưa kiểm thử toàn bộ các cấu trúc KPL.
Bản nguồn, hợp ngữ, dump, đầu ra và số đo mới nhất được lưu tại `slides/examples/swap_v0.*`,
`slides/examples/swap_v1.*` và `slides/examples/swap_current.commands.json`.
`learning/swap/` giữ bằng chứng lần chạy trước khi bỏ nhảy thừa (V1 284 byte).
Các số 5 lệnh/20 byte, 87,5%, 76,2% trong slide vẫn là phân tích đoạn minh họa,
không phải số đo toàn chương trình Swap.

## Kiến trúc mới

```text
KPL → scanner/parser/semantics → CodeBlock
                                 ↓
                       metadata từng routine
                                 ↓
                 phân tích CFG và độ sâu stack
                                 ↓
           backend RISC-V + Stack Cache + Native Frame
                                 ↓
                              file .s
```

Frontend dùng lại các cấu trúc KPL gốc: CONST, TYPE, biến, mảng, biểu thức,
IF/ELSE, WHILE, FOR ... TO, hàm, thủ tục và phạm vi lồng nhau. Backend có
nhánh sinh mã cho các Opcode tương ứng, bao gồm gọi đệ quy, tham trị và VAR.
Đây là phạm vi đã cài đặt, chưa phải danh sách trường hợp đã kiểm thử.
Không bổ sung SUM, gán đồng thời, gán cộng dồn hay FOR DOWNTO.
Mảng giữ cách đánh chỉ số của frontend gốc, không thêm kiểm tra biên runtime.

## Stack Caching

- `t3–t6` giữ tối đa bốn toán hạng/kết quả trung gian.
- `t0–t2` là scratch; `t2` cũng phục vụ các offset vượt immediate 12 bit.
- Mỗi phần tử stack có vị trí logic và ô nhớ chuẩn riêng trong frame.
- Push tìm thanh ghi còn trống; hết thanh ghi thì ghi phần tử mới xuống ô spill.
- Pop lấy đúng phần tử cuối, dù các phần tử RAM và thanh ghi xen kẽ nhau.
- Cache được ghi về các ô chuẩn trước lời gọi và trên các cạnh của CFG.
- Nhãn nhập nhánh bắt đầu với trạng thái bộ nhớ thống nhất.
- Không cập nhật `sp` mỗi lần push/pop toán hạng.

Ví dụ riêng `LA 0,4; LC 10; LC 20; AD; ST`, khi cache trống:

```asm
addi t3, fp, -16
li t4, 10
li t5, 20
add t4, t4, t5
sw t4, 0(t3)
```

Đây là khuôn mã suy ra từ cài đặt; chưa chạy compiler để trích đầu ra thực tế.

## Native Stack Frame

`fp` là địa chỉ byte của ô logic 0. Offset trong Symbol Table vẫn theo WORD:

```text
địa chỉ biến q = fp - 4*q
```

| q | Nội dung |
|---|---|
| 0 | Kết quả hàm |
| 1 | Liên kết động: fp của bên gọi |
| 2 | Địa chỉ quay về ra |
| 3 | Liên kết tĩnh: fp của phạm vi cha |
| 4 trở đi | Tham số, biến cục bộ, phần tử mảng |
| Sau frameWords | Ô chuẩn của stack toán hạng và vùng staging đối số |

Phân tích CFG tính độ sâu lớn nhất của stack, kể cả vùng dành sẵn cho lời gọi.
Kích thước frame là `align16(4*(frameWords + maxDepth))`. Khi vào routine,
`fp = sp_trước_cấp_frame - 4`; `sp` giảm toàn bộ kích thước frame một lần.
Khi trở về, `sp = fp + 4` và khôi phục fp cũ/ra. Biến của main cũng ở frame,
không còn đặt thành từng nhãn `.word` trong `.data` như V1 cũ.

Với `LV 0,4`, khi có thanh ghi cache trống, backend phát một lệnh:

```asm
lw t3, -16(fp)
```

Với `p > 0`, backend đi qua liên kết tĩnh tại `-12(fp)` trước khi truy cập.
Offset lớn được hạ thành `li` + `add` + `lw/sw`, không ép vào immediate 12 bit.

## Quy ước lời gọi riêng cho KPL

Đây là quy ước nội bộ giữa các routine do compiler sinh, không phải giao diện
truyền từng đối số qua a0–a7 của ABI C:

- `INT 4` dành bốn vị trí logic cho lời gọi; đối số được tính vào các ô tiếp theo.
- `DCT (4+n)` ghi cache xuống RAM rồi giảm độ sâu logic, không xóa đối số.
- `CALL` dùng `a0` truyền địa chỉ đối số đầu; các đối số tiếp theo cách nhau -4 byte.
- `a1` truyền fp của phạm vi cha để lập liên kết tĩnh.
- Callee sao chép các ô đối số vào q=4,5,... của frame riêng.
- VAR chứa địa chỉ byte của biến gốc; tham trị chứa bản sao giá trị.
- `EF` trả kết quả qua a0; caller đưa kết quả lên stack cache.
- Không giới hạn số đối số ở tám thanh ghi.
- Dịch vụ RARS dùng a0/a7 theo quy ước nhập/xuất của RARS.

Địa chỉ của mảng cũng là byte. Khi Opcode AD cộng một địa chỉ với độ dời WORD,
backend phát `address - 4*index`; phép cộng hai số nguyên vẫn là `add` thông thường.

## Các module

| Module | Vai trò |
|---|---|
| `parser`, `scanner`, `semantics`, `symtab` | Frontend gốc và kiểm tra kiểu |
| `instructions`, `codegen` | Sinh và lưu CodeBlock |
| `routine_info` | Sao chép metadata trước khi cleanSymTab |
| `backend_analysis` | Phân tích CFG, độ sâu và loại toán hạng |
| `stack_cache` | Cache t3–t6, spill, flush, helper offset byte |
| `riscv_codegen` | Hạ Opcode thành RISC-V và tạo frame/lời gọi |
| `main` | CLI, dump IR/hợp ngữ, xuất file sau khi backend thành công |

`legacy/direct-parser/swap.s` là đầu ra V1 cũ được giữ để tham khảo, không phải
đầu ra của backend mới. Các tài liệu slide cũ trong `slides/` cũng không dùng
làm bằng chứng kiểm thử. Nội dung tóm tắt cài đặt mới để cập nhật slide nằm ở
`slides/Mo_ta_trien_khai_V1.md`.
