#!/usr/bin/env python3
"""Writes build.ninja for the DQV decomp.

The pipeline (after DQIV-DECOMP's tools/configure.py, without its DQIV
specific fixes):
  dsd delink   original code/data not yet in C++ -> build/<ver>/delinks/*.o
  mwcc         our C/C++ sources (src/, libs/)  -> build/<ver>/<path>.o
  dsd lcf      linker script + object list
  mwldarm      -> build/<ver>/arm9.o and the module binaries
  dsd rom      -> dqv_<ver>.nds, checked against the base ROM's sha1

Run:  python tools/configure.py eur   then   ninja
"""
import argparse
import hashlib
import os
import struct
import subprocess
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import ninja_syntax  # noqa: E402

GAME = "dqv"

parser = argparse.ArgumentParser(description="Generates build.ninja")
parser.add_argument("version", help="Game version (eur)")
parser.add_argument("--generate-delinks", action="store_true", help=argparse.SUPPRESS)
parser.add_argument("--generate-lcf", action="store_true", help=argparse.SUPPRESS)
args = parser.parse_args()

ROOT = Path(__file__).resolve().parent.parent
os.chdir(ROOT)
TOOLS = Path("tools")
DSD = str((TOOLS / "dsd.exe").resolve())
MWCC_ROOT = TOOLS / "mwccarm"
MWCC_VERSION = "2.0/sp2p2"       # DQV's game code (DQIV's is sp1p6): its literal pools need sp2p2 or later
LIBS_MWCC_VERSION = "2.0/sp1p2"
MSL_MWCC_VERSION = "2.0/sp2p2"   # libs/MSL: longlong2str (printf.c) is 315 halfwords off under sp1p2 and exact under sp1p5 and later; MSL ships with the compiler, so the game's build has its own (docs/DECOMP.md)
CC = MWCC_ROOT / MWCC_VERSION / "mwccarm.exe"
CC_LIBS = MWCC_ROOT / LIBS_MWCC_VERSION / "mwccarm.exe"
CC_MSL = MWCC_ROOT / MSL_MWCC_VERSION / "mwccarm.exe"
MWASM_LIBS = MWCC_ROOT / LIBS_MWCC_VERSION / "mwasmarm.exe"
LD = MWCC_ROOT / MWCC_VERSION / "mwldarm.exe"
OBJDIFF = TOOLS / "objdiff-cli.exe"
PYTHON = sys.executable

CC_FLAGS = " ".join([
    "-enum int", "-proc arm946e", "-gccext,on", "-fp soft", "-inline on,noauto",
    "-gccinc", "-interworking", "-gccdep", "-g", "-O4,p", "-char signed",
    "-Cpp_exceptions off", "-RTTI off", "-nolink", "-msgstyle gcc",
])
LIBS_CC_FLAGS = " ".join([
    "-O4,p", "-enum int", "-char signed", "-proc arm946e", "-gccext,on", "-fp soft",
    "-inline noauto", "-RTTI off", "-interworking", "-w off", "-sym on", "-gccinc",
    "-gccdep", "-nolink", "-msgstyle gcc", "-ipa file", "-str noreuse",
    "-Cpp_exceptions off",
])
LD_FLAGS = " ".join([
    "-proc arm946e", "-nostdlib", "-Cpp_exceptions off", "-interworking",
    "-m Entry", "-map closure,unused", "-msgstyle gcc", "-dead",
])

# Sections the linker must keep although nothing references them. Every
# delinked gap object is original code or data, so all of it stays: some
# overlays are only reached through tables the delinker cannot see, and
# -dead dropped them (ov020, ov024, ov037).
KEEP_SECTIONS = (".text", ".rodata", ".data", ".bss")


class Project:
    def __init__(self, version: str):
        self.version = version
        self.config = Path("config") / version
        if not self.config.is_dir():
            sys.exit(f"Version '{version}' not recognized")
        self.build = Path("build") / version
        self.extract = Path("extract") / version
        self.arm9_config = self.config / "arm9" / "config.yaml"
        self.baserom = Path("orig") / f"baserom_{GAME}_{version}.nds"
        self.arm7_bios = Path("orig") / "biosnds7.rom"
        self.delinks = self.build / "delinks"
        self.lcf = self.build / "arm9.lcf"
        self.objects = self.build / "objects.txt"
        self.elf = self.build / "arm9.o"
        self.rom_config = self.build / "build" / "rom_config.yaml"
        self.rom = Path(f"{GAME}_{version}.nds")
        self.sha1 = self.config / f"{GAME}_{version}.sha1"

    def dsd_configs(self):
        return [str(p) for p in sorted(self.config.rglob("*.txt"))]


