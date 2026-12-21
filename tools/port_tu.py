"""Brings DQIV-DECOMP source files over to DQV where DQV has them unchanged.

For each DQIV file (main ARM9 only for now):
  1. its functions (DQIV's delinks.txt range and symbols) must sit in DQV
     back to back in the same order, each an exact match (build/compare);
  2. the file is copied to src/, registered in config/eur/arm9/delinks.txt
     with its .text range, and compiled;
  3. its other sections (.bss, .data, .rodata) are placed from the compiled
     code's references to its own statics (the original code holds their
     DQV addresses at the same places);
  4. tools/name_refs.py names DQV's symbols after its references.
Then one full build checks the ROM; on a mismatch the files are taken out
again one by one until it matches.

    python tools/port_tu.py src/main/menu/MenuSubManager.cpp [...]
    python tools/port_tu.py --scan          # list the files that qualify
"""
import csv
import re
import shutil
import struct
import subprocess
import sys
from pathlib import Path

from elftools.elf.elffile import ELFFile
from elftools.elf.relocation import RelocationSection

from textmap import shared_elsewhere, text_layout

DQIV = Path("ref/dqiv")
DQIV_DELINKS = DQIV / "config/eur/arm9/delinks.txt"
DQIV_SYMBOLS = DQIV / "config/eur/arm9/symbols.txt"
import module

# the module worked on (DQ_MODULE=ov001 for an overlay; tools/module.py)
DELINKS = module.DELINKS
SYMBOLS = module.SYMBOLS
RELOCS = module.RELOCS
PLACEHOLDER = r"(func|data)_(ov\d+_)?[0-9a-f]{8}"
PREFIX = "" if module.OVERLAY is None else "ov%03d_" % module.OVERLAY


def write_keep(path, lines):
    """Writes a config file in its own line endings."""
    nl = "\r\n" if path.exists() and b"\r\n" in path.read_bytes() else "\n"
    path.write_text("\n".join(lines) + "\n", newline=nl)
MATCHES = Path("build/compare/matches.tsv")
ROM = module.ROM
BASE = module.BASE


def read_delinks(path):
    """{file: {section: (start, end)}} and the order of files."""
    files, cur = {}, None
    for line in path.read_text().splitlines():
        if line and not line[0].isspace() and line.endswith(":"):
            cur = line[:-1]
            files[cur] = {}
        elif cur and line.strip().startswith("."):
            m = re.match(r"\s*(\S+)\s+start:0x([0-9a-f]+) end:0x([0-9a-f]+)", line)
            if m:
                files[cur][m.group(1)] = (int(m.group(2), 16), int(m.group(3), 16))
    return files


def read_symbols(path):
    out = []
    for line in path.read_text().splitlines():
        m = re.match(r"(\S+) kind:function\((\w+),size=0x([0-9a-f]+)\) addr:0x([0-9a-f]+)", line)
        if m:
            out.append((int(m.group(4), 16), int(m.group(3), 16), m.group(1), m.group(2)))
    out.sort()
    return out


def dqv_range(src, dqiv_files, dqiv_syms, exact, dqv_by_addr):
    """DQV .text start and end for a DQIV file, or a reason it does not
    qualify (with the functions that differ, for files nearly the same).
    exact: DQIV function name -> the DQV addresses that match it exactly."""
    if src not in dqiv_files or ".text" not in dqiv_files[src]:
        return None, "not in DQIV's delinks"
    s, e = dqiv_files[src][".text"]
    funcs = [f for f in dqiv_syms if s <= f[0] < e]
    if not funcs:
        return None, "no functions"
    # the start most functions agree on
    votes = {}
    for addr, size, name, mode in funcs:
        for a in exact.get(name, ()):
            votes[a - (addr - s)] = votes.get(a - (addr - s), 0) + 1
    if not votes:
        return None, "no exact match"
    start = max(votes, key=votes.get)
    differ = []
    for addr, size, name, mode in funcs:
        dqv = start + (addr - s)
        got = dqv_by_addr.get(dqv)
        if not got or got[2] != mode or dqv not in exact.get(name, ()):
            differ.append(name)
    dqv_range.start = (start, start + (e - s))
    if differ:
        return None, "%d/%d differ: %s" % (len(differ), len(funcs), " ".join(differ))
    return (start, start + (e - s)), None

