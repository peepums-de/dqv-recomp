"""Decomp progress dashboard: a local web page of how much of DQV is
decompiled, per module, file and function, and what each session's branch
(a git worktree of this repo) has added on top of master. Live: the page asks
again every few seconds.

    python tools/dashboard/server.py [--port 8765] [--host 0.0.0.0]

then open http://127.0.0.1:8765 (or tools/dashboard/start.cmd). With --host
0.0.0.0 other devices on the network can open it at this PC's address. Counts as tools/progress.py does: the code
(.text and .init) of the src/ files in the delinks against all code; libs/
files are the libraries built from source, shown apart.
"""
import argparse
import bisect
import json
import os
import re
import subprocess
import threading
import time
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer
from pathlib import Path
from urllib.parse import parse_qs, urlparse

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]  # the main checkout (whichever branch it has out: the totals are its)
CFG = Path("config/eur/arm9")

# A session's lane: the modules its branch works on (by branch name), and a
# label; a branch named like an overlay works on that overlay
LANES = {
    # "branch": ("what the session does", ["ov000", ...] or None for all modules),
}

# Function status codes (the page's colours)
TODO, DONE, NEW, ASM, LIB, OUT = 0, 1, 2, 3, 4, 5

# Code left out of the count: Nintendo's, never game source, not to be decompiled
# (the README says why). Per module: (start, end, what)
EXCLUDED = {
    "main": [
        (0x02000000, 0x02000800, "the secure area: filler bytes that Nintendo's mastering encrypts"),
        (0x02007e74, 0x0200861c, "DS Protect: Nintendo's anti-piracy code, stored encrypted in the ROM"),
    ],
}


def overlap(ranges, ex):
    return sum(max(0, min(b, e) - max(a, s)) for a, b in ranges for s, e, _ in ex)


# ------------------------------------------------------------------ parsing
def modules_of(root):
    """(name, delinks, symbols) for main, itcm and every overlay"""
    c = root / CFG
    out = [("main", c / "delinks.txt", c / "symbols.txt"), ("itcm", c / "itcm" / "delinks.txt", c / "itcm" / "symbols.txt")]
    for d in sorted((c / "overlays").glob("ov*")):
        out.append((d.name, d / "delinks.txt", d / "symbols.txt"))
    return [m for m in out if m[1].exists()]


RANGE = re.compile(r"\s+\.(text|init)\s+start:0x([0-9a-f]+) end:0x([0-9a-f]+)")
FUNC = re.compile(r"^(\S+) kind:function\((arm|thumb)[^)]*size=0x([0-9a-f]+)\) addr:0x([0-9a-f]+)")
ASM_DEF = re.compile(r"^\s*(?:extern\s+\"C\"\s+)?(?:static\s+)?(?:THUMB\s+|ARM\s+)?asm\s+[^;{(]*?([A-Za-z_][\w:~]*)\s*\(", re.M)


def parse_delinks(path):
    """The module's code size and its units: path, complete, code ranges"""
    total, units, cur = 0, [], None
    for line in path.read_text(encoding="utf-8", errors="replace").splitlines():
        if line and not line[0].isspace():
            cur = {"path": line.rstrip(":"), "complete": False, "ranges": []}
            units.append(cur)
            continue
        if cur is not None and line.strip() == "complete":
            cur["complete"] = True
            continue
        m = RANGE.match(line)
        if not m:
            continue
        a, b = int(m.group(2), 16), int(m.group(3), 16)
        if cur is None:
            total += b - a
        else:
            cur["ranges"].append((a, b))
    return total, [u for u in units if u["ranges"]]


def parse_symbols(path):
    funcs = []
    if not path.exists():
        return funcs
    for line in path.read_text(encoding="utf-8", errors="replace").splitlines():
        m = FUNC.match(line)
        if m:
            funcs.append((int(m.group(4), 16), int(m.group(3), 16), m.group(1), m.group(2)))
    funcs.sort()
    return funcs


def asm_parts(root, unit_path):
    """The functions a source file still defines as asm: each as its name parts"""
    f = root / unit_path
    if not f.exists() or not unit_path.startswith("src/"):
        return []
    text = f.read_text(encoding="utf-8", errors="replace")
    # (the asm bodies under #ifndef NONMATCHING / #else are the built ones)
    return [[p for p in m.group(1).split("::") if p] for m in ASM_DEF.finditer(text)]


def mangled_has(name, parts):
    return all(f"{len(p)}{p}" in name or name == p for p in parts)


