# Thiết kế V2 — Peephole Optimization & Instruction Selection

## Luồng thực hiện

1. Frontend V1 sinh nguyên CodeBlock và giữ metadata trước khi xóa Symbol Table.
2. planRoutine phân tích độ sâu/loại toán hạng và điểm nhập nhánh như V1.
3. emitRoutine cấp frame, chuẩn bị nhãn và trạng thái cache tại vị trí pc.
4. Gọi tryOptimize. Hàm thử mẫu dài trước, kiểm tra đầy đủ điều kiện.
5. Nếu trả n>0: nhóm đã sinh mã, tăng pc thêm n; không sửa CodeBlock.
6. Nếu trả 0: switch Opcode V1 sinh mã như trước.

Dạng code chính:

```c
int consumed = tryOptimize(f, b, p, &c, pc);
if (consumed) {
    /* Kiểm tra depth khớp trạng thái sau nhóm. */
    pc += consumed - 1;
    continue;
}
/* switch Opcode V1 */
```

Vòng for còn tự tăng một nên dùng consumed-1. Nội dung CodeBlock, q nhảy và
-dump giữ nguyên. Routine entry và các đích J/FJ vẫn được đặt nhãn bằng chỉ số cũ.

## Các hàm cần nhớ khi vấn đáp

| Hàm | Công việc |
|---|---|
| canOptimizeRange | Không vượt routine, không có target ở giữa, mọi Opcode tới được |
| foldPair | Tính hằng AD/SB/ML/DV theo bit RV32, từ chối chia đặc biệt |
| tryMemoryFusion | Gộp tạo địa chỉ/đọc/ghi; ưu tiên nhóm dài năm Opcode |
| tryIOFusion | Nạp thẳng vào a0 rồi in |
| tryConstantFolding | Đưa một kết quả hằng vào cache thay cho phép tính hằng |
| tryImmediateOptimization | Pop trái và push kết quả bằng addi, vẫn dùng reload/spill |
| tryStrengthReduction | Nhân lũy thừa hai thành slli |
| shortRoutine | Kiểm tra chặn trên kích thước để chỉ gộp nhánh khi trong tầm B-type |
| tryBranchFusion | Lấy hai giá trị, flush phần còn lại, sinh nhánh khi so sánh sai |
| tryOptimize | Chọn mẫu; cập nhật thống kê nhóm/Opcode đã gộp |

## Giữ trạng thái stack

| Nhóm | Thay đổi depth |
|---|---:|
| LC;LC;op | +1 |
| LC;NEG | +1 |
| LC;AD/SB/ML | 0 (lấy một giá trị cũ, trả một kết quả) |
| LV/LC;WRI/WRC | 0 |
| LA;LC/LV/RI/RC;ST | 0 |
| LA;LV;LI;ST | 0 |
| compare;FJ | -2 |

- Mẫu +1 gọi cachePush/cacheCommit: giữ hoặc spill kết quả hằng.
- Mẫu thay giá trị gọi cachePop rồi cachePush/cacheCommit: reload nếu trái ở RAM.
- Mẫu tác động 0 dùng scratch t0/a0, để cache các toán hạng cũ nguyên vẹn.
- Nhánh pop hai toán hạng rồi flush các phần tử còn lại.

Kiểu lấy từ p->state, không suy luận từ tên thanh ghi. Immediate chỉ tối ưu nếu
trái là giá trị. Phép cộng địa chỉ mảng giữ cách xử lý native của V1.

## Tính đúng đắn và fallback

canOptimizeRange kiểm tra p->target với mọi vị trí bên trong nhóm; vị trí đầu
có thể là target vì emitter đã đồng bộ cache trước khi gọi optimizer.
Không được nhảy vào một Opcode đã bị bỏ qua khi sinh mã. Mẫu không khớp phải
trả 0 trước mọi fprintf/cache mutation.

Các helper kiểm tra native offset và immediate. Cộng/trừ/nhân hằng sử dụng
uint32_t để giữ 32 bit thấp; chuyển về signed bằng int64_t trong miền hợp lệ.
LC;LC;DV không gộp khi divisor=0 hoặc INT_MIN/-1, để nguyên đường runtime V1.
Không đổi phép chia signed thành dịch phải. Không gộp qua CALL hoặc thao tác
nhập/xuất nằm ngoài mẫu cụ thể.

Branch fusion dùng nhánh đảo điều kiện:

| Opcode | Nhánh khi sai |
|---|---|
| LT | bge left,right |
| GT | bge right,left |
| LE | blt right,left |
| GE | blt left,right |
| EQ | bne left,right |
| NE | beq left,right |

Flush chỉ dùng t2 làm scratch khi offset lớn. Hai toán hạng sau pop ở t0/t1
hoặc t3–t6, nên vẫn dùng được cho nhánh sau flush. Routine chỉ được gộp nhánh
khi chặn trên bảo thủ tổng mã <=4000 byte: mỗi Opcode được tính 64+4*p lệnh máy,
đủ cho tối đa bốn spill/flush và các bước đi static link của backend hiện tại.
Mẫu tương lai làm tăng số lệnh phải rà lại chặn trên này; không dùng nó như bộ
phân tích kích thước mã tổng quát. Routine vượt chặn trên dùng nguyên nhánh V1.

## Hạn chế còn lại

- Local memory/IO fusion chỉ áp dụng p=0. Static link vẫn được hỗ trợ bằng fallback.
- Không gộp cả biểu thức hằng dài tùy ý: chỉ các cửa sổ đã liệt kê. Ví dụ
  10+20*3 gộp được 20*3, chưa nhất thiết gộp tiếp toàn bộ thành một LC 70.
- Không giữ địa chỉ dưới dạng Operand Descriptor; các mẫu không khớp vẫn có thể
  sinh thanh ghi địa chỉ. x:=y+10 hiện còn 4 lệnh, không nhận là 3 như V2 Direct cũ.
- Không loại bỏ flush qua CALL, không phân tích alias tổng quát, không tối ưu liên block.
- Không thu nhỏ frame/maxDepth sau gộp mẫu. Không thay đổi phạm vi frontend.
- Không giải quyết thêm các giới hạn có sẵn của V1 đối với chương trình rất lớn.

## Bằng chứng

49 ca có V0/V1/V2/no-opt trên RARS. Mọi dump IR giống nhau; -no-opt sinh .s
đúng từng byte như V1. Hai ca CodeBlock tổng hợp nhảy vào giữa LC;LC;AD kiểm
tra cả output và memcmp Instruction trước/sau backend. Nguồn baseline được
hash trước/sau để xác nhận V0/V1 không bị đổi.

Các ví dụ gốc example1 và example5 có kích thước không đổi: không có nhóm Opcode phù hợp để giảm thêm. Bảng kết quả giữ cả hai ca này, không loại khỏi đánh giá.