def scan():
    dqiv_files = read_delinks(DQIV_DELINKS)
    dqiv_syms = read_symbols(DQIV_SYMBOLS)
    exact = {}
    for r in csv.DictReader(open(MATCHES), delimiter="\t"):
        if r["module"] == "main" and r["kind"] == "exact" and r["dqiv_func"]:
            exact.setdefault(r["dqiv_func"], set()).add(int(r["addr"], 16))
    dqv_by_addr = {a: (sz, n, md) for a, sz, n, md in read_symbols(SYMBOLS)}
    ok, near = [], []
    for src in dqiv_files:
        if not src.startswith("src/main/"):
            continue
        rng, why = dqv_range(src, dqiv_files, dqiv_syms, exact, dqv_by_addr)
        if rng:
            ok.append((src, rng, set(dqiv_files[src]) - {".text"}))
        elif why and "differ" in why:
            near.append((src, why, dqv_range.start))
    scan.near = near
    return ok, dqiv_files


def sections_from_relocs(obj, text_start):
    """DQV start of each data section the code refers to: {index: start}; a
    file may have several of a kind (a vtable, a table: each its own .data),
    so each is placed on its own. Also {index: (name, size)} of them all."""
    rom = ROM.read_bytes()
    out = {}
    with open(obj, "rb") as f:
        elf = ELFFile(f)
        secs = list(elf.iter_sections())
        symtab = elf.get_section_by_name(".symtab")
        where, pos = text_layout(elf, text_start)
        sizes = {}
        for i, sec in enumerate(secs):
            if sec.name in (".bss", ".data", ".rodata", ".sbss", ".sdata") and sec["sh_size"]:
                sizes[i] = (sec.name, sec["sh_size"])
        # data only reached from functions left out of the layout (removed by
        # DQV's linker, and by ours) is removed with them
        refs = {}
        for sec in secs:
            if isinstance(sec, RelocationSection):
                refs.setdefault(sec["sh_info"], set()).update(
                    symtab.get_symbol(r["r_info_sym"])["st_shndx"] for r in sec.iter_relocations())
        live, todo = set(), [i for i in where]
        while todo:
            i = todo.pop()
            for t in refs.get(i, ()):
                if isinstance(t, int) and t in sizes and t not in live:
                    live.add(t)
                    todo.append(t)
        # data no code reaches at all (vtables, tables reached from elsewhere) stays
        reached = set().union(*refs.values()) if refs else set()
        for i in list(sizes):
            if i not in live and i in reached and not any(i in refs.get(j, ()) for j in live):
                if all(src not in where and src not in live for src, ts in refs.items() if i in ts):
                    del sizes[i]
        for sec in secs:
            if not isinstance(sec, RelocationSection) or sec["sh_info"] not in where:
                continue
            for r in sec.iter_relocations():
                if r["r_info_type"] != 2:  # literal words only
                    continue
                sym = symtab.get_symbol(r["r_info_sym"])
                shndx = sym["st_shndx"]
                if not isinstance(shndx, int):
                    continue
                if shndx not in sizes:
                    continue
                word = struct.unpack_from("<I", rom, where[sec["sh_info"]] + r["r_offset"] - BASE)[0]
                start = word - r["r_addend"] - sym["st_value"]
                out.setdefault(shndx, set()).add(start)
        return {k: min(v) for k, v in out.items() if len(v) == 1}, sizes, pos


