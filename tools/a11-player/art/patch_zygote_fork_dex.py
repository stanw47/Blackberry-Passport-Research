#!/usr/bin/env python3
"""Nop ZygoteHooks.preFork()/postForkCommon() inside Zygote.forkSystemServer.

The calls stop/restart daemon threads and read /proc/self/task; on QNX that
path throws and its unwinder spins.  For bring-up we fork directly and skip
the thread bookkeeping, keeping the dex valid (nop padding, checksum + CRCs
refreshed, zip layout untouched).

Apply to the already-patched framework jar (gcAndFinalize patch included).
"""
import struct
import sys
import zlib

TARGET_CLASS = b"Lcom/android/internal/os/Zygote;"
TARGET_METHOD = b"forkSystemServer"
HOOKS_CLASS = b"Ldalvik/system/ZygoteHooks;"
HOOK_METHODS = (b"preFork", b"postForkCommon")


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


def parse_methods(d):
    string_ids_off = struct.unpack_from("<I", d, 60)[0]
    type_ids_off = struct.unpack_from("<I", d, 68)[0]
    proto_ids_off = struct.unpack_from("<I", d, 76)[0]
    method_ids_size, method_ids_off = struct.unpack_from("<II", d, 88)

    def type_desc(tidx):
        sidx = struct.unpack_from("<I", d, type_ids_off + tidx * 4)[0]
        return dex_string(d, string_ids_off, sidx)

    def method_info(midx):
        cls, proto, name = struct.unpack_from("<HHI", d, method_ids_off + midx * 8)
        return type_desc(cls), dex_string(d, string_ids_off, name), proto

    return string_ids_off, type_ids_off, proto_ids_off, method_ids_size, method_info


def patch_dex(d):
    if d[:4] != b"dex\n":
        return False
    string_ids_off, type_ids_off, proto_ids_off, midx_size, method_info = parse_methods(d)
    class_defs_size, class_defs_off = struct.unpack_from("<II", d, 96)

    # find target class
    target_type = None
    for i in range(struct.unpack_from("<I", d, 64)[0]):
        sidx = struct.unpack_from("<I", d, type_ids_off + i * 4)[0]
        if dex_string(d, string_ids_off, sidx) == TARGET_CLASS:
            target_type = i
            break
    if target_type is None:
        return False

    hook_mids = {}
    for midx in range(midx_size):
        cls, name, proto = method_info(midx)
        if cls == HOOKS_CLASS and name in HOOK_METHODS:
            hook_mids[midx] = name
    if not hook_mids:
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
        hits = 0
        # direct + virtual methods (forkSystemServer is static/direct)
        for count in (dm, vm):
            midx = 0
            for _ in range(count):
                diff, off = uleb(d, off)
                midx += diff
                _, off = uleb(d, off)
                code_off, off = uleb(d, off)
                if not code_off:
                    continue
                _, name, _ = method_info(midx)
                if name != TARGET_METHOD:
                    continue
                insns_size = struct.unpack_from("<I", d, code_off + 12)[0]
                insns_off = code_off + 16
                for k in range(insns_size - 2):
                    unit = struct.unpack_from("<H", d, insns_off + 2 * k)[0]
                    if unit != 0x0071:  # invoke-static (35c)
                        continue
                    m = struct.unpack_from("<H", d, insns_off + 2 * (k + 1))[0]
                    if m in hook_mids:
                        for j in range(3):
                            struct.pack_into("<H", d, insns_off + 2 * (k + j), 0x0000)
                        print("nop %s.%s -> %s at code_off=0x%x" %
                              (TARGET_CLASS.decode(), TARGET_METHOD.decode(),
                               hook_mids[m].decode(), code_off))
                        hits += 1
        if hits:
            body = bytearray(d)
            body[8:12] = struct.pack("<I", zlib.adler32(bytes(body[12:])) & 0xffffffff)
            d[:] = body
            return True
        return False
    return False


def main(path):
    with open(path, "rb") as f:
        jar = bytearray(f.read())
    eocd = jar.rfind(b"PK\x05\x06")
    if eocd < 0:
        return 1
    nent = struct.unpack_from("<H", jar, eocd + 10)[0]
    cd_off = struct.unpack_from("<I", jar, eocd + 16)[0]
    pos = cd_off
    patched = 0
    for _ in range(nent):
        if jar[pos:pos + 4] != b"PK\x01\x02":
            return 1
        method = struct.unpack_from("<H", jar, pos + 10)[0]
        nlen = struct.unpack_from("<H", jar, pos + 28)[0]
        elen = struct.unpack_from("<H", jar, pos + 30)[0]
        clen = struct.unpack_from("<H", jar, pos + 32)[0]
        lho = struct.unpack_from("<I", jar, pos + 42)[0]
        name = bytes(jar[pos + 46:pos + 46 + nlen])
        if name.endswith(b".dex") and method == 0:
            lnlen = struct.unpack_from("<H", jar, lho + 26)[0]
            lelen = struct.unpack_from("<H", jar, lho + 28)[0]
            data_off = lho + 30 + lnlen + lelen
            usize = struct.unpack_from("<I", jar, pos + 24)[0]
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
