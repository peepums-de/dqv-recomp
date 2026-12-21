"""Compiles one source with the given command, then renames some of the
object's symbols (appends "$<suffix>") so that the link keeps this object's
copies of them.

    python tools/cc_localize.py OBJ SUFFIX SYM [SYM ...] -- CC ARGS...

Why: mwcc emits a header's inline functions in every file that needs them
(binding 13, "multiple definitions allowed") and mwldarm keeps the first copy
in the whole link. DQV's own link kept one copy per overlay: ov005's
FieldParty.cpp has its own cmn::DqvPartyActionBase getters (its base vtable
points at them) while ov001's TownPlayerManager.cpp has another pair. With one
link for every module our ov005 vtable would point into ov001. Renaming the
symbols in the later object keeps its copies where DQV has them; nothing
outside the object refers to them by name. The list of objects and symbols is
config/eur/localize.txt (tools/configure.py reads it).
"""
import struct
import subprocess
import sys
from pathlib import Path


def rename_symbols(path: Path, wanted, suffix):
    data = bytearray(path.read_bytes())
    table = struct.unpack_from("<I", data, 32)[0]
    esize, count = struct.unpack_from("<HH", data, 46)
    done = set()
    for i in range(count):
        hdr = table + esize * i
        if struct.unpack_from("<I", data, hdr + 4)[0] != 2:  # SHT_SYMTAB
            continue
        off, size = struct.unpack_from("<II", data, hdr + 16)
        link = struct.unpack_from("<I", data, hdr + 24)[0]
        entsize = struct.unpack_from("<I", data, hdr + 36)[0]
        strhdr = table + esize * link
        str_off, str_size = struct.unpack_from("<II", data, strhdr + 16)
        strings = bytearray(data[str_off:str_off + str_size])
        for s in range(off, off + size, entsize):
            name_off = struct.unpack_from("<I", data, s)[0]
            name = strings[name_off:strings.index(0, name_off)].decode("ascii", "replace")
            if name in wanted:
                struct.pack_into("<I", data, s, len(strings))
                strings.extend((name + "$" + suffix).encode("ascii") + b"\0")
                done.add(name)
        if done:
            struct.pack_into("<II", data, strhdr + 16, len(data), len(strings))
            data.extend(strings)
    if done:
        path.write_bytes(data)
    return done


def main():
    sep = sys.argv.index("--")
    obj, suffix, wanted = Path(sys.argv[1]), sys.argv[2], set(sys.argv[3:sep])
    r = subprocess.run(sys.argv[sep + 1:])
    if r.returncode:
        sys.exit(r.returncode)
    missing = wanted - rename_symbols(obj, wanted, suffix)
    if missing:
        print("cc_localize: not in %s: %s" % (obj, " ".join(sorted(missing))))
        sys.exit(1)


if __name__ == "__main__":
    main()