def sections_from_data(obj, placed, wanted):
    """DQV addresses of sections in wanted that placed data sections point at:
    {index: start}, read from the ROM's words at the relocated places."""
    rom = ROM.read_bytes()
    out = {}
    with open(obj, "rb") as f:
        elf = ELFFile(f)
        symtab = elf.get_section_by_name(".symtab")
        for sec in elf.iter_sections():
            if not isinstance(sec, RelocationSection) or sec["sh_info"] not in placed:
                continue
            base = placed[sec["sh_info"]]
            for r in sec.iter_relocations():
                sym = symtab.get_symbol(r["r_info_sym"])
                if r["r_info_type"] != 2 or sym["st_shndx"] not in wanted:
                    continue
                word = struct.unpack_from("<I", rom, base + r["r_offset"] - BASE)[0]
                out.setdefault(sym["st_shndx"], set()).add(word - r["r_addend"] - sym["st_value"])
    return {k: min(v) for k, v in out.items() if len(v) == 1}


def find_section(obj, index, text_start=None, known=None):
    """Where a data section's bytes (section number index) are in the ROM
    (words with relocations as wildcards), if in exactly one place; None
    otherwise (or .bss). known: {section index: DQV address} of the file's
    sections already placed, so words pointing into them are not wild."""
    rom = ROM.read_bytes()
    with open(obj, "rb") as f:
        elf = ELFFile(f)
        secs = list(elf.iter_sections())
        idx = [index]
        if secs[index]["sh_type"] == "SHT_NOBITS":
            return None
        data = bytearray(secs[idx[0]].data())
        # this file's functions: their DQV addresses (thumb bit set) are known
        where, pos = text_layout(elf, text_start or 0, with_twins=True)
        symtab = elf.get_section_by_name(".symtab")
        wild = set()
        resolved = []  # offsets of words set to a known DQV address
        for sec in secs:
            if isinstance(sec, RelocationSection) and sec["sh_info"] == idx[0]:
                for r in sec.iter_relocations():
                    sym = symtab.get_symbol(r["r_info_sym"])
                    o = r["r_offset"]
                    if text_start and r["r_info_type"] == 2 and sym["st_shndx"] in where:
                        thumb = any(t.name == "$t" and t["st_shndx"] == sym["st_shndx"] for t in symtab.iter_symbols())
                        v = where[sym["st_shndx"]] + sym["st_value"] + r["r_addend"]
                        struct.pack_into("<I", data, o, v | 1 if thumb and sym["st_info"]["type"] == "STT_FUNC" else v)
                        resolved.append(o)
                    elif known and r["r_info_type"] == 2 and sym["st_shndx"] in known:
                        struct.pack_into("<I", data, o, known[sym["st_shndx"]] + sym["st_value"] + r["r_addend"])
                        resolved.append(o)
                    else:
                        wild.update(range(o, o + 4))
    if len(data) < 8:
        return None
    # anchor on the longest run without wildcards
    best, run_start, cur = (0, 0), 0, 0
    for i in range(len(data) + 1):
        if i == len(data) or i in wild:
            if i - run_start > best[1] - best[0]:
                best = (run_start, i)
            run_start = i + 1
    a, b = best
    if b - a < 8:
        # a short static constructor: anchor on an address it holds (its destructor)
        if not resolved:
            return None
        a, b = resolved[0], resolved[0] + 4
    hits, pos = [], rom.find(data[a:b])
    while pos >= 0 and len(hits) < 3:
        start = pos - a
        if start >= 0 and all(rom[start + i] == data[i] for i in range(len(data)) if i not in wild):
            hits.append(start)
        pos = rom.find(data[a:b], pos + 1)
    return BASE + hits[0] if len(hits) == 1 else None


