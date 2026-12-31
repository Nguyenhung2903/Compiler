# Kết quả RARS V0/V1/V2

| Chương trình | V0 B | V1 B | V2 B | Giảm so V1 | KPL VM | Kết quả |
|---|---:|---:|---:|---:|---|---|
| swap | 716 | 272 | 244 | 10.3% | Có | PASS |
| fold_add | 200 | 92 | 76 | 17.4% | Có | PASS |
| fold_sub | 200 | 92 | 76 | 17.4% | Có | PASS |
| fold_mul | 200 | 92 | 76 | 17.4% | Có | PASS |
| fold_div | 208 | 120 | 100 | 16.7% | Có | PASS |
| fold_neg | 180 | 88 | 76 | 13.6% | Có | PASS |
| nested_fold | 232 | 100 | 88 | 12.0% | Có | PASS |
| fold_generic | 128 | 80 | 72 | 10.0% | Có | PASS |
| immediate | 276 | 112 | 96 | 14.3% | Có | PASS |
| subtract | 276 | 112 | 96 | 14.3% | Có | PASS |
| strength_pos | 276 | 112 | 96 | 14.3% | Có | PASS |
| strength_neg | 276 | 112 | 96 | 14.3% | Có | PASS |
| copy_value | 244 | 104 | 88 | 15.4% | Có | PASS |
| write_const | 100 | 76 | 72 | 5.3% | Có | PASS |
| char_io | 244 | 104 | 88 | 15.4% | Có | PASS |
| imm_min | 280 | 116 | 96 | 17.2% | Có | PASS |
| imm_max | 276 | 112 | 96 | 14.3% | Có | PASS |
| imm_out | 280 | 116 | 104 | 10.3% | Có | PASS |
| large_const | 280 | 116 | 104 | 10.3% | Có | PASS |
| input_order | 368 | 200 | 192 | 4.0% | Có | PASS |
| spill | 352 | 212 | 208 | 1.9% | Có | PASS |
| spill_immed | 384 | 236 | 220 | 6.8% | Có | PASS |
| spill_mul | 384 | 236 | 220 | 6.8% | Có | PASS |
| div_zero | 196 | 108 | 104 | 3.7% | Có | PASS |
| overflow_add | 204 | 96 | 80 | 16.7% | Bỏ qua UB signed của VM C | PASS |
| overflow_mul | 204 | 96 | 76 | 20.8% | Bỏ qua UB signed của VM C | PASS |
| div_min | 308 | 148 | 124 | 16.2% | Bỏ qua UB signed của VM C | PASS |
| neg_min | 248 | 108 | 92 | 14.8% | Bỏ qua UB signed của VM C | PASS |
| flow | 1204 | 384 | 352 | 8.3% | Có | PASS |
| branch_small | 160 | 96 | 84 | 12.5% | Có | PASS |
| branch_gt | 160 | 96 | 84 | 12.5% | Có | PASS |
| branch_le | 160 | 100 | 84 | 16.0% | Có | PASS |
| branch_ge | 160 | 100 | 84 | 16.0% | Có | PASS |
| branch_eq | 160 | 100 | 84 | 16.0% | Có | PASS |
| branch_ne | 160 | 100 | 84 | 16.0% | Có | PASS |
| arrays | 992 | 316 | 248 | 21.5% | Có | PASS |
| large_frame | 376 | 184 | 164 | 10.9% | Có | PASS |
| live_call | 548 | 240 | 224 | 6.7% | Có | PASS |
| nested_calls | 548 | 252 | 244 | 3.2% | Có | PASS |
| static_link | 764 | 300 | 288 | 4.0% | Có | PASS |
| var_alias | 516 | 208 | 196 | 5.8% | Có | PASS |
| original1 | 56 | 44 | 44 | 0.0% | Có | PASS |
| original2 | 908 | 368 | 356 | 3.3% | Có | PASS |
| original5 | 96 | 96 | 96 | 0.0% | Có | PASS |
| original6 | 472 | 256 | 248 | 3.1% | Có | PASS |
| original7 | 416 | 180 | 172 | 4.4% | Có | PASS |
| original8 | 3124 | 1696 | 1620 | 4.5% | Có | PASS |
| original9 | 2200 | 760 | 732 | 3.7% | Có | PASS |
| original3 | 2496 | 852 | 788 | 7.5% | Có | PASS |

Kiểm tra nhánh vào giữa mẫu: 2/2 PASS; CodeBlock không bị sửa.

Mọi ca PASS có cùng CodeBlock; V2 -no-opt sinh hợp ngữ giống V1 từng byte.
Các phép tràn signed/INT_MIN/-1 đối chiếu RV32 giữa V0/V1/V2, không chạy trên VM C vì có undefined behavior.
Chỉ đo số lệnh/kích thước .text; không đo thời gian thực thi.
