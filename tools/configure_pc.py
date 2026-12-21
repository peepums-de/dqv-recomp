#!/usr/bin/env python3
"""Writes build/pc/build.ninja: the game compiled natively for 32-bit x86
Windows with clang (llvm-mingw), see docs/PC.md.

    python tools/configure_pc.py
    ninja -f build/pc/build.ninja

--release: a release build (runtime/src/version.h, DQV_RELEASE) in
build/pc-release, out/pc-release/dqv.exe

Needs the matching build first (its link map build/eur/arm9.o.xMAP gives
every global's retail address): python tools/configure.py eur; ninja
"""
import argparse
import os
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).parent))
import ninja_syntax  # noqa: E402

ROOT = Path(__file__).resolve().parent.parent
os.chdir(ROOT)
# --release: what testers use left out (runtime/src/version.h); its own folders
# (not when configure_thor.py imports this file for its lists)
RELEASE = Path(sys.argv[0]).name == "configure_pc.py" and "--release" in sys.argv[1:]
# DQV_PC_BUILD=name: another build folder and exe (build/<name>, out/<name>), so
# two workers can build at once
NAME = os.environ.get("DQV_PC_BUILD", "pc-release" if RELEASE else "pc")
B = Path("build") / NAME
OUT = Path("out") / NAME
PYTHON = sys.executable
TARGET = "i686-w64-mingw32"

# Library sources the PC build leaves out: the C library and the compiler's
# runtime are the host's, and the startup code, the CPU state, caches,
# protection unit and exception vectors have no meaning on the PC (pc/sdk/
# has what the game calls of them).
EXCLUDE = {
    "libs/MSL",
    "libs/Runtime",
    "libs/NitroSDK/src/init/crt0.c",
    # the DMA starters: pc/sdk/mi_dma_pc.c (the PC does the transfer)
    "libs/NitroSDK/src/mi/mi_dma_itcm.c",
    # replaced by a copy in pc/game/ (reason in that file)
    "src/main/dss/Random.cpp",
}

# C files that write the geometry ports (pc/include/pc_gxport.h): compiled
# as C++ (inside extern "C", so their names stay C's)
CXX_FROM_C = {
    "libs/NitroSDK/src/gx/g3.c",
    "libs/NitroSDK/src/gx/gx_vramcnt.c",  # (VRAMCNT: pc_gxport.h too)
    "libs/NitroSDK/src/gx/g3x.c",
    "libs/NitroSDK/src/gx/g3_util.c",
    "libs/NitroSystem/src/g2d/g2d_softsprite.c",
    "libs/NitroSystem/src/g3d/g3d_gecom.c",
    "libs/NitroSystem/src/g3d/g3d_sbc.c",
}

# runtime/src files built into the PC host unchanged (shared with the Thor)
RUNTIME_SHARED = ["gx3d.cpp", "texnames.cpp", "snd_native.cpp", "wide.cpp", "windows.cpp", "party.cpp",
                  "town.cpp", "turns.cpp", "enhance.cpp", "sound.cpp", "gameinfo.cpp", "achievements.cpp",
                  "gl_present.cpp", "describe.cpp", "romcheck.cpp", "saves.cpp", "worldmap.cpp"]

# RetroAchievements' client, as runtime/build_android.sh builds it (ROM hashing on,
# no encrypted-ROM hashing, no RAIntegration or libretro parts)
RA = Path("ref/rcheevos")
RA_DEFS = ["-DRC_CLIENT_SUPPORTS_HASH", "-DRC_HASH_NO_ENCRYPTED", f"-I{(RA / 'include').as_posix()}"]
RA_SKIP = ("raintegration", "rc_libretro", "/aes.c", "/hash_encrypted.c")

COMMON = [
    f"--target={TARGET}", "-O2", "-g", "-gcodeview",
    "-fsigned-char", "-fwrapv", "-fno-strict-aliasing", "-fno-delete-null-pointer-checks",
    "-fdata-sections", "-ffunction-sections", "-fno-common", "-mno-ms-bitfields",
    "-fno-omit-frame-pointer",
    "-w", "-ferror-limit=50",
]
# the game's code: no SSE (its globals sit at retail addresses, 4-byte aligned
# where clang would assume its own 16-byte placement for vector moves)
GAME_ARCH = ["-mno-sse"]
GAME_CXX = ["-std=gnu++03", "-fno-exceptions", "-fno-rtti", "-fno-threadsafe-statics",
            "-fno-c++-static-destructors", "-fno-use-cxa-atexit"]
