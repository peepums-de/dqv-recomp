"""The knowledge base as pages: docs/kb/README.md (every module, what it does)
and a page per module (per source folder for the big ones) listing each
function, where it is and what it does, from docs/kb/modules.json and
docs/kb/functions/<module>.json (keys: function addresses, "0x0212c630").
The dashboard shows the same data (tools/dashboard/server.py).

    python tools/kb.py

Run it after adding descriptions; the pages are written, never edited.
"""
import json
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent / "dashboard"))
import server  # noqa: E402

ROOT = Path(".").resolve()
KB = ROOT / "docs" / "kb"
SPLIT = 1500  # a module with more functions gets a page per source folder

INTRO = """# DQV knowledge base

What the code of Dragon Quest V (Nintendo DS) does, module by module and
function by function, as far as this decompilation has worked it out. It is
written for people who want to learn how a DS game is put together: open a
module, then a source file, and read what each function is for.

- **Modules**: the DS loads the main program at start-up and swaps
  *overlays* (ov000, ov001, ...) in and out of memory as the game needs them:
  battles, towns, the world map, each minigame and menu has its own.
- **Functions** are listed by source file, with their address in the game's
  memory and, where written, what they do. Names come from the decompilation
  (some still placeholders such as `unkfunc_...` where nothing gives the real
  name). Library functions (Nintendo's SDK, the compiler's runtime) are listed
  by file only.
- The descriptions live in `docs/kb/modules.json` and
  `docs/kb/functions/<module>.json`; these pages are generated from them by
  `tools/kb.py`.
"""


def esc(t):
    return t.replace("|", "\\|").replace("\n", " ")


def rows_by_unit(m, funcs_kb):
    out = {}
    for r in m["funcs"]:
        unit = m["units"][r[4]]["path"] if r[4] >= 0 else "(not decompiled yet)"
        out.setdefault(unit, []).append((r[0], r[1], server.demangle(r[2]), funcs_kb.get("0x%08x" % r[0], ""), r[5]))
    return out


def unit_section(unit, rows):
    lines = [f"### `{unit}`", "", "| Function | Address | What it does |", "|---|---|---|"]
    for addr, size, name, desc, st in sorted(rows):
        note = desc or ("still assembly (parked)" if st == server.ASM else "")
        lines.append(f"| `{esc(name)}` | `0x{addr:08x}` | {esc(note)} |")
    return lines + [""]


def page(title, summary, units, back):
    lines = [f"# {title}", "", f"[Back to the modules]({back})", ""]
    if summary:
        lines += [summary, ""]
    game = {u: r for u, r in units.items() if not u.startswith("libs/")}
    libs = sorted(u for u in units if u.startswith("libs/"))
    for unit in sorted(game):
        lines += unit_section(unit, game[unit])
    if libs:
        lines += ["## Library files", "", "Nintendo's NitroSDK and NitroSystem and the Metrowerks runtime, rebuilt "
                  "from source; their functions are the libraries' own and are not described here.", ""]
        lines += [f"- `{u}` ({len(units[u])} functions)" for u in libs] + [""]
    return "\n".join(lines)


def main():
    mods_kb = json.loads((KB / "modules.json").read_text(encoding="utf-8"))
    t = server.tree(ROOT)
    index = [INTRO, "## Modules", "", "| Module | What it does | Functions | Described |", "|---|---|---|---|"]
    for m in t.modules:
        if not m["funcs"]:
            continue
        name = m["name"]
        info = mods_kb.get(name, {})
        fpath = KB / "functions" / f"{name}.json"
        funcs_kb = json.loads(fpath.read_text(encoding="utf-8")) if fpath.exists() else {}
        units = rows_by_unit(m, funcs_kb)
        game_funcs = sum(len(r) for u, r in units.items() if not u.startswith("libs/"))
        described = sum(1 for r in m["funcs"] if funcs_kb.get("0x%08x" % r[0]))
        title = f"{name}: {info.get('title', '')}".rstrip(": ")
        if len(m["funcs"]) > SPLIT:
            # a page per source folder (src/main/battle, ...), and an index page
            folders = {}
            for unit, rows in units.items():
                key = ("libs" if unit.startswith("libs/") else "not-decompiled" if unit.startswith("(")
                       else "/".join(unit.split("/")[:-1][:3]))
                folders.setdefault(key, {})[unit] = rows
            sub = KB / name
            sub.mkdir(exist_ok=True)
            lines = [f"# {title}", "", "[Back to the modules](README.md)", "", info.get("summary", ""), "",
                     "| Folder | Files | Functions |", "|---|---|---|"]
            for key in sorted(folders):
                fname = key.replace("/", "_") + ".md"
                n = sum(len(r) for r in folders[key].values())
                lines.append(f"| [{key}]({name}/{fname}) | {len(folders[key])} | {n} |")
                (sub / fname).write_text(page(f"{title}: {key}", "", folders[key], "../README.md"),
                                         encoding="utf-8", newline="\n")
            (KB / f"{name}.md").write_text("\n".join(lines) + "\n", encoding="utf-8", newline="\n")
        else:
            (KB / f"{name}.md").write_text(page(title, info.get("summary", ""), units, "README.md"),
                                           encoding="utf-8", newline="\n")
        index.append(f"| [{name}]({name}.md) | **{esc(info.get('title', ''))}**: {esc(info.get('summary', ''))} "
                     f"| {game_funcs} | {described} |")
    (KB / "README.md").write_text("\n".join(index) + "\n", encoding="utf-8", newline="\n")
    print("docs/kb written")


if __name__ == "__main__":
    main()
