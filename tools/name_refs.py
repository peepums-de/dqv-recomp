"""Names DQV's symbols after what a decompiled file calls them.

A file brought over from DQIV-DECOMP refers to functions and data by their
DQIV names; DQV's symbols.txt still calls most of them func_XXXXXXXX or
data_XXXXXXXX, so the link fails. Where the compiled object has a
relocation, the original ROM has the real target at the same place: this
reads it (BL/BLX, B, literal words) and renames the symbol at that address.

    python tools/name_refs.py build/eur/src/main/menu/MenuManager.o 0x020684dc [--dry]

The address is where the file's .text starts in the original code (its
delinks.txt range). Main ARM9 only for now.
"""
import re
import struct
import sys
from pathlib import Path

from elftools.elf.elffile import ELFFile
from elftools.elf.relocation import RelocationSection

from textmap import text_layout

import module

ROM = module.ROM
BASE = module.BASE
SYMBOLS = module.MAIN_SYMBOLS  # targets in the main ARM9; an overlay's in its own file

R_ARM_ABS32, R_ARM_PC24, R_ARM_THM_CALL, R_ARM_CALL, R_ARM_JUMP24, R_ARM_THM_JUMP24 = 2, 1, 10, 28, 29, 30


def sx(v, bits):
    return v - (1 << bits) if v & (1 << (bits - 1)) else v


def target(rom, addr, kind, obj_word):
    off = addr - BASE
    if kind == R_ARM_ABS32:
        return struct.unpack_from("<I", rom, off)[0] - obj_word  # REL: the addend is in place
    if kind in (R_ARM_THM_CALL, R_ARM_THM_JUMP24):
        hi, lo = struct.unpack_from("<HH", rom, off)
        if hi >> 11 == 0b11110:  # BL/BLX pair (ARMv5 Thumb)
            imm = sx(((hi & 0x7FF) << 12) | ((lo & 0x7FF) << 1), 23)
            t = addr + 4 + imm
            return t & ~3 if not (lo & 0x1000) else t | 1  # BLX: to ARM, word aligned
        return None
    if kind in (R_ARM_PC24, R_ARM_CALL, R_ARM_JUMP24):
        w = struct.unpack_from("<I", rom, off)[0]
        t = addr + 8 + (sx(w & 0xFFFFFF, 24) << 2)
        if w >> 28 == 0xF:  # BLX imm: to Thumb
            t |= 1 | ((w >> 23) & 2)
        return t
    return None


