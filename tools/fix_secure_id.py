#!/usr/bin/env python3
"""Restore the dump's secure area ID after `dsd rom build`.

The first 8 bytes of this ROM's secure area do not decrypt to the usual
"encryObj", so dsd warns on extract and writes the standard encrypted ID on
build. Put the original 8 bytes back, and the header's secure area CRC
(0x6C): the dump's value is not the CRC of its own secure area (the ID was
changed after mastering), so it is kept as found. Then recompute the header
CRC (0x15E).
"""
import subprocess
import sys

# game code: (secure area ID, secure area CRC from the header)
SECURE_AREA = {
    "YV5P": (bytes.fromhex("678bd4d0232f3939"), 0x80CD),
}


def crc16(data: bytes) -> int:
    crc = 0xFFFF
    for b in data:
        crc ^= b
        for _ in range(8):
            crc = (crc >> 1) ^ 0xA001 if crc & 1 else crc >> 1
    return crc


def main(path: str):
    with open(path, "r+b") as f:
        rom = bytearray(f.read(0x8000))
        code = rom[0x0C:0x10].decode("ascii")
        ident, crc = SECURE_AREA[code]
        rom[0x4000:0x4008] = ident
        rom[0x6C:0x6E] = crc.to_bytes(2, "little")
        rom[0x15E:0x160] = crc16(rom[0:0x15E]).to_bytes(2, "little")
        f.seek(0)
        f.write(rom)


if __name__ == "__main__":
    # fix_secure_id.py ROM [-- command that builds ROM]
    if "--" in sys.argv:
        subprocess.run(sys.argv[sys.argv.index("--") + 1:], check=True)
    main(sys.argv[1])
