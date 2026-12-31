# KPL V2 — Peephole Optimization & Instruction Selection

V2 hiện tại kế thừa backend V1 và **giữ nguyên CodeBlock**. Nó nhận diện những
nhóm Opcode liên tiếp, sinh nhóm lệnh RISC-V ngắn hơn rồi bỏ qua các Opcode
đã xử lý. Không sửa/xóa Instruction trong CodeBlock gốc, không dùng Direct Code
Generation, Operand Descriptor, TAC hay SSA.

```text
KPL → frontend → CodeBlock → metadata + phân tích stack/nhánh
    → nhận diện mẫu → chọn lệnh tối ưu hoặc fallback V1 → RISC-V RV32IM
```

V0 (`../kplc-complete`) và V1 (`../kplc-v1`) không bị đổi source. V2 Direct cũ
đã được lưu tại:

`../archives/kplc-v2-direct-20261228-183603.zip`

Xem `docs/direct_backup.txt` và `docs/baseline_preserved.json`.
Thư mục Tuần 6 không nằm trong Git repository; dùng bản sao ZIP, không commit/push.

## Build và chạy Swap

Từ kplc-v2:

```sh
make
./kplc examples/swap.kpl swap_v2.s -dump
java -jar ../kplc-complete/rars1_6.jar swap_v2.s
```

Nhập 3 rồi 7. Output đã kiểm tra: 7 rồi 3, mỗi số một dòng.

- `-dump`: in CodeBlock KPL, giống V0/V1; không in RISC-V.
- `-dump-asm`: in hợp ngữ đích.
- `-stats`: in thống kê nhóm tối ưu ra stderr.
- `-no-opt`: bỏ peephole, sinh đúng hợp ngữ V1 để đối chiếu.
- Có thể kết hợp các tùy chọn. Đầu ra phải có đuôi .s.

```sh
./kplc examples/swap.kpl swap_v2.s -dump-asm -stats
./kplc examples/swap.kpl swap_fallback.s -no-opt
```

## Kỹ thuật đã cài đặt

1. **Constant folding:** LC;LC;AD/SB/ML/DV và LC;NEG. Tính bit RV32 bằng unsigned
   để tránh signed overflow trong compiler. Chia cho 0 và INT_MIN/-1 fallback V1.
2. **Immediate selection:** LC k;AD/SB thành addi nếu hằng tương ứng vừa signed
   12 bit và toán hạng trái là giá trị, không phải địa chỉ.
3. **Strength reduction:** LC 2^n;ML thành slli với hằng dương từ 2 đến 2^30.
   Không thay phép chia signed bằng dịch phải.
4. **Memory/IO fusion:** LA;LC;ST, LA;LV;ST, LA;LV;LI;ST, LA;RI/RC;ST,
   LV;WRI/WRC, LC;WRI/WRC; kết hợp LA;LC;LC;op;ST và LA;LC;NEG;ST.
5. **Branch fusion:** LT/GT/LE/GE/EQ/NE;FJ thành nhảy điều kiện trực tiếp,
   chỉ áp dụng routine có chặn trên bảo thủ <=4000 byte để bảo đảm tầm nhảy.

Các mẫu dùng địa chỉ biến trực tiếp hiện ưu tiên p=0; phạm vi ngoài tự động
fallback về V1. Native helpers của V1 vẫn xử lý offset lớn.
Stack Caching, spill/reload/flush, native frame, lời gọi, static link và mảng
được giữ nguyên. Frame/maxDepth được phân tích trên CodeBlock gốc nên có thể
vẫn dư ô tạm sau tối ưu; V2 chưa thu nhỏ frame theo mẫu đã gộp.

## Điều kiện an toàn

- Cả nhóm nằm trong cùng thân routine và không có điểm nhập nhánh ở giữa.
- Kiểm tra đầy đủ mẫu, kiểu địa chỉ/giá trị và immediate trước khi phát lệnh.
- Không đổi thứ tự đọc/ghi, READI/READC, WRITEI/WRITEC hoặc CALL.
- Tác động stack của nhóm phải giống CodeBlock gốc; có kiểm tra độ sâu sau nhóm.
- Các giá trị còn sống vẫn đi qua StackCache. Nhóm có tác động stack bằng 0 có
  thể dùng t0/a0 trực tiếp mà không làm thay đổi các phần tử cache bên dưới.
- Không khớp hoặc không chứng minh được an toàn: tryOptimize trả 0, dùng V1.

Chi tiết và vị trí hàm: `docs/THIET_KE_V2.md`, `docs/THAY_DOI.md`.

## Kết quả thực nghiệm

Đã chạy 49 ca, mỗi ca có V0/V1/V2/V2-no-opt trên RARS. Ngoài ra có hai ca
CodeBlock tổng hợp để kiểm tra đích nhảy nằm giữa mẫu. Tất cả PASS.

| Chương trình | V0 .text | V1 .text | V2 .text | Giảm so V1 |
|---|---:|---:|---:|---:|
| Swap | 716 B | 272 B | 244 B | 10,3% |
| Constant folding | 200 B | 92 B | 76 B | 17,4% |
| Immediate | 276 B | 112 B | 96 B | 14,3% |
| Nhân 4 | 276 B | 112 B | 96 B | 14,3% |
| Điều kiện/vòng lặp | 1204 B | 384 B | 352 B | 8,3% |
| Giai thừa đệ quy (example2 gốc) | 908 B | 368 B | 356 B | 3,3% |

Swap vẫn có **34 Opcode KPL**. V2 xử lý theo nhóm 14 Opcode trong 5 nhóm,
không có nghĩa CodeBlock giảm còn 20 Opcode. V2 sinh 61 lệnh máy / 244 byte,
so với 68 lệnh / 272 byte của V1. Tổng giảm so V0 khoảng 65,9%.

Đoạn `tmp := a` thực tế:

```asm
lw t0, -16(fp)
lw t0, 0(t0)
sw t0, -24(fp)
```

Sáu ví dụ đầy đủ nguồn/IR/RISC-V V1/V2: `docs/MA_TRUOC_SAU.md`.
Bảng toàn bộ ca: `docs/KET_QUA.md`; lệnh và stdout/stderr: `tests/results/`.
Chỉ đo kích thước .text và số lệnh; không suy ra tốc độ chạy.

## Chạy lại kiểm thử và đo

Cần C compiler, Python 3, Java và jar RARS có sẵn ở kplc-complete.

```sh
make test
python3 tests/build_report.py
```

Hoặc chọn một số ca:

```sh
python3 tests/run_regression.py --case swap --case immediate --case spill
```

Chạy một phần sẽ cập nhật báo cáo theo phần đã chọn; muốn bàn giao đầy đủ,
chạy lại không có --case rồi build_report.py.

Runner kiểm tra output, dump IR giống nhau, -no-opt giống V1 từng byte và đo
mã máy bằng `dump .text Binary`. Các ca hợp lệ được chạy thêm trên VM KPL.
Bốn ca tràn signed/INT_MIN/-1 không chạy VM C vì undefined behavior; chúng
được đối chiếu expected RV32 giữa V0/V1/V2.

Các example1/2/3/5/6/7/8/9 gốc được dùng nguyên file. example4 gốc có hàm SUM
không gán kết quả và vấn đề chỉ số mảng nên không dùng làm oracle. Với example3,
RARS nhận mỗi ký tự một dòng còn VM scanf nhận chuỗi abcd, giữ cùng bốn ký tự.
Không đưa các bài cuối kỳ SUM/gán đồng thời vào frontend.
