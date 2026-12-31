#!/usr/bin/env python3
"""Biên dịch cùng nguồn và chạy mã RISC-V thật bằng RARS, không chỉ so dump IR."""
from pathlib import Path
from concurrent.futures import ThreadPoolExecutor
import argparse
import hashlib
import json
import re
import subprocess
import sys

ROOT = Path(__file__).resolve().parents[1]
PROJECT = ROOT.parent
RESULTS = ROOT / 'tests/results'
JAR = PROJECT / 'kplc-complete/rars1_6.jar'
COMPILERS = {'v0': PROJECT/'kplc-complete/kplc', 'v1': PROJECT/'kplc-v1/kplc', 'v2': ROOT/'kplc', 'no_opt': ROOT/'kplc'}
RECORDS = []
BOUNDARIES = []

def execute(args, directory, tag, stdin=''):
    args = [str(a) for a in args]
    try:
        p = subprocess.run(args, input=stdin, text=True, capture_output=True, timeout=30, cwd=ROOT)
    except subprocess.TimeoutExpired as e:
        raise RuntimeError(f'{tag}: quá thời gian chạy') from e
    (directory/(tag+'.stdout.txt')).write_text(p.stdout)
    (directory/(tag+'.stderr.txt')).write_text(p.stderr)
    RECORDS.append({'command': args, 'input': stdin, 'returncode': p.returncode,
                    'stdout_file': str((directory/(tag+'.stdout.txt')).relative_to(ROOT)),
                    'stderr_file': str((directory/(tag+'.stderr.txt')).relative_to(ROOT))})
    if p.returncode:
        raise RuntimeError(f'{tag}: exit {p.returncode}\n{p.stdout}\n{p.stderr}')
    return p

def normalize(text):
    text = text.replace('\r\n', '\n')
    if 'Divide by zero!' in text or 'Loi: chia cho 0!' in text:
        return 'DIV_ZERO'
    text = text.split('Press any key to exit...')[0]
    return '\n'.join(line for line in text.splitlines() if line.strip() != 'Program terminated by calling exit').strip()

def asm_count(text):
    count, inside = 0, False
    for line in text.splitlines():
        s = line.split('#', 1)[0].strip()
        if s == '.text': inside = True; continue
        if not inside: continue
        if ':' in s: s = s.split(':', 1)[1].strip()
        if s and not s.startswith('.'): count += 1
    return count

def variant(case, folder, name):
    source = (ROOT/case['source']).resolve()
    asm = folder/(name+'.s')
    flags = ['-dump']
    if name in ('v2', 'no_opt'): flags += ['-stats']
    if name == 'no_opt': flags += ['-no-opt']
    compilation = execute([COMPILERS[name], source, asm, *flags], folder, name+'.compile')
    if not re.search(r'^\d+:\s+', compilation.stdout, re.M):
        raise RuntimeError(f'{case["name"]}/{name}: không có dump CodeBlock')
    (folder/(name+'.ir.txt')).write_text(compilation.stdout)
    result = execute(['java', '-Xmx256m', '-jar', JAR, 'nc', 'ae1', 'se1', asm], folder, name+'.run', case['input'])
    actual = normalize(result.stdout)
    if actual != case['expected'].strip():
        raise RuntimeError(f'{case["name"]}/{name}: mong đợi {case["expected"]!r}, nhận {actual!r}')
    binary = folder/(name+'.text.bin')
    execute(['java', '-Xmx256m', '-jar', JAR, 'nc', 'ae1', 'a', 'dump', '.text', 'Binary', binary, asm], folder, name+'.assemble')
    stats = {k: int(v) for k, v in re.findall(r'(\w+)=(\d+)', compilation.stderr)}
    return {'text_bytes': binary.stat().st_size, 'machine_instructions': binary.stat().st_size//4,
            'assembly_instructions': asm_count(asm.read_text()), 'output': actual,
            'ir': compilation.stdout, 'stats': stats}

def test_case(case):
    folder = RESULTS/case['name']; folder.mkdir(parents=True, exist_ok=True)
    source = (ROOT/case['source']).resolve()
    (folder/'source.kpl').write_bytes(source.read_bytes())
    (folder/'input.txt').write_text(case['input'])
    (folder/'expected.txt').write_text(case['expected']+'\n')
    with ThreadPoolExecutor(max_workers=2) as pool:
        jobs = {name: pool.submit(variant, case, folder, name) for name in COMPILERS}
        variants = {name: job.result() for name, job in jobs.items()}
    ir = variants['v1']['ir']
    if any(x['ir'] != ir for x in variants.values()):
        raise RuntimeError(case['name']+': CodeBlock bị thay đổi giữa các backend')
    if (folder/'no_opt.s').read_bytes() != (folder/'v1.s').read_bytes():
        raise RuntimeError(case['name']+': fallback -no-opt không giống nguyên backend V1')
    for pattern in case['patterns']:
        if not variants['v2']['stats'].get(pattern, 0):
            raise RuntimeError(case['name']+': chưa kích hoạt mẫu '+pattern)
    if case['vm']:
        vm_binary = folder/'vm.bin'
        execute([COMPILERS['v0'], source, vm_binary], folder, 'vm.compile')
        run = execute([PROJECT/'kplc-complete/kplrun', vm_binary, '-s=8192'], folder, 'vm.run', case.get('vm_input', case['input']))
        if normalize(run.stdout) != case['expected'].strip():
            raise RuntimeError(case['name']+': kết quả máy ảo KPL khác expected: '+repr(run.stdout))
    for value in variants.values(): value.pop('ir')
    return {'name': case['name'], 'source': case['source'], 'category': case['category'],
            'vm_checked': case['vm'], 'ir_identical': True, 'fallback_identical': True,
            'status': 'PASS', 'variants': variants}

