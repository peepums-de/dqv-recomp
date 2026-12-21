#!/usr/bin/env python3
"""Writes build/thor/build.ninja: the game compiled natively for the Thor
(32-bit ARM Android) with clang, the way the Windows build is (docs/PC.md,
docs/THOR_NATIVE.md), into out/thor/libdq5.so.

    python tools/configure_thor.py
    ninja -f build/thor/build.ninja

--release: a release build (runtime/src/version.h, DQV_RELEASE) into
out/thor-release/libdq5.so (DQ5_RELEASE=1 sh runtime/build_android.sh
packages it)

Needs the matching build first (its link map build/eur/arm9.o.xMAP gives
every global's retail address), clang with the ARM target and lld on PATH,
and the Android sysroot in ref/ndk (docs/THOR_NATIVE.md, "Setting up").

A game file is compiled in three steps: clang to LLVM's text form, then
tools/thor_irfix.py puts its globals at their retail addresses (each
becomes a reference to an absolute symbol; the compiled value stays as the
initial value), then clang to an object.
"""
import argparse
import os
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).parent))
import ninja_syntax  # noqa: E402
import configure_pc as pc  # noqa: E402  (the PC build's lists: what is left out, what is shared)

ROOT = Path(__file__).resolve().parent.parent
os.chdir(ROOT)
# --test: the test harness instead (thor/test/harness.cpp, docs/THOR_NATIVE.md
# "Testing without the Thor"): the same code as a 32-bit ARM Linux program,
# built against the ARM Debian in ref/armel, into out/armtest/dqv_test
TEST = "--test" in sys.argv[1:]
# --release: what testers use left out (runtime/src/version.h); its own folders
RELEASE = "--release" in sys.argv[1:]
NAME = os.environ.get("DQV_THOR_BUILD", ("armtest" if TEST else "thor") + ("-release" if RELEASE else ""))
B = Path("build") / NAME
OUT = Path("out") / NAME
PYTHON = sys.executable
NDK = Path("ref/ndk")
ARMEL = Path("ref/armel")

if TEST:
    TGT = ["--target=arm-linux-gnueabi", f"--sysroot={ARMEL.as_posix()}",
           f"--gcc-install-dir={(ARMEL / 'usr/lib/gcc/arm-linux-gnueabi/12').as_posix()}"]
else:
    TGT = ["--target=armv7a-linux-androideabi26", f"--sysroot={(NDK / 'sysroot').as_posix()}"]
BASE = TGT + ["-fPIC", "-O2", "-gline-tables-only",
              "-fsigned-char", "-fwrapv", "-fno-strict-aliasing", "-fno-delete-null-pointer-checks",
              "-fdata-sections", "-ffunction-sections", "-fno-common", "-fno-omit-frame-pointer",
              "-w", "-ferror-limit=50"]
# The game's code: ARMv7 without the divide instructions, so every division
# calls __aeabi_idiv and the like, which thor/host/div.cpp gives the DS's
# results for a zero divisor (the quotient is the dividend, the remainder 0).
GAME_ARCH = ["-march=armv7-a", "-mfpu=vfpv3-d16", "-mfloat-abi=softfp", "-mthumb"]
HOST_ARCH = ["-march=armv8-a", "-mfpu=neon-fp-armv8", "-mfloat-abi=softfp", "-mthumb"]
GAME_DEFS = ["-include", "pc/include/pc_prefix.h", "-DDQ5_MOD", "-DDQ5_THOR"]
HOST_CXX = ["-std=gnu++17", "-fno-exceptions", "-fno-rtti", "-DDQ5_NATIVE=1", "-DDQ5_THOR_HOST=1"]
if TEST:
    # one output and no JNI (DQ5_PC_HOST, as the Windows build), drawn off-screen
    HOST_CXX += ["-DDQ5_PC_HOST=1", "-DDQ5_HEADLESS=1", "-D_FILE_OFFSET_BITS=64"]  # (64-bit file sizes: Docker's mounts)
if RELEASE:
    HOST_CXX += ["-DDQV_RELEASE=1"]