def demangle(name):
    """Enough of the Itanium scheme for names: A::B::c, ctors, dtors"""
    if not name.startswith("_Z"):
        return name
    s, i = name, 2
    if s.startswith("_ZL", 0):
        i = 3
    nested = i < len(s) and s[i] == "N"
    if nested:
        i += 1
        while i < len(s) and s[i] in "KVr":
            i += 1
    parts = []
    while i < len(s):
        if s[i].isdigit():
            j = i
            while j < len(s) and s[j].isdigit():
                j += 1
            n = int(s[i:j])
            parts.append(s[j:j + n])
            i = j + n
            if not nested:
                break
        elif nested and s[i] in "CD" and i + 1 < len(s) and s[i + 1].isdigit():
            cls = parts[-1] if parts else "?"
            parts.append(cls if s[i] == "C" else "~" + cls)
            i += 2
        else:
            break
    return "::".join(parts) if parts else name


class Tree:
    """One worktree's modules, units and functions"""

    def __init__(self, root):
        self.root = root
        self.modules = []
        for name, dl, sy in modules_of(root):
            total, units = parse_delinks(dl)
            funcs = parse_symbols(sy)
            starts, ends, owner = [], [], []
            for ui, u in enumerate(units):
                for a, b in u["ranges"]:
                    starts.append(a)
                    ends.append(b)
                    owner.append(ui)
            order = sorted(range(len(starts)), key=lambda k: starts[k])
            starts = [starts[k] for k in order]
            ends = [ends[k] for k in order]
            owner = [owner[k] for k in order]
            asm = {ui: asm_parts(root, u["path"]) for ui, u in enumerate(units) if u["path"].startswith("src/")}
            ex = EXCLUDED.get(name, [])
            rows = []
            for addr, size, fname, mode in funcs:
                k = bisect.bisect_right(starts, addr) - 1
                ui = owner[k] if k >= 0 and addr < ends[k] else -1
                st = TODO
                if ui >= 0:
                    p = units[ui]["path"]
                    if p.startswith("libs/"):
                        st = LIB
                    elif p.startswith("src/"):
                        st = ASM if any(mangled_has(fname, parts) for parts in asm.get(ui, [])) else DONE
                if any(s <= addr < e for s, e, _ in ex):
                    st = OUT
                rows.append([addr, size, fname, mode, ui, st])
            src_r = [r for u in units if u["path"].startswith("src/") for r in u["ranges"]]
            lib_r = [r for u in units if u["path"].startswith("libs/") for r in u["ranges"]]
            done = sum(b - a for a, b in src_r) - overlap(src_r, ex)
            libs = sum(b - a for a, b in lib_r) - overlap(lib_r, ex)
            out = sum(e - s for s, e, _ in ex)
            total -= out  # the left-out code counts nowhere
            asm_bytes = sum(r[1] for r in rows if r[5] == ASM)  # parked: counted in done, shown apart
            self.modules.append({"name": name, "total": total, "done": done, "libs": libs, "asm": asm_bytes, "out": out,
                                 "units": units, "funcs": rows})
        self.total = sum(m["total"] for m in self.modules)
        self.done = sum(m["done"] for m in self.modules)
        self.libs = sum(m["libs"] for m in self.modules)
        self.asm = sum(m["asm"] for m in self.modules)
        self.out = sum(m["out"] for m in self.modules)

    def module(self, name):
        for m in self.modules:
            if m["name"] == name:
                return m
        return None


_cache = {}
_cache_lock = threading.Lock()


def src_stamp(path):
    """The newest change under src/ and the file count: unparking a function
    edits only its source file (the asm block becomes C)"""
    newest, count, stack = 0, 0, [path]
    while stack:
        try:
            entries = list(os.scandir(stack.pop()))
        except OSError:
            continue
        for e in entries:
            if e.is_dir(follow_symlinks=False):
                stack.append(e.path)
            else:
                count += 1
                newest = max(newest, e.stat(follow_symlinks=False).st_mtime_ns)
    return newest, count


def stamp(root):
    t = []
    for _, dl, sy in modules_of(root):
        for f in (dl, sy):
            try:
                t.append(f.stat().st_mtime_ns)
            except OSError:
                t.append(0)
    t.append(src_stamp(Path(root) / "src"))
    return tuple(t)


