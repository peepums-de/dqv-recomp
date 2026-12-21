"""The dashboard's overall progress bar as a picture (SVG) for the README:
the share of the game's ARM9 code decompiled on master (game code matched in
C and the libraries built from source; parked asm not counted; Nintendo's
encrypted code left out), counted as the dashboard and tools/progress.py
count it, with its legend and totals.

    python tools/dashboard/badge.py [--root .] [-o docs/progress.svg]

Light and dark follow the viewer's colour scheme (the dashboard's colours).
"""
import argparse
import datetime
from pathlib import Path

import server

W, H = 880, 196
PAD = 24


def fmt_bytes(n):
    return f"{n / 1024:,.0f} KB" if n < 1024 * 1024 else f"{n / 1024 / 1024:.2f} MB"


def svg(total, done, asm, libs, out, funcs, funcs_done, funcs_asm, funcs_lib, funcs_out):
    game = done - asm  # parked asm is not decompiled
    pct = 100 * (game + libs) / total
    bar_w = W - 2 * PAD
    parts = [(game, "done"), (libs, "lib"), (asm, "asm")]
    x, rects = PAD, []
    for n, c in parts:
        w = bar_w * n / total
        rects.append(f'<rect class="{c}" x="{x:.2f}" y="78" width="{w:.2f}" height="16"/>')
        x += w
    left = funcs - funcs_done - funcs_asm - funcs_lib - funcs_out
    sep = "  ·  "
    stats = sep.join([f"{fmt_bytes(game)} game code matched in C", f"{fmt_bytes(libs)} libraries from source",
                      f"{fmt_bytes(asm)} parked as asm", f"{fmt_bytes(total - done - libs)} not decompiled yet"])
    stats2 = sep.join([f"{funcs_done:,} game functions matched", f"{funcs_asm} parked", f"{left:,} to go",
                       f"{fmt_bytes(out)} of Nintendo's encrypted code left out (see below)"])
    legend, lx = [], PAD
    for c, label in (("done", "Game code in C"), ("lib", "Library from source"),
                     ("asm", "In a C file, still asm (parked)"), ("todo", "Not decompiled")):
        legend.append(f'<rect class="{c}" x="{lx}" y="161" width="10" height="10" rx="2"/>'
                      f'<text class="dim" x="{lx + 16}" y="170">{label}</text>')
        lx += 16 + 7 * len(label) + 26
    return f"""<svg xmlns="http://www.w3.org/2000/svg" width="{W}" height="{H}" viewBox="0 0 {W} {H}">
<style>
  .bg {{ fill: #ffffff; stroke: #d9dde6; }} .text {{ fill: #1b1f29; }} .dim {{ fill: #5d6576; }}
  .done {{ fill: #2e9a69; }} .asm {{ fill: #cc5a26; }} .lib {{ fill: #3a6fc4; }} .todo {{ fill: #dfe3eb; }}
  @media (prefers-color-scheme: dark) {{
    .bg {{ fill: #171b24; stroke: #2a3142; }} .text {{ fill: #e6e8ee; }} .dim {{ fill: #8a93a6; }}
    .done {{ fill: #3fb27f; }} .asm {{ fill: #e0703d; }} .lib {{ fill: #4f86d9; }} .todo {{ fill: #2a3142; }}
  }}
  text {{ font-family: system-ui, -apple-system, "Segoe UI", Helvetica, Arial, sans-serif; font-size: 13px; }}
  .big {{ font-size: 40px; font-weight: 700; }} .sub {{ font-size: 15px; }}
</style>
<rect class="bg" x="0.5" y="0.5" width="{W - 1}" height="{H - 1}" rx="14"/>
<text class="text big" x="{PAD}" y="62">{pct:.2f}%</text>
<text class="dim sub" x="{PAD + 150}" y="60">of the game's ARM9 code decompiled</text>
<clipPath id="r"><rect x="{PAD}" y="78" width="{bar_w}" height="16" rx="8"/></clipPath>
<g clip-path="url(#r)"><rect class="todo" x="{PAD}" y="78" width="{bar_w}" height="16"/>{"".join(rects)}</g>
<text class="dim" x="{PAD}" y="120">{stats}</text>
<text class="dim" x="{PAD}" y="140">{stats2}</text>
{"".join(legend)}
<text class="dim" x="{W - PAD}" y="170" text-anchor="end">updated {datetime.date.today().isoformat()}</text>
</svg>
"""


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--root", default=str(server.ROOT), help="the checkout to count (default: this one)")
    ap.add_argument("-o", "--out", default="docs/progress.svg")
    a = ap.parse_args()
    t = server.tree(Path(a.root))
    mods = [server.module_summary(m) for m in t.modules]
    s = lambda k: sum(m[k] for m in mods)
    Path(a.out).write_text(svg(t.total, t.done, t.asm, t.libs, t.out, s("funcs"), s("funcs_done"), s("funcs_asm"),
                               s("funcs_lib"), s("funcs_out")), encoding="utf-8", newline="\n")
    print(f"{a.out}: {100 * (t.done - t.asm + t.libs) / t.total:.2f}% decompiled")


if __name__ == "__main__":
    main()
