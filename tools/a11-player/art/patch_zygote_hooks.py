#!/usr/bin/env python3
"""Patch com.android.internal.os.ZygoteInit.gcAndFinalize to return-void.

ZygoteInit.gcAndFinalize() calls VMRuntime.runFinalizationSync(), which on
QNX spins in a finalizer.  For ART bring-up the finalization pass is not
needed before serving zygote requests, so the method body is replaced with
`return-void` and the dex header checksum/signature are recomputed.
"""
import hashlib
import io
import os
import struct
import sys
import zipfile
import zlib

TARGET_CLASS = b"Ldalvik/system/ZygoteHooks;"
TARGET_METHOD = b"waitUntilAllThreadsStopped"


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


def find_and_patch(d):
    if d[:4] != b"dex\n":
        return False
    string_ids_size, string_ids_off = struct.unpack_from("<II", d, 56)
    type_ids_size, type_ids_off = struct.unpack_from("<II", d, 64)
    method_ids_size, method_ids_off = struct.unpack_from("<II", d, 88)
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
        class_idx = struct.unpack_from("<I", d, base)[0]
        if class_idx != target_type:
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
        # direct methods
        for _ in range(dm):
            diff, off = uleb(d, off)
            midx += diff
            _, off = uleb(d, off)
            code_off, off = uleb(d, off)
            name_idx = struct.unpack_from("<I", d, method_ids_off + midx * 8 + 4)[0]
            if dex_string(d, string_ids_off, name_idx) != TARGET_METHOD:
                continue
            if not code_off:
                continue
            insns_size = struct.unpack_from("<I", d, code_off + 12)[0]
            if insns_size < 1:
                return False
            old = struct.unpack_from("<H", d, code_off + 16)[0]
            struct.pack_into("<H", d, code_off + 6, 0)   # tries_size = 0
            struct.pack_into("<I", d, code_off + 12, 1)  # insns_size = 1
            struct.pack_into("<H", d, code_off + 16, 0x000E)  # return-void
            print("patched %s.%s dex_off=0x%x old_op=0x%04x" %
                  (TARGET_CLASS.decode(), TARGET_METHOD.decode(),
                   code_off + 16, old))
            # recompute dex checksum + signature
            body = bytearray(d)
            body[12:32] = hashlib.sha1(body[32:]).digest()
            body[8:12] = struct.pack("<I", zlib.adler32(bytes(body[12:])) & 0xffffffff)
            d[:] = body
            return True
        return False
    return False


def main(src, dst):
    with zipfile.ZipFile(src, "r") as zin:
        names = zin.namelist()
        data = {n: zin.read(n) for n in names}
    patched = 0
    for n in names:
        if n.endswith(".dex"):
            b = bytearray(data[n])
            if find_and_patch(b):
                data[n] = bytes(b)
                patched += 1
    with zipfile.ZipFile(dst, "w", zipfile.ZIP_DEFLATED) as zout:
        for n in names:
            zout.writestr(n, data[n])
    print("patched %d dex file(s) -> %s" % (patched, dst))
    return 0 if patched else 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1], sys.argv[2]))
