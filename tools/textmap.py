"""Where each function of a compiled object sits in DQV's code.

mwcc puts each function in its own .text section, in file order, back to
back at their alignment. An inline function from a header (a virtual
function written in the class) is weak: every file that needs it has a
copy and the linker keeps the first. A weak copy that DQV keeps in another
file is not part of this file's range: it is skipped when DQV's symbols
already have that name at another address.

DQV's linker removed functions never called (-dead), ours does the same.
Of a constructor's or destructor's two identical copies (complete and
base object) DQV often has one: the second is skipped when DQV's code
has no copy after the first. Any other removed function is listed in
config/eur/dropped.txt and skipped.

    where, end = text_layout(elf, start)   # {section index: address}, end
"""
import re
from pathlib import Path

from elftools.elf.relocation import RelocationSection

import module

ROM = module.ROM
BASE = module.BASE
SYMBOLS = module.SYMBOLS
DROPPED = Path("config/eur/dropped.txt")


def dropped():
    if not DROPPED.exists():
        return set()
    return {line.split()[0] for line in DROPPED.read_text().splitlines() if line.strip() and not line.startswith("#")}


def named_addresses(paths=None):
    """name -> address over the module's symbols and (an overlay's) the main ARM9's."""
    out = {}
    for path in reversed(paths or module.symbol_files()):
        for line in path.read_text().splitlines():
            m = re.match(r"(\S+) kind:\S+.*addr:0x([0-9a-f]+)", line)
            if m:
                out[m.group(1)] = int(m.group(2), 16)
    return out


def shared_elsewhere(elf, start, named=None):
    """Names of this file's inline copies DQV keeps in another file."""
    if named is None:
        named = named_addresses()
    where, _ = text_layout(elf, start, named)
    return sorted(sym.name for sym in elf.get_section_by_name(".symtab").iter_symbols()
                  if sym["st_info"]["type"] == "STT_FUNC" and sym["st_info"]["bind"] in ("STB_WEAK", "STB_LOPROC")
                  and sym["st_shndx"] not in where)


def text_layout(elf, start, named=None, with_twins=False):
    if named is None:
        named = named_addresses()
    symtab = elf.get_section_by_name(".symtab")
    weak = {}
    for sym in symtab.iter_symbols():
        # mwcc marks them STB_LOPROC (its "multiple definitions allowed")
        if sym["st_info"]["type"] == "STT_FUNC" and sym["st_info"]["bind"] in ("STB_WEAK", "STB_LOPROC"):
            weak[sym["st_shndx"]] = sym.name
    gone = set()
    for sym in symtab.iter_symbols():
        if sym["st_info"]["type"] == "STT_FUNC" and sym.name in dropped():
            gone.add(sym["st_shndx"])
    # constructor and destructor twins (C1/C2, D1/D2: complete and base
    # object), identical code: DQV's linker removed one when it was never
    # called. The second is skipped when DQV's code has no second copy.
    funcs, relocated = {}, {}
    for sym in symtab.iter_symbols():
        if sym["st_info"]["type"] == "STT_FUNC" and not sym.name.startswith(("$", ".")):
            funcs[sym["st_shndx"]] = sym.name
    secs = list(elf.iter_sections())
    for sec in secs:
        if isinstance(sec, RelocationSection):
            relocated.setdefault(sec["sh_info"], set()).update(r["r_offset"] for r in sec.iter_relocations())
    rom = ROM.read_bytes() if ROM.exists() else b""
    twins, aliases = {}, {}
    where, pos = {}, start
    for i, sec in enumerate(secs):
        if sec.name != ".text":
            continue
        align = max(1, sec["sh_addralign"])
        at = (pos + align - 1) & ~(align - 1)
        if i in gone and named.get(funcs.get(i), -1) & ~1 != at:
            continue  # dropped (unless DQV has this copy right here: main's TownPlayerManager::unkVirtual_14)
        if i in weak and weak[i] in named and named[weak[i]] & ~1 != at:
            continue  # the linker keeps DQV's other copy
        key = re.sub(r"([CD])[12]E", r"\1_E", funcs.get(i, ""), count=1)
        j = twins.get(key) if key != funcs.get(i) else None
        if j is not None and sec.data() == secs[j].data() and not same_rom(rom, where[j], at, sec["sh_size"], relocated.get(i, ())):
            aliases[i] = j
            continue  # DQV kept one of the two
        if key != funcs.get(i, ""):
            twins.setdefault(key, i)
        where[i] = at
        pos = at + sec["sh_size"]
    if with_twins:
        # the dropped twin answers at its kept twin's address (a static
        # constructor calls C1 where DQV kept the C2 copy)
        for i, j in aliases.items():
            where[i] = where[j]
    return where, pos


def same_rom(rom, a, b, size, relocated):
    """DQV's code at a and at b is the same (relocated words aside)."""
    if not rom or min(a, b) < BASE or max(a, b) + size > BASE + len(rom):
        return False
    x = bytearray(rom[a - BASE:a - BASE + size])
    y = bytearray(rom[b - BASE:b - BASE + size])
    for o in relocated:
        x[o:o + 4] = y[o:o + 4] = bytes(4)
    return x == y
