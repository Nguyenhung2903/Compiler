#!/usr/bin/env python3
"""Trích mã đã sinh trong tests/results, không tự tạo hoặc ước lượng số liệu."""
from pathlib import Path
import json
ROOT = Path(__file__).resolve().parents[1]
RESULTS = ROOT/'tests/results'
DOCS = ROOT/'docs'
SNIPPETS = DOCS/'snippets'

def operations(path):
    return [line.strip() for line in path.read_text().splitlines() if line.strip()]

def extract(lines, desired):
    for i in range(len(lines)-len(desired)+1):
        if lines[i:i+len(desired)] == desired: return lines[i:i+len(desired)]
    raise RuntimeError('Không tìm thấy đoạn hợp ngữ thực tế: '+repr(desired))

samples = [
 ('constant', 'fold_add', 'x := 10 + 20;', ['LA 0,4','LC 10','LC 20','AD','ST'],
  ['addi t3, fp, -16','li t4, 10','li t5, 20','add t4, t4, t5','sw t4, 0(t3)'],
  ['li t0, 30','sw t0, -16(fp)'], 'Gộp hai hằng và ghi trực tiếp vào offset x.'),
 ('immediate', 'immediate', 'x := y + 10;', ['LA 0,4','LV 0,5','LC 10','AD','ST'],
  ['addi t3, fp, -16','lw t4, -20(fp)','li t5, 10','add t4, t4, t5','sw t4, 0(t3)'],
  ['addi t3, fp, -16','lw t4, -20(fp)','addi t4, t4, 10','sw t4, 0(t3)'], 'LC 10;AD được thay bằng addi, không cần thanh ghi chứa hằng.'),
 ('strength', 'strength_pos', 'x := y * 4;', ['LA 0,4','LV 0,5','LC 4','ML','ST'],
  ['addi t3, fp, -16','lw t4, -20(fp)','li t5, 4','mul t4, t4, t5','sw t4, 0(t3)'],
  ['addi t3, fp, -16','lw t4, -20(fp)','slli t4, t4, 2','sw t4, 0(t3)'], 'Nhân 4 được thực hiện bằng dịch trái 2 bit.'),
 ('swap_tmp', 'swap', 'tmp := a;', ['LA 0,6','LV 0,4','LI','ST'],
  ['addi t3, fp, -24','lw t4, -16(fp)','lw t4, 0(t4)','sw t4, 0(t3)'],
  ['lw t0, -16(fp)','lw t0, 0(t0)','sw t0, -24(fp)'], 'Bỏ thanh ghi địa chỉ tmp, vẫn đọc tham biến qua hai lần lw.'),
 ('read', 'swap', 'x := READI;', ['LA 0,4','RI','ST'],
  ['addi t3, fp, -16','li a7, 5','ecall','mv t4, a0','sw t4, 0(t3)'],
  ['li a7, 5','ecall','sw a0, -16(fp)'], 'Ghi kết quả nhập trong a0 thẳng vào x, vẫn chỉ đọc đúng một lần.'),
 ('write', 'swap', 'call WRITEI(x);', ['LV 0,4','WRI'],
  ['lw t3, -16(fp)','mv a0, t3','li a7, 1','ecall'],
  ['lw a0, -16(fp)','li a7, 1','ecall'], 'Nạp giá trị trực tiếp vào a0 thay vì qua thanh ghi cache.')
]

def main():
    summary = json.loads((RESULTS/'summary.json').read_text())
    if summary['error']: raise RuntimeError('Chưa có kết quả kiểm thử đầy đủ: '+summary['error'])
    SNIPPETS.mkdir(parents=True,exist_ok=True)
    text = ['# Các đoạn RISC-V thực tế trước/sau tối ưu', '',
            'Trích trực tiếp từ tests/results sau khi chạy RARS. Không tính prologue/epilogue trong số lệnh của từng câu.', '',
            '| Câu lệnh | V1 | V2 | Loại bỏ |', '|---|---:|---:|---:|']
    sections=[]
    for name,case,source,ir,old,new,reason in samples:
        folder = RESULTS/case
        old = extract(operations(folder/'v1.s'),old)
        new = extract(operations(folder/'v2.s'),new)
        irlines=(folder/'v2.ir.txt').read_text().splitlines()
        parsed=[line.split(':',1)[1].strip() for line in irlines]
        extract(parsed,ir)
        d=SNIPPETS/name;d.mkdir(exist_ok=True)
        (d/'source.kpl.txt').write_text(source+'\n')
        (d/'codeblock.txt').write_text('\n'.join(ir)+'\n')
        (d/'v1.s').write_text('\n'.join(old)+'\n')
        (d/'v2.s').write_text('\n'.join(new)+'\n')
        text.append(f'| `{source}` | {len(old)} | {len(new)} | {len(old)-len(new)} |')
        sections += ['', '## '+source, '', 'Nguồn đầy đủ: `tests/results/'+case+'/source.kpl`.', '',
                     'CodeBlock không đổi:', '```text', *ir, '```', '',
                     'V1 thực tế:', '```asm', *old, '```', '', 'V2 thực tế:', '```asm', *new, '```', '',reason]
    (DOCS/'MA_TRUOC_SAU.md').write_text('\n'.join(text+sections)+'\n')
    (DOCS/'KET_QUA.md').write_text((RESULTS/'RESULTS.md').read_text())
    snapshot={row['name']:{version:row['variants'][version] for version in ['v0','v1','v2']} for row in summary['cases']}
    (DOCS/'measurements.json').write_text(json.dumps(snapshot,ensure_ascii=False,indent=2)+'\n')
    print('Đã trích sáu ví dụ và bảng số đo thực tế vào docs/.')
if __name__ == '__main__': main()
