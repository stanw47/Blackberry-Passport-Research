#!/usr/bin/env python3
"""Patch StorageManagerService.fstrim/runIdleMaint to return immediately.

On this bring-up there is no vold binder, and `UpdatePackagesIfNeeded`
triggers fstrim idle maintenance on the StorageManagerService handler thread.
`fstrim()` calls `needsCheckpoint()` -> `mVold.needsCheckpoint()` and the
uncaught NPE kills the system process (AndroidRuntime treats uncaught
exceptions on system-process threads as fatal).

Returning early from the maintenance entry points is safe: it only skips a
trim/GC pass.

Usage: patch_services_vold.py <in.jar> <out.jar>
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

CLASS = "Lcom/android/server/StorageManagerService;"
TARGETS = {
    ("fstrim", "(ILandroid/os/IVoldTaskListener;)V"),
    ("runIdleMaint", "(Ljava/lang/Runnable;)V"),
}


def find_methods(dex):
    base = dex.u32(100)
    n = dex.u32(96)
    for i in range(n):
        off = base + 32 * i
        cls_idx = dex.u32(off)
        data_off = dex.u32(off + 24)
        if not data_off:
            continue
        if dex.type_str(cls_idx) != CLASS:
            continue
        o = data_off
        sf, o = dex.uleb(o)
        inf, o = dex.uleb(o)
        dm, o = dex.uleb(o)
        vm, o = dex.uleb(o)
        for _ in range(sf + inf):
            _, o = dex.uleb(o)
            _, o = dex.uleb(o)
        out = []
        for count in (dm, vm):
            mid_base = 0
            for _ in range(count):
                diff, o = dex.uleb(o)
                mid_base += diff
                acc, o = dex.uleb(o)
                code, o = dex.uleb(o)
                mo = dex.u32(92) + 8 * mid_base
                proto = dex.u16(mo + 2)
                name = dex.string(dex.u32(mo + 4))
                sig = dex.proto_sig(proto)
                if (name, sig) in TARGETS:
                    out.append((name, sig, code))
        return out
    return []


def patch_dex(data):
    dex = g.Dex(data)
    hits = find_methods(dex)
    for name, sig, code in hits:
        if not code:
            continue
        # code_item: registers(2) ins(2) outs(2) tries(2) debug(4) insns_size(4),
        # then insns at +16.
        insns = code + 16
        print("patch %s%s at dex 0x%x (insns 0x%x)" % (name, sig, code, insns))
        data[insns] = 0x0e          # return-void
        data[insns + 1] = 0x00
    if hits:
        data[12:32] = hashlib.sha1(bytes(data[32:])).digest()
        struct.pack_into("<I", data, 8,
                         zlib.adler32(bytes(data[12:])) & 0xffffffff)
    return hits


def main():
    src, dst = sys.argv[1], sys.argv[2]
    z = zipfile.ZipFile(src)
    items = [(i, z.read(i.filename)) for i in z.infolist()]
    total = 0
    for info, data in items:
        if not (info.filename.startswith("classes") and
                info.filename.endswith(".dex")):
            continue
        buf = bytearray(data)
        hits = patch_dex(buf)
        total += len(hits)
        if hits:
            for k, (i2, d2) in enumerate(items):
                if i2.filename == info.filename:
                    items[k] = (i2, bytes(buf))
    out = zipfile.ZipFile(dst, "w", zipfile.ZIP_DEFLATED)
    for info, data in items:
        out.writestr(info, data)
    out.close()
    print("patched %d method(s) -> %s (%d bytes)" %
          (total, dst, os.path.getsize(dst)))
    if total != len(TARGETS):
        print("WARNING: expected %d methods" % len(TARGETS))


if __name__ == "__main__":
    main()
