#!/usr/bin/env python3
"""Remove PT_GNU_RELRO from ELF32 libraries for QNX.

QNX's loader logs "relro segment is now lazy mapping" for the A11 libraries and
then calls .init_array entries without applying R_ARM_RELATIVE: the raw
function offset (0x48515 in libc++.so) is called instead of base+offset.
Removing the RELRO program header makes the loader treat the RW segment as an
ordinary writable segment, so relocations are applied.

Usage: strip_relro.py <in.so> <out.so> [more in/out pairs...]
"""
import struct
import sys

PT_GNU_RELRO = 0x6474E552


def patch(src, dst):
    data = bytearray(open(src, "rb").read())
    if data[:4] != b"\x7fELF" or data[4] != 1:
        raise SystemExit("%s: not ELF32" % src)
    e_phoff = struct.unpack_from("<I", data, 0x1C)[0]
    e_phentsize = struct.unpack_from("<H", data, 0x2A)[0]
    e_phnum = struct.unpack_from("<H", data, 0x2C)[0]
    n = 0
    for i in range(e_phnum):
        off = e_phoff + i * e_phentsize
        p_type = struct.unpack_from("<I", data, off)[0]
        if p_type == PT_GNU_RELRO:
            struct.pack_into("<I", data, off, 0)  # PT_NULL
            n += 1
    with open(dst, "wb") as f:
        f.write(data)
    print("%s -> %s (%d RELRO header(s) removed)" % (src, dst, n))
    return n


def main():
    args = sys.argv[1:]
    if len(args) < 2 or len(args) % 2:
        raise SystemExit(__doc__)
    total = 0
    for i in range(0, len(args), 2):
        total += patch(args[i], args[i + 1])
    return 0 if total else 1


if __name__ == "__main__":
    sys.exit(main())