def same_code(obj, start):
    """The compiled code equals the ROM's at start, relocated places aside."""
    rom = ROM.read_bytes()
    with open(obj, "rb") as f:
        elf = ELFFile(f)
        secs = list(elf.iter_sections())
        where, pos = text_layout(elf, start)
        for i, at in where.items():
            data = bytearray(secs[i].data())
            orig = bytearray(rom[at - BASE:at - BASE + len(data)])
            for sec in secs:
                if isinstance(sec, RelocationSection) and sec["sh_info"] == i:
                    for r in sec.iter_relocations():
                        o = r["r_offset"]
                        data[o:o + 4] = orig[o:o + 4] = bytes(4)
            if data != orig:
                return False
        # every reference to a symbol must imply the same address, and the one
        # DQV has under that name if it has it (a struct laid out differently in
        # DQV shows as a different offset into the same symbol)
        named = {}
        for line in "\n".join(f.read_text() for f in module.symbol_files()).splitlines():
            m = re.match(r"(\S+) kind:\S+.*addr:0x([0-9a-f]+)", line)
            if m and not re.match(PLACEHOLDER + "$", m.group(1)):
                named[m.group(1)] = int(m.group(2), 16)
        symtab = elf.get_section_by_name(".symtab")
        implied = {}
        for sec in secs:
            if not isinstance(sec, RelocationSection) or sec["sh_info"] not in where:
                continue
            for r in sec.iter_relocations():
                if r["r_info_type"] != 2:
                    continue
                sym = symtab.get_symbol(r["r_info_sym"])
                if sym["st_shndx"] != "SHN_UNDEF":
                    continue
                word = struct.unpack_from("<I", rom, where[sec["sh_info"]] + r["r_offset"] - BASE)[0]
                implied.setdefault(sym.name, set()).add(word - r["r_addend"])
        for name, bases in implied.items():
            # a pointer to a Thumb function has bit 0 set; DQV's symbols do not
            if len(bases) > 1 or (name in named and min(bases) not in (named[name], named[name] | 1)):
                print("   %s: the code implies %s, DQV's symbols %s" % (
                    name, " ".join("%08x" % b for b in sorted(bases)), "%08x" % named[name] if name in named else "-"))
                return False
    return True


def name_data(obj, ranges, starts):
    """Renames DQV's data symbols where the file defines global data; a
    symbol starts each of its data kinds, none sits inside them. starts:
    {section index: DQV address} of its data sections."""
    lines = SYMBOLS.read_text().splitlines()
    kept = []
    for line in lines:
        m = re.match(r"(\S+) kind:(data|bss)\S*.*addr:0x([0-9a-f]+)", line)
        if m:
            a = int(m.group(3), 16)
            if any(s0 < a < e0 for n, (s0, e0) in ranges.items() if n != ".text"):
                continue
        kept.append(line)
    lines = kept
    have = set()
    for line in lines:
        m = re.search(r"addr:0x([0-9a-f]+)", line)
        if m:
            have.add(int(m.group(1), 16))
    for n, (s0, e0) in ranges.items():
        if n != ".text" and s0 not in have:
            lines.append("data_%s%08x kind:%s addr:0x%08x" % (PREFIX, s0, "bss" if n == ".bss" else "data(any)", s0))
        # and one where it ends, when the next starts later (padding between):
        # a sizeless symbol would run past the file's range
        nxt = min((a for a in have if a >= e0), default=None)
        if n != ".text" and nxt is not None and nxt > e0:
            lines.append("data_%s%08x kind:%s addr:0x%08x" % (PREFIX, e0, "bss" if n == ".bss" else "data(any)", e0))
    by_addr = {}
    for i, line in enumerate(lines):
        m = re.match(r"(\S+) kind:\S+.*addr:0x([0-9a-f]+)", line)
        if m:
            by_addr.setdefault(int(m.group(2), 16), i)
    with open(obj, "rb") as f:
        elf = ELFFile(f)
        secs = list(elf.iter_sections())
        for sym in elf.get_section_by_name(".symtab").iter_symbols():
            if sym["st_info"]["bind"] != "STB_GLOBAL" or not isinstance(sym["st_shndx"], int):
                continue
            if sym["st_shndx"] not in starts:
                continue
            addr = starts[sym["st_shndx"]] + sym["st_value"]
            i = by_addr.get(addr)
            if i is None:  # a global inside the data: its own symbol, for references from elsewhere
                kind = "bss" if secs[sym["st_shndx"]].name == ".bss" else "data(any)"
                lines.append("%s kind:%s addr:0x%08x" % (sym.name, kind, addr))
                by_addr[addr] = len(lines) - 1
            elif re.match(PLACEHOLDER + " ", lines[i]):
                lines[i] = sym.name + lines[i][lines[i].index(" "):]
    write_keep(SYMBOLS, lines)