GAME_C = ["-std=gnu99", "-Wno-error=implicit-function-declaration", "-Wno-error=implicit-int", "-Wno-error=int-conversion", "-Wno-error=incompatible-pointer-types"]
GAME_DEFS = ["-include", "pc/include/pc_prefix.h", "-DDQ5_MOD"]  # the Thor build's game changes (the modded ROM)
HOST_CXX = ["-msse2", "-mfpmath=sse", "-std=gnu++17", "-fno-exceptions", "-fno-rtti", "-DDQ5_PC_HOST=1", "-DDQ5_NATIVE=1"]
if RELEASE:
    HOST_CXX += ["-DDQV_RELEASE=1"]
HOST_INC = ["-Ipc/host", "-Ipc/include", "-Iruntime/src", "-Ipc/include/host"] + RA_DEFS  # the host's (and pc_check.py's)


def includes():
    inc = [Path("pc/include/override"), Path("pc/include"), Path("include")]
    for root, dirs, _ in os.walk("libs"):
        dirs.sort()
        inc += [Path(root) / d for d in dirs if d == "include"]
    return [f"-I{p.as_posix()}" for p in inc]


def excluded(path: Path):
    p = path.as_posix()
    return any(p == e or p.startswith(e + "/") for e in EXCLUDE)


