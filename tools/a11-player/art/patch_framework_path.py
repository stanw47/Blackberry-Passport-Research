#!/usr/bin/env python3
"""Redirect AssetManager.FRAMEWORK_APK_PATH in framework.jar in place.

A11's AssetManager.java hardcodes "/system/framework/framework-res.apk".
We cannot touch the stock 4.3 player's /system tree, so rewrite that dex
string constant to an equal-length path we control.  Boot jars store their
classesN.dex uncompressed, so the patch is byte-for-byte in place; only the
dex Adler-32 and the zip CRCs change.
"""
import struct
import sys
import zlib

OLD = b"/system/framework/framework-res.apk"
NEW = b"/accounts/devuser/a11art/a11res.apk"
OLD2 = b"/system/framework/org.lineageos.platform-res.apk"
NEW2 = b"/accounts/devuser/a11art/li/lineage-platform.apk"

assert len(OLD) == len(NEW), (len(OLD), len(NEW))
assert len(OLD2) == len(NEW2), (len(OLD2), len(NEW2))

PATCHES = [(OLD, NEW), (OLD2, NEW2)]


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


def patch_dex(d):
    found = False
    for old, new in PATCHES:
        pos = 0
        while True:
            idx = d.find(old + b"\x00", pos)
            if idx < 0:
                break
            n, _ = uleb(d, idx - 1)
            if n != len(old):
                print("unexpected string length prefix %d at 0x%x" % (n, idx - 1))
                return False
            d[idx:idx + len(new)] = new
            print("patched dex string at 0x%x (%s)" % (idx, old.decode()))
            pos = idx + len(new) + 1
            found = True
    if not found:
        return False
    body = bytearray(d)
    body[8:12] = struct.pack("<I", zlib.adler32(bytes(body[12:])) & 0xffffffff)
    d[:] = body
    return True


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
                print("  entry", name.decode())
        pos += 46 + nlen + elen + clen
    with open(path, "wb") as f:
        f.write(jar)
    print("patched entries:", patched)
    return 0 if patched else 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1]))
