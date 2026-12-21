"""One C form of a NONMATCHING function built and both disassemblies printed
(ours by llvm-objdump, DQV's from dsd's gap listing by address).

    python tools/nm_dis.py FILE NAME SYMBOL ADDR FORMS INDEX     (INDEX -1: the C form in the file now)
"""
import os, re, subprocess, sys
from pathlib import Path

p, name, sym, addr, formsfile, idx = sys.argv[1:7]
idx = int(idx)
obj = 'build/eur/' + p[:-4] + '.o'
src = open(p, newline='').read()
nl = '\r\n' if '\r\n' in src else '\n'
src_lf = src.replace('\r\n', '\n')
block = next(m for m in re.finditer(r'#ifdef NONMATCHING\n.*?\n#endif\n', src_lf, re.S)
             if re.search(r'\b' + re.escape(name) + r'\s*\(', m.group(0)))
a, e = block.start(), block.end()
if idx < 0:
    inner = block.group(0)
    f = inner[inner.index('\n') + 1:inner.index('\n#else\n')]
else:
    f = open(formsfile).read().split('\n====\n')[idx].strip('\n')
try:
    open(p, 'w', newline='').write((src_lf[:a] + f + '\n' + src_lf[e:]).replace('\n', nl))
    r = subprocess.run(['ninja', obj], capture_output=True, text=True)
    if r.returncode:
        print('compile failed', (r.stdout + r.stderr)[-400:])
        sys.exit(1)
    OD = os.environ.get('LLVM_OBJDUMP', 'llvm-objdump')  # on the PATH, or set LLVM_OBJDUMP
    triple = 'armv5te' if os.environ.get('NM_ARM') else 'thumbv5te'
    out = subprocess.run([OD, '-d', '--no-show-raw-insn', '-r', '--triple=' + triple, '--disassemble-symbols=' + sym, obj],
                         capture_output=True, text=True).stdout
    print('==== ours')
    print('\n'.join(l for l in out.splitlines() if l.strip() and not l.startswith('build/') and 'Disassembly' not in l))
    print('==== dqv')
    addr_i = int(addr, 16)
    for path in sorted(q for q in Path('build/eur/asm').glob('*.s') if '@main_' in q.name):
        text = path.read_text()
        i = text.find(': ; 0x%08x\n' % addr_i)
        if i >= 0:
            i = text.rfind('\n', 0, i)
            print(text[i + 1:text.index('_func_end', i)])
            break
    env = dict(os.environ, DQ_MODULE='main', PYTHONPATH='tools')
    print(subprocess.run([sys.executable, 'tools/bdiff.py', obj, sym, addr], capture_output=True, text=True, env=env).stdout)
finally:
    open(p, 'w', newline='').write(src)
