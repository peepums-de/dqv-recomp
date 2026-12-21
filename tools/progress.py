"""How much of DQV's ARM9 code is decompiled, counted as the dashboard counts
it (tools/dashboard/server.py): the game's code matched in C/C++ (src/, less
the functions still parked as asm) and the libraries built from source
(libs/), against all code less Nintendo's encrypted parts that are left out
(the secure area's filler and DS Protect: see the README).

    python tools/progress.py
"""
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent / "dashboard"))
import server  # noqa: E402

t = server.tree(Path(".").resolve())
game = t.done - t.asm
print("%.2f%% decompiled (%d of %d bytes of code)" % (100.0 * (game + t.libs) / t.total, game + t.libs, t.total))
print("  game code matched in C: %.2f%% (%d bytes)" % (100.0 * game / t.total, game))
print("  libraries from source: %.2f%% (%d bytes)" % (100.0 * t.libs / t.total, t.libs))
print("  parked as asm: %.2f%% (%d bytes), not decompiled yet: %.2f%% (%d bytes)"
      % (100.0 * t.asm / t.total, t.asm, 100.0 * (t.total - t.done - t.libs) / t.total, t.total - t.done - t.libs))
print("left out (Nintendo's encrypted code, not counted): %d bytes" % t.out)
