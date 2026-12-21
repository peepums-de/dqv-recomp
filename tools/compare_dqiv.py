#!/usr/bin/env python3
"""Compare DQV's functions with the compiled DQIV decomp.

DQIV side: every function in the objects built from DQIV-DECOMP's sources
(ref/dqiv/build/eur{,_thumb}/**/*.o). DQV side: every function dsd found in the
extracted ROM (config/eur, extract/eur). Relocated words (calls, pointers)
are masked on both sides, so a function counts as identical when only its
addresses differ.

Writes build/compare/matches.tsv (one row per DQV function) and prints a
summary by module and by DQIV source folder.
"""
import os
import re
import sys
import zlib
from collections import Counter, defaultdict
from pathlib import Path

from elftools.elf.elffile import ELFFile
from elftools.elf.relocation import RelocationSection

ROOT = Path(__file__).resolve().parent.parent
DQIV = ROOT / "ref" / "dqiv"
SHINGLE = 4  # halfwords per shingle

SYM_RE = re.compile(r"^(\S+) kind:function\((arm|thumb)[^)]*size=0x([0-9a-f]+)\).* addr:0x([0-9a-f]+)")
REL_RE = re.compile(r"^from:0x([0-9a-f]+) kind:(\S+)")


def masked(code: bytes, offsets) -> bytes:
    b = bytearray(code)
    for o in offsets:
        if 0 <= o < len(b):
            b[o:o + 4] = b"\0\0\0\0"[: len(b) - o]
    return bytes(b)


def halfwords(b: bytes):
    return [int.from_bytes(b[i:i + 2], "little") for i in range(0, len(b) - 1, 2)]


def skeleton(b: bytes, mode: str):
    """Instruction kinds with registers and immediates dropped: the same code
    with other struct offsets, constants or register choices looks the same."""
    if mode == "arm":
        return [(int.from_bytes(b[i:i + 4], "little") >> 20) & 0xFFF for i in range(0, len(b) - 3, 4)]
    out = []
    for h in halfwords(b):
        top = h >> 11
        if h >> 10 == 0b010000:
            out.append(h >> 6)          # ALU op
        elif top in (0b00011, 0b01010, 0b01011):
            out.append(h >> 9)          # add/sub reg, load/store reg
        elif top in (0b01000, 0b10110, 0b10111, 0b11010, 0b11011):
            out.append(h >> 8)          # hi-reg/bx, misc, conditional branch
        else:
            out.append(top)
    return out


SKEL = os.environ.get("SKEL") == "1"


def shingles(b, mode="thumb"):
    h = skeleton(b, mode) if SKEL else halfwords(b)
    if SKEL:
        n = 6
        return {tuple(h)} if len(h) < n else {tuple(h[i:i + n]) for i in range(len(h) - n + 1)}
    if len(h) < SHINGLE:
        return {tuple(h)}
    return {tuple(h[i:i + SHINGLE]) for i in range(len(h) - SHINGLE + 1)}


# ---------------------------------------------------------------- DQIV side
def load_dqiv():
    # build/eur: DQIV as written; build/eur_thumb: the same sources with every
    # ARM function compiled as Thumb (DQV compiles most of its code as Thumb).
    funcs = []  # (name, src, mode, masked bytes)
    objs = []
    for d in (sys.argv[1:] or ["eur", "eur_thumb"]):
        base = DQIV / "build" / d
        objs += [(o, base) for o in sorted(base.rglob("*.o"))]
    for obj, base in objs:
        src = obj.relative_to(base).with_suffix("").as_posix()
        with open(obj, "rb") as f:
            elf = ELFFile(f)
            symtab = elf.get_section_by_name(".symtab")
            if symtab is None:
                continue
            relocs = defaultdict(list)
            for sec in elf.iter_sections():
                if isinstance(sec, RelocationSection):
                    target = sec["sh_info"]
                    relocs[target] += [r["r_offset"] for r in sec.iter_relocations()]
            mapping = {}  # section -> sorted list of ($a/$t, offset)
            for s in symtab.iter_symbols():
                if s.name in ("$a", "$t", "$d") or s.name.startswith(("$a.", "$t.", "$d.")):
                    mapping.setdefault(s["st_shndx"], []).append((s["st_value"], s.name[:2]))
            for s in symtab.iter_symbols():
                if s["st_info"]["type"] != "STT_FUNC" or s["st_size"] == 0:
                    continue
                shndx = s["st_shndx"]
                if not isinstance(shndx, int):
                    continue
                sec = elf.get_section(shndx)
                if sec["sh_type"] != "SHT_PROGBITS":
                    continue
                start = s["st_value"] & ~1
                size = s["st_size"]
                data = sec.data()[start:start + size]
                offs = [o - start for o in relocs.get(shndx, []) if start <= o < start + size]
                mode = "thumb" if s["st_value"] & 1 else "arm"
                marks = [m for m in sorted(mapping.get(shndx, [])) if m[0] <= start]
                if marks:
                    mode = "thumb" if marks[-1][1] == "$t" else "arm"
                funcs.append((s.name, src, mode, masked(data, offs)))
    return funcs