def tree(root):
    root = Path(root)
    st = stamp(root)
    with _cache_lock:
        c = _cache.get(str(root))
        if c and c[0] == st:
            return c[1]
    t = Tree(root)
    with _cache_lock:
        _cache[str(root)] = (st, t)
    return t


# ---------------------------------------------------------------------- git
def git(*args, cwd=ROOT):
    try:
        r = subprocess.run(["git", *args], cwd=cwd, capture_output=True, text=True, encoding="utf-8",
                           errors="replace", timeout=20)
        return r.stdout.strip()
    except (OSError, subprocess.SubprocessError):
        return ""


def worktrees():
    out, cur = [], {}
    for line in git("worktree", "list", "--porcelain").splitlines() + [""]:
        if not line:
            if cur:
                out.append(cur)
            cur = {}
        elif line.startswith("worktree "):
            cur["path"] = line[9:]
        elif line.startswith("branch "):
            cur["branch"] = line[7:].replace("refs/heads/", "")
    return out


_git_cache = {}


def git_info(path, branch):
    now = time.time()
    c = _git_cache.get(path)
    if c and now - c[0] < 8:
        return c[1]
    merged = subprocess.run(["git", "merge-base", "--is-ancestor", branch, "master"], cwd=ROOT,
                            capture_output=True).returncode == 0
    ahead = git("rev-list", "--count", f"master..{branch}")
    # the session's own recent commits, from its worktree's reflog (the commits made
    # there): the lanes merge master often, so the branch's log mixes in the other
    # lanes' and master's commits, and master..branch is mostly empty
    log = git("reflog", "show", "-200", "--date=unix", "--format=%h%x09%gd%x09%gs", "HEAD", cwd=path)
    # any move of the worktree's HEAD (a commit, a merge, a fast-forward to start
    # a new stretch) counts as activity
    m0 = re.search(r"\{(\d+)\}", log.split("\n", 1)[0])
    moved = int(m0.group(1)) if m0 else 0
    commits = []
    for line in log.splitlines():
        h, d, s = (line.split("\t", 2) + ["", ""])[:3]
        m = re.search(r"\{(\d+)\}", d)
        if not m or not s.startswith("commit") or s.startswith("commit (merge)"):
            continue
        t = int(m.group(1))
        if time.time() - t > 12 * 3600:
            break
        commits.append({"hash": h, "time": t, "msg": s.split(": ", 1)[-1]})
        if len(commits) == 6:
            break
    status = [l for l in git("status", "--porcelain", "--untracked-files=all", "--", "src", "include", "scratch",
                             "docs", "tools", "config", cwd=path).splitlines() if l.strip()]
    dirty = sum(1 for l in status if not l.startswith("??"))
    # the files touched last (edited or new, untracked included): what the session
    # is doing now, whatever tools it uses
    touched = []
    for l in status:
        f = l[3:].strip().strip('"').split(" -> ")[-1]
        if "__pycache__" in f or f.endswith((".pyc", ".tmp")):
            continue
        try:
            touched.append((Path(path, f).stat().st_mtime, f))
        except OSError:
            pass
    touched.sort(reverse=True)
    last = max([t for t, _ in touched[:1]] + [c["time"] for c in commits[:1]] + [moved])
    info = {"merged": merged, "ahead": int(ahead or 0), "commits": commits, "dirty": dirty,
            "touched": [{"file": f, "time": int(t)} for t, f in touched[:3]], "last": int(last)}
    _git_cache[path] = (now, info)
    return info


def wip_info(path):
    """The session's work in hand: the last fpair.py/bdiff.py result in its
    build/ (tools/wip.py), if recent"""
    f = Path(path) / "build" / "wip.json"
    try:
        w = json.loads(f.read_text(encoding="utf-8"))
    except Exception:
        return None
    age = time.time() - w.get("time", 0)
    if age > 45 * 60:
        return None
    obj = w.get("obj", "").replace("\\", "/")
    m = re.search(r"build/[^/]+/(src/.*)\.o$", obj)
    out = {"kind": w.get("kind"), "age": int(age), "module": w.get("module"),
           "file": m.group(1) if m else obj}
    if w.get("kind") == "fpair":
        funcs = w.get("funcs", [])
        out.update(funcs=w.get("dqv_funcs", len(funcs)), bytes=w.get("dqv_bytes", 0),
                   same=sum(1 for r in funcs if r[2]), same_bytes=sum(r[1] for r in funcs if r[2]),
                   cells="".join("1" if r[2] else "0" for r in funcs), start=w.get("start"), end=w.get("end"))
    else:
        out.update(name=w.get("name"), addr=w.get("addr"), size=w.get("size"), differ=w.get("differ"))
    return out


