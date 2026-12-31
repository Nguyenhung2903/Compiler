# Sinh mã RISC-V cho KPL — V0, V1, V2

Nguyễn Xuân Hưng — MSSV 20235742 — Mã lớp 171162.

## Cấu trúc

- `kplc-complete/`: V0, ánh xạ Opcode sang RISC-V; có interpreter KPL.
- `kplc-v1/`: V1, Stack Caching và Native Stack Frame.
- `kplc-v2/`: V2, Peephole Optimization và Instruction Selection.
- `bao-cao/`: PDF báo cáo 12 trang (8 trang nội dung + phụ lục B/C/D),
  nguồn LaTeX và bằng chứng số liệu.
- `kplc-v1/slides/`: slides PDF cuối 14 trang và nguồn LaTeX.

## Build và chạy Swap

Cần C compiler, make và Java. Tự đặt RARS 1.6 vào
`kplc-complete/rars1_6.jar`; file JAR không được lưu trong repo.
Giữ nguyên tên thư mục để đường dẫn và script đối chiếu hoạt động.

```sh
cd kplc-complete
make
./kplc swap.kpl swap_v0.s -dump
java -jar rars1_6.jar swap_v0.s
cd ..

cd kplc-v1
make
./kplc examples/swap.kpl swap_v1.s -dump
java -jar ../kplc-complete/rars1_6.jar swap_v1.s
cd ..

cd kplc-v2
make
./kplc examples/swap.kpl swap_v2.s -dump -stats
java -jar ../kplc-complete/rars1_6.jar swap_v2.s
```

Nhập 3 rồi 7; chương trình in 7 rồi 3. `-dump` in CodeBlock, file `.s` là
hợp ngữ. V2 có `-no-opt` để dùng đường sinh mã V1.

## Báo cáo và slides

- Báo cáo: `bao-cao/Bao_cao_RISCV_KPL_Nguyen_Xuan_Hung_20235742.pdf`.
- Slides: `kplc-v1/slides/Slide_V0_V1_V2.pdf`.
- Chạy `make` trong từng thư mục để build bằng XeLaTeX.
- Quy ước kỹ thuật và lệnh chạy đầy đủ ở báo cáo, Phụ lục C.
- Hợp ngữ Swap V2 đầy đủ ở Phụ lục D và `bao-cao/evidence/swap/v2.s`.

## Bằng chứng số liệu

`bao-cao/evidence/` giữ source KPL, IR, hợp ngữ, Binary .text, input/output
và metrics của tám ca trong bảng báo cáo. Tổng số đo của tám ca:
7468 / 3336 / 3128 byte ở V0/V1/V2; riêng Swap: 716 / 272 / 244 byte.
Đây là kết quả đã ghi nhận ngày 28/12/2026; không phải số đo thời gian chạy.

Bộ mã nguồn không chứa file `.o`, `.d`, executable, `.build/`, ZIP,
slide cũ, bản V2 direct đã bỏ hoặc bài tập ngoài phạm vi.
