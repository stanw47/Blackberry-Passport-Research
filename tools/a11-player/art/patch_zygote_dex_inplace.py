#!/usr/bin/env python3
"""Patch ZygoteInit.gcAndFinalize inside framework.jar in place.

Unlike a full repack, this preserves every zip entry's compression, order and
offset (Android boot jars store classesN.dex uncompressed and aligned), and
only rewrites the dex bytes plus the local/central CRC fields.
"""
import hashlib
import struct
import sys
import zlib

TARGET_CLASS = b"Lcom/android/internal/os/ZygoteInit;"
TARGET_METHOD = b"gcAndFinalize"


def uleb(d, off):
    r = 0
    s = 0
    while True:
        b = d[off]
        off += 1
        r |= (b & 0x7F) << s
        if not (b & 0x80):
            return r, off
        s += 7


def dex_string(d, string_ids_off, idx):
    off = struct.unpack_from("<I", d, string_ids_off + idx * 4)[0]
    n, o = uleb(d, off)
    return d[o:o + n]


def patch_dex(d):
    """d is a bytearray; returns True if patched (checksum refreshed)."""
    if d[:4] != b"dex\n":
        return False
    string_ids_size, string_ids_off = struct.unpack_from("<II", d, 56)
    type_ids_size, type_ids_off = struct.unpack_from("<II", d, 64)
    method_ids_off = struct.unpack_from("<I", d, 92)[0]
    class_defs_size, class_defs_off = struct.unpack_from("<II", d, 96)

    target_type = None
    for i in range(type_ids_size):
        sidx = struct.unpack_from("<I", d, type_ids_off + i * 4)[0]
        if dex_string(d, string_ids_off, sidx) == TARGET_CLASS:
            target_type = i
            break
    if target_type is None:
        return False

    for i in range(class_defs_size):
        base = class_defs_off + i * 32
        if struct.unpack_from("<I", d, base)[0] != target_type:
            continue
        class_data_off = struct.unpack_from("<I", d, base + 24)[0]
        if not class_data_off:
            return False
        off = class_data_off
        sf, off = uleb(d, off)
        inf, off = uleb(d, off)
        dm, off = uleb(d, off)
        vm, off = uleb(d, off)
        midx = 0
        for _ in range(sf + inf):
            _, off = uleb(d, off)
            _, off = uleb(d, off)
        for _ in range(dm):
            diff, off = uleb(d, off)
            midx += diff
            _, off = uleb(d, off)
            code_off, off = uleb(d, off)
            name_idx = struct.unpack_from("<I", d, method_ids_off + midx * 8 + 4)[0]
            if dex_string(d, string_ids_off, name_idx) != TARGET_METHOD:
                continue
            if not code_off:
                return False
            insns_size = struct.unpack_from("<I", d, code_off + 12)[0]
            struct.pack_into("<H", d, code_off + 16, 0x000E)  # return-void
            for k in range(1, insns_size):
                struct.pack_into("<H", d, code_off + 16 + 2 * k, 0x0000)
            body = bytearray(d)
            body[8:12] = struct.pack("<I", zlib.adler32(bytes(body[12:])) & 0xffffffff)
            d[:] = body
            print("patched gcAndFinalize at code_off=0x%x" % code_off)
            return True
        return False
    return False


def main(path):
    with open(path, "rb") as f:
        jar = bytearray(f.read())
    eocd = jar.rfind(b"PK\x05\x06")
    if eocd < 0:
        print("no EOCD")
        return 1
    nent = struct.unpack_from("<H", jar, eocd + 10)[0]
    cd_off = struct.unpack_from("<I", jar, eocd + 16)[0]
    pos = cd_off
    patched = 0
    for _ in range(nent):
        if jar[pos:pos + 4] != b"PK\x01\x02":
            print("bad central header at 0x%x" % pos)
            return 1
        method = struct.unpack_from("<H", jar, pos + 10)[0]
        crc = struct.unpack_from("<I", jar, pos + 16)[0]
        csize = struct.unpack_from("<I", jar, pos + 20)[0]
        usize = struct.unpack_from("<I", jar, pos + 24)[0]
        nlen = struct.unpack_from("<H", jar, pos + 28)[0]
        elen = struct.unpack_from("<H", jar, pos + 30)[0]
        clen = struct.unpack_from("<H", jar, pos + 32)[0]
        lho = struct.unpack_from("<I", jar, pos + 42)[0]
        name = bytes(jar[pos + 46:pos + 46 + nlen])
        if name.endswith(b".dex") and method == 0:
            lnlen = struct.unpack_from("<H", jar, lho + 26)[0]
            lelen = struct.unpack_from("<H", jar, lho + 28)[0]
            data_off = lho + 30 + lnlen + lelen
            dex = bytearray(jar[data_off:data_off + usize])
            if patch_dex(dex):
                jar[data_off:data_off + usize] = dex
                newcrc = zlib.crc32(bytes(dex)) & 0xffffffff
                struct.pack_into("<I", jar, pos + 16, newcrc)
                struct.pack_into("<I", jar, lho + 14, newcrc)
                patched += 1
        pos += 46 + nlen + elen + clen
    with open(path, "wb") as f:
        f.write(jar)
    print("patched entries:", patched)
    return 0 if patched else 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1]))