# ----------------------------------------------------------------- DQV side
def load_module(cfg_dir: Path, binary: Path, base: int, name: str):
    data = binary.read_bytes()
    rel = []
    rp = cfg_dir / "relocs.txt"
    if rp.exists():
        for line in rp.read_text().splitlines():
            m = REL_RE.match(line)
            if m:
                rel.append(int(m[1], 16))
    rel.sort()
    import bisect
    out = []
    for line in (cfg_dir / "symbols.txt").read_text().splitlines():
        m = SYM_RE.match(line)
        if not m:
            continue
        addr, size = int(m[4], 16), int(m[3], 16)
        off = addr - base
        if off < 0 or off + size > len(data):
            continue
        lo = bisect.bisect_left(rel, addr)
        hi = bisect.bisect_left(rel, addr + size)
        offs = [r - addr for r in rel[lo:hi]]
        out.append((m[1], name, m[2], addr, masked(data[off:off + size], offs)))
    return out


def parse_overlays(path: Path):
    ovs, cur = {}, None
    for line in path.read_text().splitlines():
        m = re.match(r"\s*- id: (\d+)", line)
        if m:
            cur = int(m[1]); ovs[cur] = {}
            continue
        m = re.match(r"\s+(\w+): (\S+)", line)
        if m and cur is not None:
            ovs[cur][m[1]] = m[2]
    return ovs


def load_dqv_all():
    cfg = ROOT / "config" / "eur" / "arm9"
    ext = ROOT / "extract" / "eur"
    funcs = load_module(cfg, ext / "arm9" / "arm9.bin", 0x02000000, "main")
    for auto in ("itcm", "dtcm"):
        y = (ext / "arm9" / f"{auto}.yaml").read_text()
        base = int(re.search(r"base_address: (\d+)", y)[1])
        funcs += load_module(cfg / auto, ext / "arm9" / f"{auto}.bin", base, auto)
    for oid, ov in sorted(parse_overlays(ext / "arm9_overlays" / "overlays.yaml").items()):
        name = f"ov{oid:03d}"
        funcs += load_module(cfg / "overlays" / name, ext / "arm9_overlays" / ov["file_name"],
                             int(ov["base_address"]), name)
    return funcs


def main():
    dq4 = load_dqiv()
    dq5 = load_dqv_all()
    print(f"DQIV functions: {len(dq4)}  DQV functions: {len(dq5)}", file=sys.stderr)

    exact = defaultdict(list)
    key = (lambda mode, b: (mode, tuple(skeleton(b, mode)))) if SKEL else (lambda mode, b: (mode, b))
    for i, (_, _, mode, b) in enumerate(dq4):
        exact[key(mode, b)].append(i)

    index = defaultdict(list)
    sh4 = []
    for i, (_, _, mode, b) in enumerate(dq4):
        s = shingles(b, mode)
        sh4.append(s)
        for k in s:
            index[(mode, k)].append(i)

    rows = []
    for name, mod, mode, addr, b in dq5:
        hit = exact.get(key(mode, b))
        if hit:
            j = hit[0]
            rows.append((name, mod, addr, len(b), "exact", 1.0, dq4[j][0], dq4[j][1]))
            continue
        s = shingles(b, mode)
        cnt = Counter()
        for k in s:
            lst = index.get((mode, k))
            if lst and len(lst) < (2000 if SKEL else 400):  # skip shingles common to everything
                cnt.update(lst)
        best, bj = 0.0, None
        for j, c in cnt.most_common(20):
            sim = c / (len(s) + len(sh4[j]) - c)
            if sim > best:
                best, bj = sim, j
        kind = "near" if best >= 0.8 else "partial" if best >= 0.5 else "new"
        rows.append((name, mod, addr, len(b), kind, best,
                     dq4[bj][0] if bj is not None else "", dq4[bj][1] if bj is not None else ""))

    out = ROOT / "build" / "compare"
    out.mkdir(parents=True, exist_ok=True)
    with open(out / ("matches_skel.tsv" if SKEL else "matches.tsv"), "w", encoding="utf-8") as f:
        f.write("dqv_func\tmodule\taddr\tsize\tkind\tsimilarity\tdqiv_func\tdqiv_source\n")
        for r in rows:
            f.write(f"{r[0]}\t{r[1]}\t{r[2]:08x}\t{r[3]}\t{r[4]}\t{r[5]:.2f}\t{r[6]}\t{r[7]}\n")

    kinds = ("exact", "near", "partial", "new")
    tot = Counter(); bymod = defaultdict(Counter)
    for r in rows:
        tot[r[4]] += r[3]; bymod[r[1]][r[4]] += r[3]
    allb = sum(tot.values())
    print(f"\nDQV code bytes in functions: {allb}")
    for k in kinds:
        print(f"  {k:8} {tot[k]:8}  {100 * tot[k] / allb:5.1f}%")
    print("\nby module (bytes):  total  exact  near  partial  new")
    for mod, c in sorted(bymod.items(), key=lambda x: -sum(x[1].values())):
        t = sum(c.values())
        print(f"  {mod:6} {t:8} " + " ".join(f"{100 * c[k] / t:5.1f}%" for k in kinds))
    bysrc = defaultdict(Counter)
    for r in rows:
        if r[4] in ("exact", "near"):
            top = "/".join(r[7].split("/")[:3])
            bysrc[top][r[4]] += r[3]
    print("\nmatched code by DQIV source folder (bytes exact+near):")
    for s, c in sorted(bysrc.items(), key=lambda x: -sum(x[1].values()))[:30]:
        print(f"  {s:40} {sum(c.values()):8}")


if __name__ == "__main__":
    main()
