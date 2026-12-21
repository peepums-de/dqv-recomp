"""Shared by the PC build's tools (docs/PC.md): the modules and their
sections from config/eur/arm9, which module each source file belongs to,
and the matching build's link map (build/eur/arm9.o.xMAP)."""
import re
import subprocess
from pathlib import Path

CONFIG = Path("config/eur/arm9")
SECTION = re.compile(r"^\s+(\.\w+)\s+start:0x([0-9a-fA-F]+)\s+end:0x([0-9a-fA-F]+)")


class Module:
    def __init__(self, name, delinks):
        self.name = name
        self.delinks = delinks
        self.sections = {}  # name -> (start, end)
        self.files = {}     # source path -> [(section, start, end)]

    def __repr__(self):
        return f"Module({self.name})"


def modules():
    """main, itcm, dtcm, ov000... with their section ranges and files."""
    out = []
    paths = [("main", CONFIG / "delinks.txt"), ("itcm", CONFIG / "itcm/delinks.txt"),
             ("dtcm", CONFIG / "dtcm/delinks.txt")]
    paths += [(d.name, d / "delinks.txt") for d in sorted((CONFIG / "overlays").iterdir()) if (d / "delinks.txt").exists()]
    for name, path in paths:
        m = Module(name, path)
        cur = None
        for line in path.read_text().splitlines():
            if not line.strip():
                cur = None
                continue
            if not line[0].isspace() and line.rstrip().endswith(":"):
                cur = line.rstrip()[:-1]
                m.files[cur] = []
                continue
            s = SECTION.match(line)
            if s:
                sec, start, end = s.group(1), int(s.group(2), 16), int(s.group(3), 16)
                if cur is None:
                    m.sections[sec] = (start, end)
                else:
                    m.files[cur].append((sec, start, end))
        out.append(m)
    return out


def standins(path="pc/datamap.txt"):
    """PC-only stand-ins for a module's code not decompiled yet: lines
    `pc/game/X.cpp @module [CTOR]` of pc/datamap.txt. Their globals go to the
    retail addresses the matching build's map gives their names in that
    module (dsd's gap objects included), their static constructors run when
    the module starts, at the retail .ctor slot CTOR (else after the
    module's others). source -> (module, ctor slot or None)"""
    res = {}
    p = Path(path)
    if p.exists():
        for line in p.read_text().splitlines():
            w = line.split("#")[0].split()
            if len(w) in (2, 3) and w[1].startswith("@"):
                res[w[0]] = (w[1][1:], int(w[2], 16) if len(w) == 3 else None)
    return res


def obj_source(obj, suffix=".o"):
    """build/<name>/obj/<source minus extension><suffix> -> <source minus extension>"""
    p = Path(obj).as_posix()
    m = re.match(r"^build/[^/]+/obj/(.*)$", p)
    if not m or not m.group(1).endswith(suffix):
        raise ValueError(f"not a PC object: {obj}")
    return m.group(1)[:-len(suffix)]



MAPLINE = re.compile(r"^\s+([0-9A-F]{8}) ([0-9A-F]{8}) (\.[\w.]+)\s+(.*)\t\((.*)\)\s*$")


def xmap_data(path="build/eur/arm9.o.xMAP"):
    """object basename -> list of (name, addr, size, section) for the named
    data of the matching build (literals, section symbols, vtables left out)"""
    res = {}
    with open(path, encoding="latin-1") as f:
        for line in f:
            m = MAPLINE.match(line)
            if not m:
                continue
            addr, size, sec, name, obj = int(m.group(1), 16), int(m.group(2), 16), m.group(3), m.group(4).strip(), m.group(5).strip()
            if obj.startswith("_dsd_gap@"):
                sec = "." + sec.split(".")[1]  # dsd's gap objects: .bss.keep and the like
            if sec not in (".data", ".bss", ".rodata", ".sdata", ".sbss"):
                continue
            if not name or name.startswith("@") or name.startswith(".") or name.startswith("$") or " " in name:
                continue
            res.setdefault(obj, []).append((name, addr, size, sec))
    return res


def aliases(path="pc/datamap.txt"):
    """pc/datamap.txt's two-word lines: a PC name -> the name it stands for"""
    res = {}
    p = Path(path)
    if p.exists():
        for line in p.read_text().splitlines():
            line = line.split("#")[0].split()
            if len(line) == 2:
                res[line[0]] = line[1]
    return res


def demangle(names, coff=False):
    """C++ names demangled with llvm-cxxfilt (others as they are); coff: COFF
    i386 names, with their leading underscore"""
    mangled = [n for n in names if n.startswith("__Z" if coff else "_Z")]
    dm = {}
    if mangled:
        r = subprocess.run(["llvm-cxxfilt"] + (["-_"] if coff else []), input="\n".join(mangled), capture_output=True,
                           text=True, check=True)
        out = r.stdout.splitlines()
        assert len(out) == len(mangled)
        dm = dict(zip(mangled, out))
    if coff:
        return [dm[n] if n in dm else (n[1:] if n.startswith("_") else n) for n in names]
    return {n: dm.get(n, n) for n in names}
