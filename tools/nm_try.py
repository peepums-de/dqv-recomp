"""Tries C forms of a NONMATCHING function: each form replaces the whole
#ifdef NONMATCHING ... #endif block holding NAME, the file is built and
bdiff.py compares the function with DQV's.

    python tools/nm_try.py FILE NAME SYMBOL ADDR FORMS [-k]   (forms split by ====; -k keeps the best form in the file)
"""
import os, re, subprocess, sys

p, name, sym, addr, formsfile = sys.argv[1:6]
keep = '-k' in sys.argv
obj = 'build/eur/' + p[:-4] + '.o'
src = open(p, newline='').read()
nl = '\r\n' if '\r\n' in src else '\n'
forms = open(formsfile).read().split('\n====\n')
# the block
blocks = [m for m in re.finditer(r'#ifdef NONMATCHING\n.*?\n#endif\n', src.replace('\r\n', '\n'), re.S)]
src_lf = src.replace('\r\n', '\n')
block = next(m for m in blocks if re.search(r'\b' + re.escape(name) + r'\s*\(', m.group(0)))
a, e = block.start(), block.end()
env = dict(os.environ, DQ_MODULE='main', PYTHONPATH='tools')
best = None
try:
    for i, f in enumerate(forms):
        f = f.strip('\n')
        if not f:
            continue
        new = src_lf[:a] + f + '\n' + src_lf[e:]
        open(p, 'w', newline='').write(new.replace('\n', nl))
        if os.environ.get('NM_CC'):  # another compiler version, the build's flags
            cc = os.path.join('tools', 'mwccarm', *os.environ['NM_CC'].split('/'), 'mwccarm.exe')
            os.makedirs('build/nm_cc', exist_ok=True)
            flags = (os.environ.get('NM_FLAGS') or '-enum int -proc arm946e -gccext,on -fp soft -inline on,noauto -gccinc -interworking -gccdep -g -O4,p '
                     '-char signed -Cpp_exceptions off -RTTI off -nolink -msgstyle gcc -i include -i libs/MSL/include '
                     '-i libs/NitroSDK/include -i libs/NitroSystem/include -i libs/Runtime/include -d eur').split()
            r = subprocess.run([cc] + flags + ['-c', p, '-o', 'build/nm_cc'], capture_output=True, text=True)
            obj = os.path.join('build/nm_cc', os.path.basename(p)[:-4] + '.o')
        else:
            r = subprocess.run(['ninja', obj], capture_output=True, text=True)
        if r.returncode:
            print(i, 'compile failed', (r.stdout + r.stderr)[-400:])
            continue
        out = subprocess.run([sys.executable, 'tools/bdiff.py', obj, sym, addr], capture_output=True, text=True, env=env).stdout
        lines = out.strip().splitlines()
        n = int(re.search(r'(\d+) halfwords', lines[0]).group(1)) if lines and 'halfwords' in lines[0] else 999
        print(i, lines[0] if lines else '(no output)')
        for l in lines[1:9]: print('   ', l)
        if best is None or n < best[0]:
            best = (n, i, f)
finally:
    if keep and best is not None:
        new = src_lf[:a] + best[2] + '\n' + src_lf[e:]
        open(p, 'w', newline='').write(new.replace('\n', nl))
        print('kept form', best[1])
    else:
        open(p, 'w', newline='').write(src)