def mark_weak(obj, text_start):
    """DQV's copy of an inline function this file also has, kept in a file
    not decompiled yet: weak there too, or the link has two strong ones."""
    with open(obj, "rb") as f:
        names = set(shared_elsewhere(ELFFile(f), text_start))
    lines = SYMBOLS.read_text().splitlines()
    for i, line in enumerate(lines):
        if line.split(" ", 1)[0] in names and not line.endswith(" weak"):
            lines[i] = line + " weak"
    write_keep(SYMBOLS, lines)


def run(cmd):
    return subprocess.run(cmd, shell=True, capture_output=True, text=True)


def add_entry(src, ranges):
    text = DELINKS.read_text()
    lines = ["", src + ":", "    complete"]
    for name in (".text", ".init", ".ctor", ".rodata", ".data", ".bss"):
        if name in ranges:
            s, e = ranges[name]
            lines.append("    %s start:0x%08x end:0x%08x" % (name, s, e))
    write_keep(DELINKS, (text.rstrip("\n") + "\n" + "\n".join(lines)).split("\n"))


def remove_entry(src):
    out, skip = [], False
    for line in DELINKS.read_text().splitlines():
        if line == src + ":":
            skip = True
            if out and out[-1] == "":
                out.pop()
            continue
        if skip and (line.startswith(" ") or line == ""):
            if line == "":
                skip = False
            continue
        skip = False
        out.append(line)
    write_keep(DELINKS, out)


