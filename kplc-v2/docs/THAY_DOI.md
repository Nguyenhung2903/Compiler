# Những file đã thay đổi khi chuyển V2 Direct sang Peephole

## Bảo toàn phiên bản cũ

- Git status báo thư mục hiện tại không thuộc Git repository.
- V2 Direct được ZIP trước khi thay thế; đường dẫn lưu trong direct_backup.txt.
- ZIP giữ source/header, Makefile, README và ví dụ; không cần giữ .o/.d/executable
  vì có thể build lại từ source. Có thể giải nén sang folder khác để tham khảo.
- Không sửa source V0/V1; đối chiếu SHA-256 trước/sau trong baseline_preserved.json.

## Nền tảng kế thừa

Sao chép bộ source/header V1 sang V2. Parser, scanner, semantics, symtab,
CodeBlock, metadata, phân tích stack, stack_cache và calling convention giữ
nguyên như V1. Backend sinh mã fallback cũng giữ nguyên.

Đã bỏ các module Direct khỏi folder V2 mới sau khi sao lưu: operand.c/.h,
assembly.c/.h, frame.c/.h và target.h. instructions.c/.h được đưa lại từ V1.

## Thay đổi thực sự so với V1

| File | Thay đổi |
|---|---|
| peephole.c — mới | Guard, fold, immediate, strength, memory/IO fusion, branch fusion và thống kê |
| peephole.h — mới | API tryOptimize, bật/tắt tối ưu và PeepholeStats |
| riscv_codegen.c | Gọi tryOptimize sau khi xử lý target/label; bỏ qua đúng số Opcode; kiểm tra depth; reset stats khi xuất |
| main.c | Thêm -no-opt và -stats; -dump trở lại là CodeBlock |
| Makefile | Thêm peephole.c; thêm target test không chạy tự động khi make |
| tests/run_regression.py | Biên dịch và thực thi bốn cấu hình, đối chiếu VM, đo .text và ghi log |
| tests/block_boundary.c | CodeBlock có đích nhảy giữa mẫu; kiểm tra CodeBlock không bị đổi |
| tests/build_report.py | Trích sáu đoạn hợp ngữ có thật và tạo bảng đo |
| tests/cases + manifest.json | Các ca chức năng và biên, giữ nguồn example gốc bên ngoài nguyên vẹn |
| README/docs | Hướng dẫn mới, thiết kế, số đo và đoạn mã trước/sau |

## Các hàm mới quan trọng

peephole.c: canOptimizeRange, foldPair, tryMemoryFusion, tryIOFusion,
tryConstantFolding, tryImmediateOptimization, tryStrengthReduction,
shortRoutine, tryBranchFusion, tryOptimize.

Các hàm V1 vẫn dùng: planRoutine, routinesCapture, emitRoutine, prologue,
epilogue, cachePush/Pop/Commit/Flush, nativeAddress/Load/Store.

## Kết quả build/chạy

Build C11 -Wall -Wextra -O2 thành công. 49/49 ca RARS và 2/2 ca kiểm tra ranh
giới PASS. Không chạy VM C cho bốn phép signed overflow/INT_MIN/-1 vì UB của C;
đã kiểm tra expected RV32 bằng V0/V1/V2. Không dùng kết quả make test so file
máy ảo để thay cho thực thi RISC-V.

Swap: 34 Opcode không đổi; V0 716 B, V1 272 B, V2 244 B. V2 có 61 lệnh máy,
5 nhóm tối ưu xử lý tổng 14 Opcode. Output với input 3,7 là 7,3.

Toàn bộ log: tests/results/commands.json và từng folder ca kiểm thử.
Bảng đầy đủ: KET_QUA.md. Mã trích cho báo cáo/slide: MA_TRUOC_SAU.md.
