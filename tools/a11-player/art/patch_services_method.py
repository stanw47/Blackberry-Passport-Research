#!/usr/bin/env python3
"""Return-early patcher for a method in services.jar (or any dex jar).

Usage:
  patch_services_method.py <in.jar> <out.jar> <class-desc> <name> <sig> [ret]

  class-desc e.g. Lcom/android/server/Foo;
  sig        e.g. (ILandroid/os/IBinder;)V
  ret        void (default) | zero | null | wide

Patches the first instructions of the method to return immediately, then
recomputes each modified dex's SHA-1 signature and adler32 checksum.  Used to
skip bring-up host-dependent code paths (health HAL, vold, ...).
"""
import hashlib
import os
import struct
import sys
import zipfile
import zlib

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import gen_servers_stub as g  # noqa: E402

RET = {
    # const/4 v0, #0; <return>
    "void": bytes([0x0e, 0x00]),
    "zero": bytes([0x12, 0x00, 0x0f, 0x00]),
    "null": bytes([0x12, 0x00, 0x11, 0x00]),
    "wide": bytes([0x12, 0x00, 0x10, 0x00]),
}


def find_method(dex, cls, name, sig):
    base = dex.u32(100)
    n = dex.u32(96)
    for i in range(n):
        off = base + 32 * i
        if dex.type_str(dex.u32(off)) != cls:
            continue
        data_off = dex.u32(off + 24)
        if not data_off:
            return None
        o = data_off
        sf, o = dex.uleb(o)
        inf, o = dex.uleb(o)
        dm, o = dex.uleb(o)
        vm, o = dex.uleb(o)
        for _ in range(sf + inf):
            _, o = dex.uleb(o)
            _, o = dex.uleb(o)
        for count in (dm, vm):
            mid_base = 0
            for _ in range(count):
                diff, o = dex.uleb(o)
                mid_base += diff
                _, o = dex.uleb(o)
                code, o = dex.uleb(o)
                mo = dex.u32(92) + 8 * mid_base
                if dex.string(dex.u32(mo + 4)) != name:
                    continue
                if dex.proto_sig(dex.u16(mo + 2)) != sig:
                    continue
                return code
        return None
    return None


def main():
    src, dst, cls, name, sig = sys.argv[1:6]
    ret = sys.argv[6] if len(sys.argv) > 6 else "void"
    blob = RET[ret]
    z = zipfile.ZipFile(src)
    items = [(i, z.read(i.filename)) for i in z.infolist()]
    hits = 0
    for idx, (info, data) in enumerate(items):
        if not (info.filename.startswith("classes") and
                info.filename.endswith(".dex")):
            continue
        buf = bytearray(data)
        dex = g.Dex(buf)
        code = find_method(dex, cls, name, sig)
        if code is None:
            continue
        insns = code + 16
        print("patch %s.%s%s at dex 0x%x insns 0x%x" % (cls, name, sig, code, insns))
        buf[insns:insns + len(blob)] = blob
        buf[12:32] = hashlib.sha1(bytes(buf[32:])).digest()
        struct.pack_into("<I", buf, 8, zlib.adler32(bytes(buf[12:])) & 0xffffffff)
        items[idx] = (info, bytes(buf))
        hits += 1
    out = zipfile.ZipFile(dst, "w", zipfile.ZIP_DEFLATED)
    for info, data in items:
        out.writestr(info, data)
    out.close()
    print("patched %d method(s) -> %s (%d bytes)" %
          (hits, dst, os.path.getsize(dst)))
    if hits == 0:
        raise SystemExit(1)


if __name__ == "__main__":
    main()