def port(src, rng, dqiv_files, at=None):
    """at: a hand-edited src/ file placed at that address (its length from
    the compiled code) instead of DQIV's file at its predicted place."""
    dst = Path(src)
    dst.parent.mkdir(parents=True, exist_ok=True)
    if at is None:
        body = (DQIV / src).read_bytes().decode("utf-8").replace("\r\n", "\n")
        dst.write_text("// Dragon Quest V: from DQIV-DECOMP's %s (unchanged)\n" % src + body, newline="\n")
    else:
        rng = (at, at + 4)  # a first guess; its end comes from the object

    def give_up(why):
        print("  ", why)
        remove_entry(src)
        if at is None:
            dst.unlink()
        return False

    add_entry(src, {".text": rng})
    run("python tools/configure.py eur")
    obj = "build/eur/" + str(dst.with_suffix(".o")).replace("\\", "/")
    r = run("ninja " + obj)
    if r.returncode:
        return give_up("compile failed: %s" % (r.stdout + r.stderr).strip().splitlines()[-1:])
    found, sizes, end = sections_from_relocs(obj, rng[0])
    end = (end + 3) & ~3  # the padding to the next word is this file's
    if at is not None:
        rng = (at, end)
    if end != rng[1]:
        return give_up("compiled .text ends at %08x, DQV's at %08x" % (end, rng[1]))
    if not same_code(obj, rng[0]):
        return give_up("the code differs (tools/fdiff.py %s 0x%08x)" % (obj, rng[0]))
    for i in set(sizes) - set(found):  # not reached from the code: find its bytes in the ROM
        a = find_section(obj, i, rng[0])
        if a is not None:
            found[i] = a
    # sections pointed at from placed data (a table of strings): from the ROM's words there
    while True:
        more = sections_from_data(obj, found, set(sizes) - set(found))
        if not more:
            break
        found.update(more)
    missing = set(sizes) - set(found)
    if missing:
        return give_up("sections not placed from the code: %s" % sorted(sizes[i][0] for i in missing))
    # a static constructor (.init) and its entry in the constructor table (.ctor)
    with open(obj, "rb") as f:
        elf = ELFFile(f)
        init_secs = [(i, sec) for i, sec in enumerate(elf.iter_sections()) if sec.name in (".init", ".ctor")]
    init_ranges = {}
    for i, sec in init_secs:
        if sec.name == ".init":
            # data only the .init refers to (a vtable it stores): found by its
            # own bytes first, so the .init's words point at known places
            with open(obj, "rb") as f:
                elf2 = ELFFile(f)
                secs2 = list(elf2.iter_sections())
                symtab2 = elf2.get_section_by_name(".symtab")
                for rs in secs2:
                    if isinstance(rs, RelocationSection) and rs["sh_info"] == i:
                        for r in rs.iter_relocations():
                            k = symtab2.get_symbol(r["r_info_sym"])["st_shndx"]
                            if (isinstance(k, int) and k not in found and k < len(secs2)
                                    and secs2[k].name in (".data", ".rodata") and secs2[k]["sh_size"]):
                                ka = find_section(obj, k, rng[0], known=found)
                                if ka is not None:
                                    found[k] = ka
                                    sizes[k] = (secs2[k].name, secs2[k]["sh_size"])
            a = find_section(obj, i, rng[0], known=found)
            if a is None:
                return give_up("its .init not found in the ROM")
            init_ranges[".init"] = (a, a + sec["sh_size"])
            # data only the static constructor reaches (a global built there,
            # its destructor chain): placed from the .init's words
            with open(obj, "rb") as f:
                secs = list(ELFFile(f).iter_sections())
            others = {k: (s.name, s["sh_size"]) for k, s in enumerate(secs)
                      if s.name in (".bss", ".data", ".rodata", ".sbss", ".sdata") and s["sh_size"]
                      and k not in found}
            for k, start in sections_from_data(obj, {i: a}, set(others)).items():
                found[k] = start
                sizes[k] = others[k]
    for i, sec in init_secs:
        if sec.name == ".ctor":
            init = init_ranges[".init"][0]
            rom = ROM.read_bytes()
            hits = [BASE + o for o in range(0, len(rom) - 3, 4)
                    if struct.unpack_from("<I", rom, o)[0] in (init, init | 1)]
            # only the constructor table counts (code may hold the .init's
            # start address too: the C++ runtime's)
            m = re.search(r"^\s+\.ctor\s+start:0x([0-9a-f]+) end:0x([0-9a-f]+)",
                          Path(DELINKS).read_text(), re.M)
            if m and len(hits) > 1:
                hits = [h for h in hits if int(m.group(1), 16) <= h < int(m.group(2), 16)]
            if len(hits) != 1:
                return give_up("its .ctor entry not found once in the ROM: %s" % [hex(h) for h in hits])
            init_ranges[".ctor"] = (hits[0], hits[0] + sec["sh_size"])
    # a kind's range in delinks.txt spans all its sections
    ranges = {".text": rng}
    ranges.update(init_ranges)
    for i, s in found.items():
        name, size = sizes[i]
        s0, e0 = ranges.get(name, (s, s + size))
        ranges[name] = (min(s0, s), max(e0, (s + size + 3) & ~3))  # to the next word: the padding is ours
    remove_entry(src)
    add_entry(src, ranges)
    mark_weak(obj, rng[0])
    # its global data (vtables, globals) under its names in DQV's symbols, and
    # references into its data and statics as base + offset
    name_data(obj, ranges, found)
    for name, (s0, e0) in ranges.items():
        if name not in (".text", ".init", ".ctor"):
            run("python tools/fix_relocs.py 0x%08x 0x%08x" % (s0, e0))
    r = run("python tools/name_refs.py %s 0x%08x" % (obj, rng[0]))
    print("  ", r.stdout.strip().splitlines()[-1] if r.stdout.strip() else r.stderr.strip()[-200:])
    for line in r.stdout.splitlines():
        if line.startswith("!!"):
            print("  ", line)
    return True