# ---------------------------------------------------------------- the views
def module_summary(m):
    f = m["funcs"]
    return {"name": m["name"], "total": m["total"], "done": m["done"], "libs": m["libs"], "asm": m["asm"],
            "funcs": len(f), "funcs_done": sum(1 for r in f if r[5] == DONE),
            "funcs_asm": sum(1 for r in f if r[5] == ASM), "funcs_lib": sum(1 for r in f if r[5] == LIB),
            "funcs_out": sum(1 for r in f if r[5] == OUT), "out": m["out"],
            "units": len(m["units"]), "units_src": sum(1 for u in m["units"] if u["path"].startswith("src/"))}


def overview():
    master = tree(ROOT)
    sessions = []
    for w in worktrees():
        branch = w.get("branch")
        if not branch or branch == "master" or Path(w["path"]).resolve() == ROOT.resolve():
            continue  # (the main checkout itself: the totals)
        info = git_info(w["path"], branch)
        label, lane = LANES.get(branch, (branch, [branch] if re.fullmatch(r"ov\d{3}", branch) else None))
        # only the lanes in LANES are running sessions; every other worktree is
        # an archive (finished, or old work kept as it was)
        if branch not in LANES:
            sessions.append({"path": w["path"], "branch": branch, "label": label, "archived": True, **info})
            continue
        t = tree(w["path"])
        names = lane or [m["name"] for m in t.modules]
        lane_total = lane_master = lane_new = lane_asm = 0
        cells = []  # one status digit a function, in address order (lane modules in turn)
        for name in names:
            mm, mt = master.module(name), t.module(name)
            if not mm or not mt:
                continue
            lane_total += mt["total"]
            lane_master += mm["done"]
            lane_asm += mt["asm"]
            was = {r[0]: r[5] for r in mm["funcs"]}
            for r in mt["funcs"]:
                st = r[5]
                if st in (DONE, ASM) and was.get(r[0]) not in (DONE, ASM, LIB):
                    lane_new += r[1]  # the branch's own work, whatever master has gained since
                    if st == DONE:
                        st = NEW
                elif st == DONE and was.get(r[0]) == ASM:
                    st = NEW  # a park closed (its bytes counted already, as parked asm)
                cells.append(str(st))
        # the lane as it will be once merged: master's work plus the branch's new
        # functions (a branch cut from an older master still shows master's gains)
        lane_done = lane_master + lane_new
        left = {"asm": 0, "asm_bytes": 0, "todo": 0, "todo_bytes": 0}
        for name in names:
            mt = t.module(name)
            for r in (mt["funcs"] if mt else []):
                if r[5] == ASM:
                    left["asm"] += 1
                    left["asm_bytes"] += r[1]
                elif r[5] == TODO:
                    left["todo"] += 1
                    left["todo_bytes"] += r[1]
        sessions.append({
            "path": w["path"], "branch": branch, "label": label, "lane": names if lane else ["all"],
            "lane_total": lane_total, "lane_master": lane_master, "lane_done": lane_done, "lane_asm": lane_asm,
            "total": t.total, "done": t.done, "delta": lane_new,
            "new_funcs": cells.count(str(NEW)), "cells": "".join(cells), "archived": False,
            "left": left, "wip": wip_info(w["path"]), **info})
        w_ = sessions[-1]["wip"]
        if w_:
            sessions[-1]["last"] = max(sessions[-1]["last"], int(time.time()) - w_["age"])
    sessions.sort(key=lambda s: (s["archived"], s["branch"]))
    return {"time": time.time(), "total": master.total, "done": master.done, "libs": master.libs, "asm": master.asm,
            "out": master.out,
            "modules": [module_summary(m) for m in master.modules], "sessions": sessions}


# Building the trees takes seconds (longer while the matchers load the CPU), so a
# worker thread keeps the overview fresh and requests read its last copy.
_snapshot = {"json": None}


def refresher():
    while True:
        try:
            _snapshot["json"] = json.dumps(overview())
        except Exception as e:  # keep the last good copy; the page shows the error
            if _snapshot["json"] is None:
                _snapshot["json"] = json.dumps({"error": repr(e)})
        time.sleep(3)


# The knowledge base (docs/kb, README there): what each module does and, per
# function address, what the function does. Read again when its files change.
_kb_cache = {}


