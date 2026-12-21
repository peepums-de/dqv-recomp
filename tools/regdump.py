"""mwccarm's own register allocation for one function, read out of the running
compiler (tools/mwreg/, Windows only: a small debugger on mwccarm 2.0 sp2p2).

    python tools/regdump.py SRC FUNC_SUBSTR [extra compiler flags] > out.txt

SRC is compiled with the game flags and -DNONMATCHING (so a parked function's C
is what is shown). FUNC_SUBSTR is matched against the function's plain name
(`drawPrize`, not the mangled one). Output: the compiler's internal code going
into register colouring (virtual registers r16 and up; r0-r15 are the real
ones), then for each colouring pass the nodes in the order they are coloured,
with the register each got, its spill cost, its name when it is a source
variable (`@123` is a compiler temporary made from one) and its neighbours.
docs/DECOMP.md "Tools: the register allocator read out" has the model.
"""
import os
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
MWCC = os.path.join(ROOT, "tools", "mwccarm", "2.0", "sp2p2", "mwccarm.exe")
FLAGS = ("-enum int -proc arm946e -gccext,on -fp soft -inline on,noauto -gccinc "
         "-interworking -g -O4,p -char signed -Cpp_exceptions off -RTTI off "
         "-nolink -msgstyle gcc").split()
INCS = ["-i", "include", "-i", "libs/MSL/include", "-i", "libs/NitroSDK/include",
        "-i", "libs/NitroSystem/include", "-i", "libs/Runtime/include"]

src, fn = sys.argv[1], sys.argv[2]
obj = os.path.join("build", "regdump_%s.o" % os.path.basename(src).split(".")[0])
os.makedirs(os.path.join(ROOT, "build"), exist_ok=True)
cmd = [sys.executable, os.path.join(ROOT, "tools", "mwreg", "mwreg.py"), fn, "--", MWCC] + FLAGS + \
      ["-DNONMATCHING"] + sys.argv[3:] + INCS + ["-c", src, "-o", obj]
sys.exit(subprocess.run(cmd, cwd=ROOT).returncode)
