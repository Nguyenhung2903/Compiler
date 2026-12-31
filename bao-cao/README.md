# Báo cáo sinh mã RISC-V cho KPL

- PDF chính: `Bao_cao_RISCV_KPL_Nguyen_Xuan_Hung_20235742.pdf`.
- Nguồn: `main.tex`, các mục trong `sections/`.
- Build: chạy `make` trong thư mục này. Cần XeLaTeX và các gói TeX Live thông dụng (fontspec, babel-vietnamese, listings, pgfplots, tcolorbox...). Makefile chỉ build PDF, không chạy compiler KPL hay kiểm thử.
- Cách dùng XeLaTeX/fontspec tham khảo báo cáo môn Web tại `IT4409.WebService.SQL-Coding/docs/SOICT_DATN_Application_VIE_Template/DoAn.tex`.
- Nội dung và thứ tự mục bám mẫu `Mau_bao_cao_RISCV_KPL (1).pdf` của học phần. Không dùng frame IncDemo trong phụ lục mẫu để thay cho quy ước thực tế của V1/V2.

## Bố cục

PDF hiện có **12 trang**: 8 trang nội dung chính và 4 trang phụ lục.
Bảng giữ đường viền và đường kẻ chia từng ô.

1. Thông tin sinh viên và phân công với AI.
2. Quy ước thanh ghi và native frame.
3. Biến, toán hạng và ví dụ tối ưu V0/V1/V2.
4. Điều kiện, vòng lặp và gọi thủ tục.
5. Mảng, vào/ra và giới hạn.
6. Nguồn Swap và đoạn hợp ngữ V2.
7. Đối chiếu KPL/RISC-V, frame Swap và kết quả.
8. Bảng/biểu đồ tám chương trình và phân tích cải tiến.
9. Phụ lục B: prompt và link minh chứng AI.
10. Phụ lục C: đầy đủ lệnh build, chạy V0/V1/V2, dump và đo mã máy.
11–12. Phụ lục D: toàn bộ hợp ngữ Swap V2 nguyên văn.

Phụ lục A là phần gợi ý của mẫu, không đưa vào bản nộp.
Các tệp `.s`, input/output, IR và Binary vẫn có trong `evidence/`.

## Thông tin sinh viên

Nguyễn Xuân Hưng, MSSV 20235742, mã lớp 171162.
Email: hung.nx235742@sis.hust.edu.vn.
Kho mã: https://github.com/Nguyenhung2903/Compiler.
Ngày nộp: 31/12.
Thông tin nằm trong `sections/01_thong_tin_ai.tex`.

Phần kết quả RARS là bản ghi console gốc (input riêng, stdout riêng), không giả làm ảnh chụp giao diện RARS. Nếu yêu cầu nộp bắt buộc ảnh GUI như mẫu gợi ý, có thể bổ sung ảnh chạy thật ở mục 3.5; hiện không có ảnh GUI do người dùng cung cấp.

Phần khai báo AI phản ánh trao đổi và source đang có; sinh viên nên đọc và xác nhận lại đúng vai trò trước khi nộp. Các lỗi ví dụ trong mẫu không được chép thành lỗi đã xảy ra.

## Số liệu và bằng chứng

- Dùng kết quả đã lưu ngày 28/12/2026 từ slides, không chạy lại tests khi soạn báo cáo.
- `evidence/<case>/`: nguồn KPL, IR, hợp ngữ V0/V1/V2, Binary .text, input, stdout/stderr, metrics.
- Tám ca: swap, fold_add, immediate, strength_pos, flow, original2, original8, static_link.
- Bảng chính được đối chiếu với 24 file Binary: tổng 7468 / 3336 / 3128 byte.
- Swap: 34 IR; 177/68/61 lệnh hợp ngữ; 179/68/61 lệnh máy; 716/272/244 byte.
- Toàn bộ 49 ca và 2 ca ranh giới có trong `evidence/all_results.json` và `ALL_RESULTS.md`; không phải mọi file của 49 ca đều được đóng gói, chỉ tám ca chính.
- `evidence/snippets/` và `evidence/baseline/`: trích mã thật để dàn trang.
- `evidence/compiler_fingerprints.json`: fingerprint source lúc bắt đầu soạn; không chỉnh sửa code compiler trong tác vụ này.

Các đoạn có chú thích được ghi rõ là khuôn giải thích. Mã Swap V2 ở phụ lục được đọc nguyên văn từ file `.s`, không thêm comment hoặc sửa tay.