def write_results(rows, error=None):
    RESULTS.mkdir(parents=True, exist_ok=True)
    (RESULTS/'commands.json').write_text(json.dumps(RECORDS, ensure_ascii=False, indent=2)+'\n')
    (RESULTS/'summary.json').write_text(json.dumps({'passed': len(rows), 'boundary_passed': len(BOUNDARIES), 'boundaries': BOUNDARIES, 'error': error, 'cases': rows}, ensure_ascii=False, indent=2)+'\n')
    text = ['# Kết quả RARS V0/V1/V2', '', '| Chương trình | V0 B | V1 B | V2 B | Giảm so V1 | KPL VM | Kết quả |', '|---|---:|---:|---:|---:|---|---|']
    for row in rows:
        sizes = [row['variants'][v]['text_bytes'] for v in ['v0','v1','v2']]
        reduction = 100*(sizes[1]-sizes[2])/sizes[1]
        text.append(f'| {row["name"]} | {sizes[0]} | {sizes[1]} | {sizes[2]} | {reduction:.1f}% | {"Có" if row["vm_checked"] else "Bỏ qua UB signed của VM C"} | PASS |')
    if BOUNDARIES: text += ['', 'Kiểm tra nhánh vào giữa mẫu: '+str(len(BOUNDARIES))+'/2 PASS; CodeBlock không bị sửa.']
    if error: text += ['', '**Lỗi:** '+error]
    text += ['', 'Mọi ca PASS có cùng CodeBlock; V2 -no-opt sinh hợp ngữ giống V1 từng byte.',
             'Các phép tràn signed/INT_MIN/-1 đối chiếu RV32 giữa V0/V1/V2, không chạy trên VM C vì có undefined behavior.',
             'Chỉ đo số lệnh/kích thước .text; không đo thời gian thực thi.']
    (RESULTS/'RESULTS.md').write_text('\n'.join(text)+'\n')

def test_boundaries():
    executable = RESULTS/'block_boundary'
    sources = ['tests/block_boundary.c', 'routine_info.c', 'symtab.c', 'instructions.c',
               'backend_analysis.c', 'stack_cache.c', 'riscv_codegen.c', 'peephole.c']
    execute(['cc', '-std=c11', '-Wall', '-Wextra', '-O2', '-I.', *sources, '-o', executable], RESULTS, 'boundary.build')
    for condition, expected in [(0,'50'), (1,'30')]:
        folder = RESULTS/('boundary'+str(condition)); folder.mkdir(exist_ok=True)
        asm = folder/'v2.s'; binary = folder/'vm.bin'
        proof = execute([executable, asm, binary, str(condition)], folder, 'create')
        result = execute(['java', '-Xmx256m', '-jar', JAR, 'nc', 'ae1', 'se1', asm], folder, 'rars')
        vm = execute([PROJECT/'kplc-complete/kplrun', binary], folder, 'vm')
        if normalize(result.stdout) != expected or normalize(vm.stdout) != expected:
            raise RuntimeError('Nhánh vào giữa mẫu cho kết quả sai')
        BOUNDARIES.append({'condition': condition, 'expected': expected, 'proof': proof.stdout.strip(), 'status':'PASS'})
        print('PASS boundary'+str(condition)+': '+proof.stdout.strip(), flush=True)

def main():
    parser = argparse.ArgumentParser()
    parser.add_argument('--case', action='append', default=[])
    args = parser.parse_args()
    cases = json.loads((ROOT/'tests/manifest.json').read_text())
    if args.case: cases = [c for c in cases if c['name'] in args.case]
    if not cases: raise SystemExit('Không có ca kiểm thử phù hợp')
    RESULTS.mkdir(parents=True, exist_ok=True)
    for folder, targets in [(PROJECT/'kplc-complete',['kplc','kplrun']), (PROJECT/'kplc-v1',['kplc']), (ROOT,['kplc'])]:
        subprocess.run(['make', '-C', str(folder), *targets], check=True, stdout=subprocess.DEVNULL)
    rows = []
    try:
        for case in cases:
            row = test_case(case); rows.append(row); write_results(rows)
            v = row['variants']
            print(f'PASS {case["name"]}: {v["v0"]["text_bytes"]}/{v["v1"]["text_bytes"]}/{v["v2"]["text_bytes"]} B', flush=True)
    except Exception as e:
        write_results(rows, str(e)); print(str(e), file=sys.stderr); return 1
    if not args.case:
        try: test_boundaries(); write_results(rows)
        except Exception as e:
            write_results(rows, str(e)); print(str(e), file=sys.stderr); return 1
    print(f'PASS {len(rows)}/{len(cases)} ca RARS; CodeBlock và fallback giữ nguyên.', flush=True)
    return 0
if __name__ == '__main__': sys.exit(main())