def sources(dirs, exts):
    for d in dirs:
        if Path(d).is_dir():
            for root, _, files in os.walk(d):
                for f in sorted(files):
                    if Path(f).suffix in exts:
                        yield Path(root) / f


def includes():
    inc = [Path("include")]
    for root, dirs, _ in os.walk("libs"):
        inc += [Path(root) / d for d in dirs if d == "include"]
    return " ".join(f"-i {p}" for p in inc)


# ----------------------------------------------------------- delink + lcf
def rename_sections(path: Path, wanted):
    """Append .keep to the named sections of an ELF32 object (names only)."""
    data = bytearray(path.read_bytes())
    table = struct.unpack_from("<I", data, 32)[0]
    esize, count, names_index = struct.unpack_from("<HHH", data, 46)
    names_hdr = table + esize * names_index
    names_off, names_size = struct.unpack_from("<II", data, names_hdr + 16)
    names = bytearray(data[names_off:names_off + names_size])
    renamed = set()
    for i in range(count):
        hdr = table + esize * i
        off = struct.unpack_from("<I", data, hdr)[0]
        name = names[off:names.index(0, off)].decode("ascii")
        if name in wanted:
            struct.pack_into("<I", data, hdr, len(names))
            names.extend((name + ".keep").encode("ascii") + b"\0")
            renamed.add(name)
    if renamed:
        struct.pack_into("<II", data, names_hdr + 16, len(data), len(names))
        data.extend(names)
        path.write_bytes(data)
    return renamed


def weak_to_multidef(path: Path):
    """dsd writes a `weak` symbol with binding 14, which mwldarm drops in
    favour of a C++ file's copy of the same inline function (mwcc's binding
    13, "multiple definitions allowed"); the original's place then loses
    its code and everything after it moves. Binding 13 here too: the first
    copy in link order, the original's, is kept."""
    data = bytearray(path.read_bytes())
    table = struct.unpack_from("<I", data, 32)[0]
    esize, count = struct.unpack_from("<HH", data, 46)
    changed = False
    for i in range(count):
        hdr = table + esize * i
        if struct.unpack_from("<I", data, hdr + 4)[0] != 2:  # SHT_SYMTAB
            continue
        off, size, entsize = struct.unpack_from("<II", data, hdr + 16) + (struct.unpack_from("<I", data, hdr + 36)[0],)
        for s in range(off, off + size, entsize):
            info = data[s + 12]
            if info >> 4 == 14:
                data[s + 12] = (13 << 4) | (info & 0xF)
                changed = True
    if changed:
        path.write_bytes(data)


def generate_delinks(p: Project):
    subprocess.run([DSD, "delink", "-c", str(p.arm9_config)], check=True)
    kept = {}
    for obj in sorted(p.delinks.glob("_dsd_gap@*.o")):
        weak_to_multidef(obj)
        kept[obj.name] = sorted(rename_sections(obj, KEEP_SECTIONS))
    with open(p.delinks / "kept.txt", "w") as f:
        for name, secs in kept.items():
            f.write(f"{name} {' '.join(secs)}\n")


def generate_lcf(p: Project):
    subprocess.run([DSD, "lcf", "-c", str(p.arm9_config)], check=True)
    text = p.lcf.read_text()
    # SDK constants the linker gives (DQIV-DECOMP's names); DQV's values
    absolute = {"unk_IrqStackSize": 0x1000, "unk_SysStackSize": 0, "unk_DtcmArenaStart": 0x027e0080,
                "unk_MainArenaStart": 0x0218c1c0, "unk_ItcmArenaStart": 0x01ff82a0}
    text = text.replace("SECTIONS {\n", "SECTIONS {\n" + "".join(
        "    %s = 0x%08x;\n" % (n, v) for n, v in absolute.items()), 1)
    text = text.replace("KEEP_SECTION {", "KEEP_SECTION {\n    "
                        + ",\n    ".join(s + ".keep" for s in KEEP_SECTIONS) + ",", 1)
    for line in (p.delinks / "kept.txt").read_text().splitlines():
        name, *secs = line.split()
        for s in secs:
            text = text.replace(f"{name}({s})", f"{name}({s}.keep)")
    # data DQV's linker kept although nothing refers to it (a class's vtable
    # when no constructor of the class is linked): config/<version>/force_active.txt
    # names inside a decompiled object that other files use: config/<version>/aliases.txt
    aliases = p.config / "aliases.txt"
    if aliases.exists():
        lines = [l.split("#")[0].split() for l in aliases.read_text().splitlines()]
        # at the end of SECTIONS, where the bases have their addresses
        end = text.rindex("\n}")
        text = text[:end] + "\n" + "".join("    %s = %s + %s;\n" % tuple(l) for l in lines if l) + text[end:]
    force = p.config / "force_active.txt"
    if force.exists():
        names = [l.split("#")[0].strip() for l in force.read_text().splitlines()]
        names = [n for n in names if n]
        if names:
            text = text.replace("KEEP_SECTION {", "FORCE_ACTIVE {\n    " + ",\n    ".join(names) + "\n}\n\nKEEP_SECTION {", 1)
    # DQV's exception table is empty: the C++ runtime's .exceptix entries are
    # left to -dead (it drops them: nothing refers to them)
    text = text.replace(",\n    .exceptix\n}", "\n}", 1)
    p.lcf.write_text(text)