def main():
    obj, start = sys.argv[1], int(sys.argv[2], 16)
    dry = "--dry" in sys.argv
    rom = ROM.read_bytes()
    lines = SYMBOLS.read_text().splitlines()
    by_addr = {}
    for i, line in enumerate(lines):
        m = re.match(r"(\S+) kind:(\S+).*addr:0x([0-9a-f]+)", line)
        if m:
            by_addr.setdefault(int(m.group(3), 16), []).append(i)
    with open(obj, "rb") as f:
        elf = ELFFile(f)
        symtab = elf.get_section_by_name(".symtab")
        # mwcc: a .text section per function, in file order, back to back
        # (each at its alignment); their relocations in .rela.text sections
        where, pos = text_layout(elf, start)
        print("file: %08x-%08x" % (start, pos))
        # --init 0x...: the file's static constructor, at that address
        if "--init" in sys.argv:
            init = int(sys.argv[sys.argv.index("--init") + 1], 16)
            for i, sec in enumerate(elf.iter_sections()):
                if sec.name == ".init":
                    where[i] = init
                    init += sec["sh_size"]
        wanted, site_of, own = {}, {}, set()
        # the file's own functions: the rest of the game calls them by DQV's names
        for sym in symtab.iter_symbols():
            if sym["st_info"]["type"] == "STT_FUNC" and sym["st_shndx"] in where and not sym.name.startswith(("$", ".")):
                wanted.setdefault(sym.name, set()).add(where[sym["st_shndx"]] + sym["st_value"])
                own.add(sym.name)
        for sec in elf.iter_sections():
            if not isinstance(sec, RelocationSection) or sec["sh_info"] not in where:
                continue
            base = where[sec["sh_info"]]
            for r in sec.iter_relocations():
                sym = symtab.get_symbol(r["r_info_sym"])
                if sym["st_shndx"] != "SHN_UNDEF" or sym.name.startswith(("$", ".")):
                    continue  # defined here (a static, a function of this file), or a marker
                addend = r["r_addend"] if r.is_RELA() else 0
                t = target(rom, base + r["r_offset"], r["r_info_type"], addend if r["r_info_type"] == R_ARM_ABS32 else 0)
                if t is None:
                    print("?? %s at %08x type %d" % (sym.name, base + r["r_offset"], r["r_info_type"]))
                    continue
                wanted.setdefault(sym.name, set()).add(t)
                site_of.setdefault(sym.name, base + r["r_offset"])
    # the module each target is in (an overlay's statics, the main ARM9's), from relocs.txt
    module_at = {}
    for line in module.RELOCS.read_text().splitlines():
        m = re.match(r"from:0x([0-9a-f]+) .* module:(\S+)", line)
        if m:
            module_at[int(m.group(1), 16)] = m.group(2)
    renamed = 0
    for name, ts in sorted(wanted.items()):
        if len(ts) != 1:
            print("!! %s points at several places: %s" % (name, sorted(hex(t) for t in ts)))
            continue
        t = ts.pop()
        mod = module.RELOC_MODULE if name in own else module_at.get(site_of.get(name), "main")
        m = re.match(r"overlays?\(([\d,]+)\)", mod)
        if m:  # a symbol of an overlay: renamed in its own symbols.txt
            # overlays(a,b): overlays sharing that address; the first holding a symbol there
            found = False
            for n in m.group(1).split(","):
                path = Path("config/eur/arm9/overlays/ov%03d/symbols.txt" % int(n))
                olines = path.read_text().splitlines()
                for i, line in enumerate(olines):
                    mm = re.match(r"(\S+) kind:.*addr:0x([0-9a-f]+)", line)
                    if mm and int(mm.group(2), 16) == t & ~1:
                        found = True
                        if mm.group(1) != name and re.match(r"(func|data)_", mm.group(1)):
                            print("%-50s %08x  (was %s, ov%03d)" % (name, t, mm.group(1), int(n)))
                            olines[i] = name + line[len(mm.group(1)):]
                            renamed += 1
                            if not dry:  # each file keeps its own line endings
                                nl = "\r\n" if b"\r\n" in path.read_bytes() else "\n"
                                path.write_text("\n".join(olines) + "\n", newline=nl)
                        break
                if found:
                    break
            if not found:
                print("!! %s: no symbol at %08x in %s" % (name, t, mod))
            continue
        idx = by_addr.get(t & ~1, [])
        if not idx:
            print("!! %s: no symbol at %08x" % (name, t))
            continue
        i = idx[0]
        old = lines[i].split()[0]
        if old == name:
            continue
        if not re.match(r"(func|data)_[0-9a-f]{8}$", old):
            print("!! %s at %08x is already named %s" % (name, t, old))
            continue
        # a name another symbol has (a DQIV address that is also one of DQV's
        # symbols): the delinked code's references to that one would come here
        if any(l.split()[:1] == [name] for l in lines):
            print("!! %s at %08x: another symbol has that name (use DQV's address in the source)" % (name, t))
            continue
        print("%-50s %08x  (was %s)" % (name, t, old))
        lines[i] = name + lines[i][len(old):]
        renamed += 1
    if not dry and renamed:
        SYMBOLS.write_text("\n".join(lines) + "\n", newline="\n")
    print("%d renamed%s" % (renamed, " (dry run)" if dry else ""))


if __name__ == "__main__":
    main()
