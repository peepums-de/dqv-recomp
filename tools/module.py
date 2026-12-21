"""The module the decomp tools work on: the main ARM9 (default) or an overlay.

    DQ_MODULE=ov001 python tools/fpair.py ...

ROM: the module's code and data as loaded (extract/eur), BASE its address;
SYMBOLS, DELINKS, RELOCS its config files. MAIN_SYMBOLS is always the main
ARM9's (overlay code calls into it).
"""
import os
import re
from pathlib import Path

NAME = os.environ.get("DQ_MODULE", "main")
MAIN_CFG = Path("config/eur/arm9")
MAIN_SYMBOLS = MAIN_CFG / "symbols.txt"

if NAME == "main":
    ROM = Path("extract/eur/arm9/arm9.bin")
    BASE = 0x02000000
    CFG = MAIN_CFG
    OVERLAY = None
elif NAME == "itcm":
    ROM = Path("extract/eur/arm9/itcm.bin")
    BASE = 0x01FF8000
    CFG = MAIN_CFG / "itcm"
    OVERLAY = None
else:
    OVERLAY = int(re.match(r"ov(\d+)$", NAME).group(1))
    ROM = Path("extract/eur/arm9_overlays/ov%03d.bin" % OVERLAY)
    text = Path("extract/eur/arm9_overlays/overlays.yaml").read_text()
    m = re.search(r"- id: %d\n\s+base_address: (\d+)" % OVERLAY, text)
    BASE = int(m.group(1))
    CFG = MAIN_CFG / "overlays" / ("ov%03d" % OVERLAY)

SYMBOLS = CFG / "symbols.txt"
DELINKS = CFG / "delinks.txt"
RELOCS = CFG / "relocs.txt"
# how relocs.txt names this module as a target
RELOC_MODULE = "itcm" if NAME == "itcm" else "main" if OVERLAY is None else "overlay(%d)" % OVERLAY


def symbol_files():
    """The symbol files a reference from this module may land in: its own first."""
    return [SYMBOLS] if NAME == "main" else [SYMBOLS, MAIN_SYMBOLS]
