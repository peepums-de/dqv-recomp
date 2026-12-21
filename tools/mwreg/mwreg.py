"""mwreg.py FUNC_SUBSTR -- <mwccarm command line>
Dump mwccarm 2.0 sp2p2's register allocation for the functions whose link name contains FUNC_SUBSTR:
the PCode going into colouring (virtual registers r16+ in Thumb/ARM class 0), then the colouring
order (first coloured first) with each node's register, degree and neighbours.
Model (from the compiler's code, 0x5136b0 simplify / 0x513a50 colour): simplify walks the virtual
registers in increasing number, again and again, taking every node whose degree is below the number
of usable registers; the list is coloured in reverse (last taken first); a node takes the
lowest-numbered free register among the volatile ones and the callee-saved ones already opened,
else opens the next callee-saved one."""
import sys, struct
from dbg import Dbg
OPTAB = 0x5e7774
want = sys.argv[1]; cmd = sys.argv[sys.argv.index('--') + 1:]
state = {'on': False, 'names': {}}
def objname(d, obj):
    if not obj: return ''
    n = d.u32(obj + 8)
    return d.cstr(n + 0xA) if n else ''
def opname(d, op):
    e = OPTAB + d.delta + op * 28
    return d.cstr(d.u32(e)).replace('%s', ''), d.cstr(d.u32(e + 4))
def reg(r, cls=0):
    return ('r%d' % r) if cls == 0 else ('c%d:%d' % (cls, r))
def fmt_arg(d, a):
    kind, cls, fl, val = a[0], a[1], struct.unpack_from('<H', a, 2)[0], struct.unpack_from('<i', a, 4)[0]
    if kind == 0:
        r = struct.unpack_from('<h', a, 4)[0]
        return ('=' if fl & 2 else '') + reg(r, cls) + ('' if fl & 3 else '?')
    if kind == 2: return '#%d' % struct.unpack_from('<i', a, 2)[0]
    if kind == 4:
        obj = struct.unpack_from('<I', a, 6)[0]; off = struct.unpack_from('<i', a, 10)[0] if len(a) >= 14 else 0
        return '&%s%s' % (objname(d, obj) or ('obj_%x' % obj), ('+%d' % off) if off else '')
    if kind == 3:
        return 'L%x' % (struct.unpack_from('<I', a, 6)[0] & 0xfffff)
    return 'k%d:%s' % (kind, a[2:].hex())
def dump_pcode(d, out):
    b = d.u32(0x63a828 + d.delta)
    while b:
        out.append('B%x:' % (b & 0xfffff))
        p = d.u32(b + 0x14)
        while p:
            hdr = d.read(p, 0x2e); n = struct.unpack_from('<h', hdr, 0x2c)[0]; op = struct.unpack_from('<H', hdr, 0x28)[0]
            args = [d.read(p + 0x2e + i * 0xe, 0xe) for i in range(max(n, 0))]
            nm, f = opname(d, op)
            out.append('    %-8s %s' % (nm, ', '.join(fmt_arg(d, a) for a in args)))
            p = d.u32(p)
        b = d.u32(b)
def on_func(d, c):   # 0x513dc0: push ebx
    func = d.u32(c.Esp + 4); name = objname(d, func)
    state['on'] = want in name
    if state['on']:
        out = ['==== %s: PCode before colouring' % name]; dump_pcode(d, out); print('\n'.join(out))
    c.Esp -= 4; d.write(c.Esp, struct.pack('<I', c.Ebx)); c.Eip += 1
def neighbours(d, nodes, raw):
    idx = struct.unpack_from('<h', raw, 0x28)[0]; e = struct.unpack_from('<I', raw, 0x32)[0]; out = []; k = 0
    while e and k < 2000:
        a, b = struct.unpack('<hh', d.read(e + 0xc, 4))
        hi = struct.unpack('<H', d.read(e + 0xe, 2))[0]
        other = a if idx >= b else b
        out.append(other)
        e = d.u32(e + 4) if idx < b else d.u32(e + 8); k += 1
    return out
def on_colored(d, c):  # 0x513eb1: test eax, eax
    if state['on']:
        head = d.u32(c.Esp); cls = d.u8(0x64669d + d.delta)
        nreal = d.u32(0x63a2bc + d.delta + cls * 4); nused = d.u32(0x63d0a4 + d.delta + cls * 4); nodes = d.u32(0x63ba40 + d.delta)
        k = sum(1 for i in range(nreal) if d.u8(0x6398d8 + d.delta + cls * 16 + i) == 0)
        print('---- colouring class %d: ok=%d, K=%d usable of %d registers, virtual up to %d; first coloured first' % (cls, c.Eax, k, nreal, nused))
        n = head; k = 0
        while n and k < 3000:
            raw = d.read(n, 0x36)
            idx, phys, fl, deg, deg0 = struct.unpack_from('<hhHhh', raw, 0x28)
            obj = struct.unpack_from('<I', raw, 4)[0]; cost = struct.unpack_from('<i', raw, 0xc)[0]
            nb = neighbours(d, nodes, raw)
            if nb or phys > 0 or obj:
                print('  r%-3d -> %-4s fl=%03x deg=%d cost=%d %-14s nb: %s' % (idx, ('r%d' % phys) if phys >= 0 else 'SPILL', fl, len(nb), cost, objname(d, obj), ' '.join('r%d' % x for x in sorted(nb))))
            n = struct.unpack_from('<I', raw, 0)[0]; k += 1
    z = (c.Eax == 0); c.EFlags = (c.EFlags & ~0x8C5) | (0x40 if z else 0); c.Eip += 2
d = Dbg(' '.join(cmd))
d.bp(0x513dc0, on_func); d.bp(0x513eb1, on_colored)
rc = d.run()
if rc: print('compiler exit code', rc)
