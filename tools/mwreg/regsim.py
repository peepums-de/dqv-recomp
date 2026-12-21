"""regsim.py DUMP [PASS] [--merge A=B ...] [--renum A=N ...] [--cost A=N ...] [--drop A ...]
Replay mwccarm's simplify/colour on a pass of a tools/regdump.py dump and print the push order with
the reason for each node (free: degree below K in the index sweep; stuck: lowest cost/degree),
to ask "what if": two nodes merged into one, a node with another number or another cost."""
import re, sys
args = sys.argv[1:]
dump = args[0]; npass = int(args[1]) if len(args) > 1 and args[1].isdigit() else -1
def opt(name):
    out = []
    if name in args:
        i = args.index(name) + 1
        while i < len(args) and not args[i].startswith('--'): out.append(args[i]); i += 1
    return out
passes = []; cur = None; KS = []
for line in open(dump, encoding='utf-8', errors='replace'):
    if line.startswith('---- colouring'):
        cur = []; passes.append(cur); km = re.search(r'K=(\d+)', line); KS.append(int(km.group(1)) if km else 8); continue
    m = re.match(r'\s+r(\d+)\s+-> (\S+)\s+fl=([0-9a-f]+) deg=(\d+) cost=(-?\d+) (.*?)\s*nb:(.*)', line)
    if m and cur is not None:
        cur.append(dict(i=int(m.group(1)), reg=m.group(2), fl=int(m.group(3), 16), cost=int(m.group(5)), name=m.group(6).strip(),
                        nb=set(int(x[1:]) for x in m.group(7).split())))
P = passes[npass]; N = {n['i']: n for n in P}
for spec in opt('--merge'):       # A=B: B's range becomes part of A
    a, b = (int(x) for x in spec.split('='))
    N[a]['nb'] |= N[b]['nb']; N[a]['nb'].discard(a); N[a]['nb'].discard(b); N[a]['cost'] += N[b]['cost']
    for n in N.values():
        if b in n['nb']: n['nb'].discard(b); (n['i'] != a) and n['nb'].add(a)
    del N[b]
for spec in opt('--drop'):
    b = int(spec)
    for n in N.values(): n['nb'].discard(b)
    del N[b]
for spec in opt('--cost'):
    a, c = spec.split('='); N[int(a)]['cost'] = int(c)
for spec in opt('--fl'):
    a, c = spec.split('='); N[int(a)]['fl'] = int(c, 16)
for spec in opt('--renum'):
    a, b = (int(x) for x in spec.split('='))
    n = N.pop(a); n['i'] = b; N[b] = n
    for m in N.values():
        if a in m['nb']: m['nb'].discard(a); m['nb'].add(b)
K = KS[npass] if '--k' not in args else int(args[args.index('--k') + 1])
deg = {i: len(n['nb']) for i, n in N.items()}; done = set(); order = []
def take(i, why):
    done.add(i); order.append((i, why))
    for m in N[i]['nb']:
        if m in deg: deg[m] -= 1
def ratio(i):
    n = N[i]
    if n['fl'] & 0x80: return 3.4e38
    if n['fl'] & 0x400: return 1e30
    return n['cost'] / deg[i] if deg[i] else 3.4e38
while True:
    anyf = True
    while anyf:
        anyf = False; left = []
        for i in sorted(N):
            if i in done: continue
            if deg[i] < K: take(i, 'free'); anyf = True
            else: left.insert(0, i)
    if not left: break
    best = left[0]
    for i in left[1:]:
        if ratio(i) < ratio(best): best = i
    take(best, 'stuck %.2f' % ratio(best))
# colour
SAVED = [4, 5, 6, 7] if K <= 8 else [4, 5, 6, 7, 8, 9, 10, 11]; VOL = [0, 1, 2, 3] if K <= 8 else [0, 1, 2, 3, 12]; opened = [14]; col = {}
for i, why in reversed(order):
    used = set(col.get(m, m if m < 16 else None) for m in N[i]['nb'])
    c = next((r for r in sorted(VOL + opened) if r not in used), None)
    if c is None:
        c = next((r for r in SAVED if r not in opened), None)
        if c is not None: opened.append(c); opened.sort()
    col[i] = c
print('first coloured first (sim | dump):')
for (i, why), real in zip(reversed(order), P + [None] * len(order)):
    n = N[i]
    if n['nb'] or n['name']:
        print('  r%-4d -> %-5s %-14s %-12s | %s' % (i, 'r%d' % col[i] if col[i] is not None else 'SPILL', n['name'], why, ('r%d -> %s' % (real['i'], real['reg'])) if real else ''))