def kb_load(name):
    out = {}
    for key, f in (("modules", ROOT / "docs" / "kb" / "modules.json"),
                   ("funcs", ROOT / "docs" / "kb" / "functions" / f"{name}.json")):
        try:
            st = f.stat().st_mtime_ns
        except OSError:
            out[key] = {}
            continue
        c = _kb_cache.get(f)
        if not c or c[0] != st:
            try:
                c = (st, json.loads(f.read_text(encoding="utf-8")))
            except ValueError:
                c = (st, {})
            _kb_cache[f] = c
        out[key] = c[1]
    return out["modules"].get(name, {}), out["funcs"]


def lib_desc(unit):
    """A library function's description from its source path (no KB entry needed)"""
    if unit.startswith("libs/NitroSDK/"):
        return "Part of Nintendo's NitroSDK (the DS system library), rebuilt from source: " + unit[len("libs/NitroSDK/"):]
    if unit.startswith("libs/NitroSystem/"):
        return "Part of Nintendo's NitroSystem (the DS graphics and sound middleware), rebuilt from source: " + unit[len("libs/NitroSystem/"):]
    return "Part of the Metrowerks C/C++ runtime library (the compiler's own support code), rebuilt from source: " + unit[len("libs/"):]


def module_detail(root, name):
    t = tree(root)
    m = t.module(name)
    if not m:
        return {"error": "no module " + name}
    mod_kb, func_kb = kb_load(name)
    units = []
    for ui, u in enumerate(m["units"]):
        fs = [r for r in m["funcs"] if r[4] == ui]
        size = sum(b - a for a, b in u["ranges"])
        units.append({"path": u["path"], "complete": u["complete"], "size": size, "funcs": len(fs),
                      "asm": sum(1 for r in fs if r[5] == ASM), "start": min(a for a, _ in u["ranges"])})
    units.sort(key=lambda u: u["start"])
    funcs = []
    for r in m["funcs"]:
        unit = m["units"][r[4]]["path"] if r[4] >= 0 else None
        desc = func_kb.get("0x%08x" % r[0]) or (lib_desc(unit) if unit and unit.startswith("libs/") else "")
        funcs.append({"addr": r[0], "size": r[1], "name": demangle(r[2]), "raw": r[2], "mode": r[3],
                      "unit": unit, "status": r[5], "desc": desc})
    return {"module": module_summary(m), "kb": mod_kb, "units": units, "funcs": funcs,
            "described": sum(1 for f in funcs if f["desc"])}


# ------------------------------------------------------------------- server
class Handler(BaseHTTPRequestHandler):
    def log_message(self, *a):
        pass

    def send(self, code, body, ctype):
        data = body if isinstance(body, bytes) else body.encode("utf-8")
        self.send_response(code)
        self.send_header("Content-Type", ctype)
        self.send_header("Cache-Control", "no-store")
        self.send_header("Content-Length", str(len(data)))
        self.end_headers()
        self.wfile.write(data)

    def do_GET(self):
        u = urlparse(self.path)
        q = parse_qs(u.query)
        try:
            if u.path in ("/", "/index.html"):
                self.send(200, (HERE / "index.html").read_bytes(), "text/html; charset=utf-8")
            elif u.path == "/api/overview":
                snap = _snapshot["json"]
                if snap is None:
                    self.send(503, json.dumps({"error": "starting: reading the repository"}), "application/json")
                else:
                    self.send(200, snap, "application/json")
            elif u.path == "/api/module":
                wt = q.get("wt", [str(ROOT)])[0]
                allowed = {str(ROOT)} | {w["path"] for w in worktrees()}
                if wt not in allowed:
                    wt = str(ROOT)
                self.send(200, json.dumps(module_detail(wt, q.get("m", ["main"])[0])), "application/json")
            else:
                self.send(404, "not found", "text/plain")
        except ConnectionError:  # the page went away mid-answer
            pass
        except Exception as e:  # keep serving; the page shows the error
            self.send(500, json.dumps({"error": repr(e)}), "application/json")


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--port", type=int, default=8765)
    ap.add_argument("--host", default="127.0.0.1", help="0.0.0.0: open to the local network")
    a = ap.parse_args()
    print(f"DQV decomp dashboard: http://127.0.0.1:{a.port}  (repo {ROOT})", flush=True)
    threading.Thread(target=refresher, daemon=True).start()
    ThreadingHTTPServer((a.host, a.port), Handler).serve_forever()


if __name__ == "__main__":
    main()