def sources(dirs, exts):
    for d in dirs:
        for root, dirnames, files in os.walk(d):
            dirnames.sort()
            for f in sorted(files):
                p = Path(root) / f
                if p.suffix in exts and not excluded(p):
                    yield p


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--release", action="store_true", help="a release build (testers' features left out)")
    ap.parse_args()

    B.mkdir(parents=True, exist_ok=True)
    OUT.mkdir(parents=True, exist_ok=True)
    # a test build keeps its data folder next to the exe (data\, as before);
    # a release uses %LOCALAPPDATA% (pc/host/main.cpp data_folder)
    portable = OUT / "portable.txt"
    if RELEASE:
        portable.unlink(missing_ok=True)
    elif not portable.exists():
        portable.write_text("With this file next to dqv.exe, the game keeps its data in the data folder here.\n"
                            "Without it: in %LOCALAPPDATA%\\DQV Recompiled.\n", newline="\r\n")
    inc = " ".join(includes())
    with open(B / "build.ninja", "w", newline="\n") as f:
        n = ninja_syntax.Writer(f)
        n.variable("builddir", B.as_posix())
        n.variable("python", f'"{PYTHON}"')
        n.variable("inc", inc)
        n.rule("cxx", f"clang++ {' '.join(COMMON + GAME_ARCH + GAME_CXX + GAME_DEFS)} $inc -MD -MF $out.d -c $in -o $out",
               depfile="$out.d", deps="gcc", description="c++ $in")
        n.rule("cc", f"clang {' '.join(COMMON + GAME_ARCH + GAME_C + GAME_DEFS)} $inc -MD -MF $out.d -c $in -o $out",
               depfile="$out.d", deps="gcc", description="cc $in")
        n.rule("host", f"clang++ {' '.join(COMMON + HOST_CXX)} $hinc -MD -MF $out.d -c $in -o $out",
               depfile="$out.d", deps="gcc", description="host $in")
        n.rule("rcheevos", f"clang {' '.join(COMMON + ['-msse2', '-std=c99'] + RA_DEFS)} -MD -MF $out.d -c $in -o $out",
               depfile="$out.d", deps="gcc", description="rcheevos $in")
        # dqv.exe's icon and version information (pc/dqv.rc, docs/RELEASE.md 3.6)
        ver = {k: re.search(rf"#define DQV_VERSION_{k} (\d+)", Path("runtime/src/version.h").read_text()).group(1)
               for k in ("MAJOR", "MINOR", "PATCH")}
        vdefs = " ".join(f"-DDQV_VERSION_{k}={v}" for k, v in ver.items())
        n.rule("windres", f"{TARGET}-windres {vdefs} -I. -i $in -o $out -O coff",
               description="windres $in")
        n.rule("objfix", "$python tools/pc_objfix.py $in $out --map build/eur/arm9.o.xMAP",
               description="objfix $in")
        LINK = ("clang++ --target=" + TARGET + " -fuse-ld=lld -g -Wl,--pdb= -static "
                "-Wl,--image-base=0x10000000 -Wl,--disable-dynamicbase -Wl,--disable-high-entropy-va "
                "-Wl,--large-address-aware -Wl,--stack,0x100000 -municode -mwindows -Wl,-Map=" + (OUT / "dqv.map").as_posix())
        LIBS = "-lgdiplus -lopengl32 -lgdi32 -luser32 -lwinmm -lole32 -lxinput -lcomdlg32 -lshell32 -lbcrypt -lws2_32 -lwinhttp -lshlwapi -lhid -lsetupapi -l:libwinpthread.a"
        n.rule("linkprep", f'$python tools/pc_linkprep.py --out $builddir/gen --link "{LINK} {LIBS}" @$builddir/linkprep.rsp',
               rspfile="$builddir/linkprep.rsp", rspfile_content="$in_newline", description="linkprep")
        n.rule("link", f"{LINK} -o $out @$out.rsp {LIBS}",
               rspfile="$out.rsp", rspfile_content="$in_newline", description="link $out")
        n.newline()

        game = []
        for src in sources(["src", "libs", "pc/sdk", "pc/game"], {".c", ".cpp"}):
            obj = B / "obj" / src.with_suffix(".o")
            if src.as_posix() in CXX_FROM_C:
                wrap = B / "wrap" / src.with_suffix(".cpp")
                wrap.parent.mkdir(parents=True, exist_ok=True)
                text = (f'// generated: {src.as_posix()} as C++ (tools/configure_pc.py, CXX_FROM_C)\n'
                        f'extern "C" {{\n#include "{(ROOT / src).as_posix()}"\n}}\n')
                if not wrap.exists() or wrap.read_text() != text:
                    wrap.write_text(text, newline="\n")
                n.build(obj.as_posix(), "cxx", wrap.as_posix(), implicit=[src.as_posix()])
            else:
                n.build(obj.as_posix(), "cxx" if src.suffix == ".cpp" else "cc", src.as_posix())
            game.append(obj)
        fixed = []
        for obj in game:
            out = obj.with_suffix(".fix.o")
            n.build(out.as_posix(), "objfix", obj.as_posix(),
                    implicit=["tools/pc_objfix.py", "build/eur/arm9.o.xMAP", "pc/hooks.txt"])
            fixed.append(out)
        n.build("fixed", "phony", [o.as_posix() for o in fixed])
        n.newline()

        hinc = " ".join(HOST_INC)
        host = []
        # the Thor runtime's files the PC host uses as they are
        runtime = [Path("runtime/src") / f for f in RUNTIME_SHARED]
        for src in list(sources(["pc/host"], {".cpp"})) + runtime:
            obj = B / "obj" / src.with_suffix(".o")
            n.build(obj.as_posix(), "host", src.as_posix(), variables={"hinc": hinc})
            host.append(obj)
        for sub in ["", "rapi", "rcheevos", "rhash"]:
            for src in sorted((RA / "src" / sub).glob("*.c")):
                if any(k in src.as_posix() for k in RA_SKIP):
                    continue
                obj = B / "obj" / src.with_suffix(".o")
                n.build(obj.as_posix(), "rcheevos", src.as_posix())
                host.append(obj)
        gen = B / "gen"
        gen_srcs = [gen / "pc_abs.s", gen / "pc_tables.cpp", gen / "pc_stubs.cpp"]
        n.build([g.as_posix() for g in gen_srcs], "linkprep", [o.as_posix() for o in fixed + host],
                implicit=["tools/pc_linkprep.py", "config/eur/arm9/symbols.txt", "config/eur/arm9/relocs.txt"])
        gen_objs = []
        for g in gen_srcs:
            obj = g.with_suffix(".o")
            n.build(obj.as_posix(), "host", g.as_posix(), variables={"hinc": hinc})
            gen_objs.append(obj)
        res = B / "obj" / "pc" / "dqv.res.o"
        n.build(res.as_posix(), "windres", "pc/dqv.rc", implicit=["art/dqv.ico", "runtime/src/version.h"])
        exe = OUT / "dqv.exe"
        n.build(exe.as_posix(), "link", [o.as_posix() for o in fixed + host + gen_objs] + [res.as_posix()])
        n.default(exe.as_posix())
    print(f"wrote {B / 'build.ninja'}")


if __name__ == "__main__":
    main()