HOST_INC = ["-Ithor/host", "-Ipc/host", "-Ipc/include", "-Iruntime/src"] + pc.RA_DEFS

# pc/host files the Thor uses as they are (the DS's hardware; pc/host/pc_plat.h
# is their operating system)
PC_HOST = ["cpu.cpp", "arm7.cpp", "rom.cpp", "vram.cpp", "ds2d.cpp", "gx.cpp", "modules.cpp", "hooks_pc.cpp",
           "callgame_pc.cpp", "runtime_glue.cpp"]
# runtime/src: the files shared with the Windows build, and the app's JNI
RUNTIME = pc.RUNTIME_SHARED + ([] if TEST else ["main_android.cpp", "setup_android.cpp"])


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--test", action="store_true", help="the test harness (ARM Linux, run under emulation)")
    ap.add_argument("--release", action="store_true", help="a release build (testers' features left out)")
    ap.parse_args()

    B.mkdir(parents=True, exist_ok=True)
    OUT.mkdir(parents=True, exist_ok=True)
    inc = " ".join(pc.includes())
    with open(B / "build.ninja", "w", newline="\n") as f:
        n = ninja_syntax.Writer(f)
        n.variable("builddir", B.as_posix())
        n.variable("python", f'"{PYTHON}"')
        n.variable("inc", inc)
        game_cxx = " ".join(BASE + GAME_ARCH + pc.GAME_CXX + GAME_DEFS)
        game_c = " ".join(BASE + GAME_ARCH + pc.GAME_C + GAME_DEFS)
        host = " ".join(BASE + HOST_ARCH + HOST_CXX)
        n.rule("ll_cxx", f"clang++ {game_cxx} $inc -MD -MF $out.d -S -emit-llvm $in -o $out",
               depfile="$out.d", deps="gcc", description="c++ $in")
        n.rule("ll_cc", f"clang {game_c} $inc -MD -MF $out.d -S -emit-llvm $in -o $out",
               depfile="$out.d", deps="gcc", description="cc $in")
        n.rule("irfix", "$python tools/thor_irfix.py $in $out --src $src --map build/eur/arm9.o.xMAP",
               description="irfix $src")
        n.rule("obj", f"clang {' '.join(BASE + GAME_ARCH)} -c $in -o $out", description="obj $in")
        n.rule("host", f"clang++ {host} $hinc -MD -MF $out.d -c $in -o $out",
               depfile="$out.d", deps="gcc", description="host $in")
        n.rule("asm", f"clang {' '.join(TGT)} -c $in -o $out", description="asm $in")
        n.rule("rcheevos", f"clang {' '.join(BASE + HOST_ARCH + ['-std=c99', '-D_GNU_SOURCE'] + pc.RA_DEFS)} -MD -MF $out.d -c $in -o $out",
               depfile="$out.d", deps="gcc", description="rcheevos $in")
        if TEST:
            # a fixed image well above the DS's addresses, as the Windows build's
            LINK = ("clang++ " + " ".join(TGT) + " -fuse-ld=lld -no-pie -Wl,--image-base=0x10000000 "
                    f"-Wl,-z,noexecstack -Wl,--gc-sections -Wl,-Map={(OUT / 'dqv_test.map').as_posix()}")
            LIBS = "-lEGL -lGLESv2 -lz -lm -ldl -lpthread"
        else:
            LINK = ("clang++ " + " ".join(TGT) + " -shared -fuse-ld=lld -Wl,-z,noexecstack -Wl,--no-undefined "
                    "-Wl,-Bsymbolic -Wl,--version-script=thor/exports.map -Wl,--gc-sections "
                    # (named, so that libdq5pre.so's loading of it is the one Java finds)
                    "-Wl,-soname,libdq5.so "
                    f"-resource-dir {(NDK / 'res').as_posix()} --rtlib=compiler-rt -static-libstdc++ "
                    f"-Wl,-Map={(OUT / 'libdq5.map').as_posix()}")
            LIBS = f"-L{(NDK / 'rt/arm').as_posix()} -llog -landroid -lEGL -lGLESv3 -lz -lm -ldl"
        hinc = " ".join(HOST_INC)
        n.rule("linkprep", f'$python tools/thor_linkprep.py --out $builddir/gen --link "{LINK}" '
               f'--cc "clang++ {host} {hinc}" @$builddir/linkprep.rsp --libs "{LIBS}"',
               rspfile="$builddir/linkprep.rsp", rspfile_content="$in_newline", description="linkprep")
        n.rule("link", f"{LINK} -o $out @$builddir/gen/wrap.rsp @$out.rsp {LIBS}",
               rspfile="$out.rsp", rspfile_content="$in_newline", description="link $out")
        n.newline()

        game = []
        for src in pc.sources(["src", "libs", "pc/sdk", "pc/game"], {".c", ".cpp"}):
            ll = B / "obj" / src.with_suffix(".ll")
            fix = B / "obj" / src.with_suffix(".fix.ll")
            obj = B / "obj" / src.with_suffix(".o")
            if src.as_posix() in pc.CXX_FROM_C:
                wrap = B / "wrap" / src.with_suffix(".cpp")
                wrap.parent.mkdir(parents=True, exist_ok=True)
                text = (f'// generated: {src.as_posix()} as C++ (tools/configure_thor.py, CXX_FROM_C)\n'
                        f'extern "C" {{\n#include "{(ROOT / src).as_posix()}"\n}}\n')
                if not wrap.exists() or wrap.read_text() != text:
                    wrap.write_text(text, newline="\n")
                n.build(ll.as_posix(), "ll_cxx", wrap.as_posix(), implicit=[src.as_posix()])
            else:
                n.build(ll.as_posix(), "ll_cxx" if src.suffix == ".cpp" else "ll_cc", src.as_posix())
            n.build(fix.as_posix(), "irfix", ll.as_posix(), variables={"src": src.as_posix()},
                    implicit=["tools/thor_irfix.py", "build/eur/arm9.o.xMAP", "pc/hooks.txt", "pc/datamap.txt",
                              "thor/leave_native.txt"])
            n.build(obj.as_posix(), "obj", fix.as_posix())
            game.append(obj)
        n.build("game", "phony", [o.as_posix() for o in game])
        n.newline()

        hostobjs = []
        srcs = sorted(Path("thor/host").glob("*.cpp")) + [Path("pc/host") / f for f in PC_HOST] + \
            [Path("runtime/src") / f for f in RUNTIME] + (sorted(Path("thor/test").glob("*.cpp")) if TEST else [])
        for src in srcs:
            obj = B / "obj" / src.with_suffix(".o")
            n.build(obj.as_posix(), "host", src.as_posix(), variables={"hinc": hinc})
            hostobjs.append(obj)
        for src in sorted(Path("thor/host").glob("*.S")):
            obj = B / "obj" / src.with_suffix(".o")
            n.build(obj.as_posix(), "asm", src.as_posix())
            hostobjs.append(obj)
        for sub in ["", "rapi", "rcheevos", "rhash"]:
            for src in sorted((pc.RA / "src" / sub).glob("*.c")):
                if any(k in src.as_posix() for k in pc.RA_SKIP):
                    continue
                obj = B / "obj" / src.with_suffix(".o")
                n.build(obj.as_posix(), "rcheevos", src.as_posix())
                hostobjs.append(obj)
        gen = B / "gen"
        gen_objs = [gen / "pc_abs.o", gen / "pc_tables.o", gen / "pc_stubs.o"]
        n.build([g.as_posix() for g in gen_objs] + [(gen / "wrap.rsp").as_posix()], "linkprep",
                [o.as_posix() for o in game + hostobjs],
                implicit=["tools/thor_linkprep.py", "config/eur/arm9/symbols.txt", "config/eur/arm9/relocs.txt",
                          "pc/hooks.txt"])
        lib = OUT / ("dqv_test" if TEST else "libdq5.so")
        n.build(lib.as_posix(), "link", [o.as_posix() for o in game + hostobjs + gen_objs],
                implicit=[(gen / "wrap.rsp").as_posix()] + ([] if TEST else ["thor/exports.map"]))
        n.default(lib.as_posix())
    print(f"wrote {B / 'build.ninja'}")


if __name__ == "__main__":
    main()