def build_ok():
    run("python tools/configure.py eur")
    r = run("ninja")
    if r.returncode == 0 and "OK" in r.stdout:
        return True
    out = (r.stdout + r.stderr).strip().splitlines()
    Path("build/port_tu_fail.txt").write_text(r.stdout + r.stderr)  # the whole story
    for line in [l for l in out if ("rror" in l or "ndefined" in l) and "Traceback" not in l][:10] + out[-3:]:
        print("   |", line[:300])
    return False


def trial():
    """Compiles every nearly-matching file at its DQV place; lists those whose
    code is the same (they only differ in what they point at)."""
    ok, dqiv_files = scan()
    cands = [(src, rng) for src, why, rng in scan.near] + [(src, rng) for src, rng, _ in ok]
    done = set(read_delinks(DELINKS))
    cands = [c for c in cands if c[0] not in done]
    for src, rng in cands:
        dst = Path(src)
        dst.parent.mkdir(parents=True, exist_ok=True)
        body = (DQIV / src).read_bytes().decode("utf-8").replace("\r\n", "\n")
        dst.write_text("// Dragon Quest V: from DQIV-DECOMP's %s (unchanged)\n" % src + body, newline="\n")
        add_entry(src, {".text": rng})
    run("python tools/configure.py eur")
    good = []
    for src, rng in cands:
        obj = "build/eur/" + str(Path(src).with_suffix(".o")).replace("\\", "/")
        r = run("ninja " + obj)
        same = r.returncode == 0 and same_code(obj, rng[0])
        print("%s %s" % ("SAME" if same else ("fail" if r.returncode else "diff"), src))
        if same:
            good.append(src)
    for src, rng in cands:
        remove_entry(src)
        Path(src).unlink()
    run("python tools/configure.py eur")
    print(len(good), "of", len(cands), "compile to DQV's code:")
    print(" ".join(good))


def main():
    if "--trial" in sys.argv:
        return trial()
    ok, dqiv_files = scan()
    if "--scan" in sys.argv:
        for src, rng, others in ok:
            print("%08x-%08x %-60s %s" % (rng[0], rng[1], src, " ".join(sorted(others))))
        print(len(ok), "files qualify")
        print("nearly (few functions differ):")
        for src, why, _ in sorted(scan.near, key=lambda x: int(x[1].split("/")[0])):
            if int(why.split("/")[0]) <= 3:
                print("  %-55s %s" % (src, why[:150]))
        return
    at = int(sys.argv[sys.argv.index("--at") + 1], 16) if "--at" in sys.argv else None
    want = [a for a in sys.argv[1:] if not a.startswith("--") and not a.startswith("0x")]
    table = {src: rng for src, rng, _ in ok}
    table.update({src: rng for src, why, rng in scan.near})  # the trial says if their code is the same
    done = set(read_delinks(DELINKS))
    # one file at a time: ported, built, kept only if the ROM still matches
    kept = []
    for src in want:
        if src in done:
            print(src, ": already in")
            continue
        if src not in table and at is None:
            print(src, ": does not qualify")
            continue
        print(src)
        # symbols and relocations, the main ARM9's and the overlays' (name_refs, fix_relocs)
        overlays = Path("config/eur/arm9/overlays")
        backup = {f: f.read_bytes() for f in [SYMBOLS, RELOCS, module.MAIN_SYMBOLS, module.MAIN_CFG / "relocs.txt"]
                  + sorted(overlays.glob("*/symbols.txt"))
                  + sorted(overlays.glob("*/relocs.txt"))}
        if port(src, table.get(src), dqiv_files, at) and build_ok():
            kept.append(src)
            print("   matches")
            continue
        if "--keep" in sys.argv:  # left as it is, to look into (git checkout config to undo)
            print("   kept for inspection")
            return
        print("   taken out")
        remove_entry(src)
        if Path(src).exists() and at is None:
            Path(src).unlink()
        for f, data in backup.items():
            if f.read_bytes() != data:
                f.write_bytes(data)
    run("python tools/configure.py eur")
    print("matching:", " ".join(kept) if kept else "none")


if __name__ == "__main__":
    main()