# ------------------------------------------------------------ build.ninja
def write_ninja(p: Project):
    with open("build.ninja", "w") as f:
        n = ninja_syntax.Writer(f)
        n.variable("python", f'"{PYTHON}"')
        bios = f"--arm7-bios {p.arm7_bios}"
        n.rule("extract", f'"{DSD}" rom extract --rom $in --output-path $output_path {bios}')
        n.rule("delink", f"$python tools/configure.py {p.version} --generate-delinks",
               description="delink")
        n.rule("lcf", f"$python tools/configure.py {p.version} --generate-lcf", description="lcf")
        n.rule("mwcc", f'"{CC}" {CC_FLAGS} {includes()} $cc_flags -d $game_version -MD -c $in -o $basedir',
               depfile="$basefile.d", description="mwcc $in")
        # a file whose copies of some inline functions the link must keep (tools/cc_localize.py)
        n.rule("mwcc_local", f'$python tools/cc_localize.py $out $suffix $symbols -- "{CC}" {CC_FLAGS} {includes()} '
               f'$cc_flags -d $game_version -MD -c $in -o $basedir',
               depfile="$basefile.d", description="mwcc $in")
        n.rule("mwcc_libs", f'"{CC_LIBS}" {LIBS_CC_FLAGS} {includes()} $cc_flags -MD -c $in -o $basedir',
               depfile="$basefile.d", description="mwcc $in")
        n.rule("mwcc_msl", f'"{CC_MSL}" {LIBS_CC_FLAGS} {includes()} $cc_flags -MD -c $in -o $basedir',
               depfile="$basefile.d", description="mwcc $in")
        n.rule("mwasm", f'"{MWASM_LIBS}" -proc arm5TE $in -o $out', description="mwasm $in")
        n.rule("mwld", f'"{LD}" {LD_FLAGS} @$objects_file $lcf_file -o $out', description="link")
        n.rule("rom_config", f'"{DSD}" rom config --elf $in --config $config_path')
        n.rule("rom_build", f'$python tools/fix_secure_id.py $out -- "{DSD}" rom build --config $in --rom $out {bios}',
               description="rom")
        n.rule("sha1", f"$python tools/sha1.py $in -c $sha1_file", description="sha1 $in")
        n.rule("check_modules", f'"{DSD}" check modules --config-path $config_path --fail')
        n.rule("objdiff", f'"{DSD}" objdiff --config-path $config_path --scratch '
               f'--compiler mwcc_30_133 --c-flags "{CC_FLAGS}" --custom-make ninja')
        n.rule("configure", f"$python tools/configure.py {p.version}", generator=True)
        n.rule("mod_objects", "$python tools/mod_objects.py $in $out $mod_objs", description="mod objects")
        n.rule("mod_config", f"$python tools/mod_config.py {p.version} $out", description="mod config")
        n.rule("mod_lcf", "$python tools/mod_lcf.py $in $out $mod_srcs", description="mod lcf")
        n.newline()

        rom_cfg = str(p.extract / "config.yaml")
        n.build(rom_cfg, "extract", str(p.baserom), variables={"output_path": str(p.extract)})

        delink_yaml = str(p.delinks / "kept.txt")  # written last by generate_delinks
        n.build(delink_yaml, "delink", p.dsd_configs() + [rom_cfg],
                implicit=["tools/configure.py"])
        n.build([str(p.lcf), str(p.objects)], "lcf", [delink_yaml] + p.dsd_configs(),
                implicit=["tools/configure.py"] + [str(f) for f in [p.config / "force_active.txt", p.config / "aliases.txt"] if f.exists()])

        local = {}
        local_txt = p.config / "localize.txt"
        if local_txt.exists():
            for line in local_txt.read_text().splitlines():
                line = line.split("#")[0].split()
                if line:
                    local[Path(line[0])] = (line[1], line[2:])
        objs = []
        for src in sources(["src", "libs"], {".c", ".cpp"}):
            out = p.build / src.with_suffix(".o")
            is_lib = src.parts[0] == "libs"
            variables = {"game_version": p.version,
                         "cc_flags": "-lang=c++" if src.suffix == ".cpp" else "-lang=c",
                         "basedir": str(out.parent), "basefile": str(out.with_suffix(""))}
            if src in local:
                variables.update(suffix=local[src][0], symbols=" ".join(local[src][1]))
                n.build(str(out), "mwcc_local", str(src), variables=variables,
                        implicit=["tools/cc_localize.py", str(local_txt)])
            else:
                n.build(str(out), ("mwcc_msl" if src.parts[1] == "MSL" else "mwcc_libs") if is_lib else "mwcc", str(src), variables=variables)
            objs.append(str(out))
        for src in sources(["libs"], {".s"}):
            out = p.build / src.with_suffix(".o")
            n.build(str(out), "mwasm", str(src))
            objs.append(str(out))

        n.build(str(p.elf), "mwld", objs + [str(p.lcf), str(p.objects), delink_yaml],
                variables={"objects_file": str(p.objects), "lcf_file": str(p.lcf)})
        n.build(str(p.rom_config), "rom_config", str(p.elf),
                variables={"config_path": str(p.arm9_config)})
        n.build(str(p.rom), "rom_build", str(p.rom_config))
        n.build("check", "check_modules", str(p.elf), variables={"config_path": str(p.arm9_config)})
        n.build("sha1", "sha1", str(p.rom), variables={"sha1_file": str(p.sha1)})
        n.build("objdiff.json", "objdiff", [delink_yaml],
                variables={"config_path": str(p.arm9_config)})
        n.build("build.ninja", "configure", implicit=["tools/configure.py"])

        # The modded build (ninja mod): the sources with DQ5_MOD parts built
        # again with it defined, linked in place of their matching builds,
        # into dqv_eur_mod.nds (not checked against the original)
        build_mod = Path("build") / f"{p.version}_mod"
        mods, mod_srcs = [], []
        for src in sources(["src"], {".c", ".cpp"}):
            if "DQ5_MOD" not in src.read_text(encoding="utf-8", errors="ignore"):
                continue
            out = build_mod / src.with_suffix(".o")
            n.build(str(out), "mwcc", str(src),
                    variables={"game_version": p.version,
                               "cc_flags": ("-lang=c++" if src.suffix == ".cpp" else "-lang=c") + " -d DQ5_MOD",
                               "basedir": str(out.parent), "basefile": str(out.with_suffix(""))})
            mods.append(str(out))
            mod_srcs.append(src.as_posix() + "=" + out.as_posix())
        objects_mod = build_mod / "objects.txt"
        n.build(str(objects_mod), "mod_objects", str(p.objects), implicit=["tools/mod_objects.py"] + mods,
                variables={"mod_objs": " ".join(mods)})
        elf_mod = build_mod / "arm9.o"
        mod_objs = [o for o in objs if Path(o).name not in {Path(x).name for x in mods}] + mods
        # the modded files padded to their original sizes: nothing after them moves
        # (their sizes from a first link without the padding, its map)
        elf_pre = build_mod / "pre" / "arm9.o"
        n.build(str(elf_pre), "mwld", mod_objs + [str(p.lcf), str(objects_mod), delink_yaml],
                implicit_outputs=[str(elf_pre) + ".xMAP"],
                variables={"objects_file": str(objects_mod), "lcf_file": str(p.lcf)})
        lcf_mod = build_mod / "arm9.lcf"
        n.build(str(lcf_mod), "mod_lcf", [str(p.lcf), str(elf_pre) + ".xMAP"], implicit=["tools/mod_lcf.py"] + mods,
                variables={"mod_srcs": " ".join(mod_srcs)})
        n.build(str(elf_mod), "mwld", mod_objs + [str(lcf_mod), str(objects_mod), delink_yaml],
                variables={"objects_file": str(objects_mod), "lcf_file": str(lcf_mod)})
        cfg_mod = build_mod / "config" / "arm9" / "config.yaml"
        n.build(str(cfg_mod), "mod_config", [str(p.arm9_config)], implicit=["tools/mod_config.py"])
        rom_config_mod = build_mod / "build" / "rom_config.yaml"
        n.build(str(rom_config_mod), "rom_config", str(elf_mod), implicit=[str(cfg_mod)],
                variables={"config_path": str(cfg_mod)})
        n.build(f"{GAME}_{p.version}_mod.nds", "rom_build", str(rom_config_mod))
        n.build("mod", "phony", f"{GAME}_{p.version}_mod.nds")
        n.default("sha1")


def main():
    p = Project(args.version)
    if args.generate_delinks:
        generate_delinks(p)
    elif args.generate_lcf:
        generate_lcf(p)
    else:
        if not p.sha1.exists():
            digest = hashlib.sha1(p.baserom.read_bytes()).hexdigest()
            p.sha1.write_text(f"{digest} {GAME}_{p.version}.nds\n")
        write_ninja(p)


if __name__ == "__main__":
    main()
