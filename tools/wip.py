"""The work in hand, for the dashboard: fpair.py and bdiff.py save their
latest result to build/wip.json in the worktree they run in, and the
dashboard shows it on that session's card while the file is not done yet.
"""
import json
import time
from pathlib import Path

import module


def record(kind, **data):
    """Saves one compare result; never fails the tool that calls it"""
    try:
        data.update(kind=kind, time=int(time.time()),
                    module="main" if module.OVERLAY is None else "ov%03d" % module.OVERLAY)
        path = Path("build") / "wip.json"
        path.parent.mkdir(exist_ok=True)
        tmp = path.with_suffix(".tmp")
        tmp.write_text(json.dumps(data), encoding="utf-8")
        tmp.replace(path)
    except Exception:
        pass
