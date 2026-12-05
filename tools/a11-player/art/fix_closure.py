#!/usr/bin/env python3
"""Prepare every library in libart.so's closure for QNX:
  - unpack Android APS2/RELR relocations into a standard DT_REL table;
  - replace ld-android.so with the loadable stub;
  - bypass libc++'s blocking iostream constructor (zero INIT_ARRAYSZ).

Usage: fix_closure.py [sysroot] [outdir]
"""
import os
import shutil
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
from symbol_closure import index_sysroot, scan  # noqa: E402
import unpack_android_relocs as unpack  # noqa: E402

DT_INIT_ARRAYSZ = 0x1B
DT_FINI_ARRAYSZ = 0x1C
PT_GNU_RELRO = 0x6474E552


def strip_relro(path):
    data = bytearray(open(path, "rb").read())
    e_phoff = struct.unpack_from("<I", data, 0x1C)[0]
    e_phentsize = struct.unpack_from("<H", data, 0x2A)[0]
    e_phnum = struct.unpack_from("<H", data, 0x2C)[0]
    for i in range(e_phnum):
        o = e_phoff + i * e_phentsize
        if struct.unpack_from("<I", data, o)[0] == PT_GNU_RELRO:
            struct.pack_into("<I", data, o, 0)
    open(path, "wb").write(data)


def zero_init_arrays(path):
    data = bytearray(open(path, "rb").read())
    e_phoff = struct.unpack_from("<I", data, 0x1C)[0]
    e_phentsize = struct.unpack_from("<H", data, 0x2A)[0]
    e_phnum = struct.unpack_from("<H", data, 0x2C)[0]
    dyn = None
    for i in range(e_phnum):
        o = e_phoff + i * e_phentsize
        if struct.unpack_from("<I", data, o)[0] == 2:  # PT_DYNAMIC
            dyn = (struct.unpack_from("<I", data, o + 4)[0],
                   struct.unpack_from("<I", data, o + 16)[0])
            break
    if not dyn:
        return
    for o in range(dyn[0], dyn[0] + dyn[1], 8):
        tag = struct.unpack_from("<I", data, o)[0]
        if tag in (DT_INIT_ARRAYSZ, DT_FINI_ARRAYSZ):
            struct.pack_into("<II", data, o, tag, 0)
    open(path, "wb").write(data)


def main():
    root = sys.argv[1] if len(sys.argv) > 1 else r"F:\a11\sysroot"
    out = sys.argv[2] if len(sys.argv) > 2 else os.path.join(HERE, "out", "fixed")
    os.makedirs(out, exist_ok=True)
    idx = index_sysroot(root)
    ws1 = r"C:\Users\Stanley Williamson\Desktop\Blackberry-Classic-Research\ws1\build\libc.so"
    special = {"libc.so": ws1}

    loaded = {}
    queue = ["libart.so"]
    while queue:
        name = queue.pop(0)
        if name in loaded:
            continue
        p = special.get(name) or idx.get(name)
        if not p or not os.path.exists(p):
            continue
        loaded[name] = p
        for dep in scan(p)["needed"]:
            if dep not in loaded:
                queue.append(dep)

    ok = fail = 0
    for name in sorted(loaded):
        src = loaded[name]
        if name in ("libc.so", "libqnxbind.so", "libc.so.3"):
            continue
        dst = os.path.join(out, name)
        if name == "ld-android.so":
            shutil.copyfile(os.path.join(HERE, "out", "ld-android.so"), dst)
            print("%-28s ld-android stub" % name)
            ok += 1
            continue
        try:
            unpack.patch(src, dst)
            strip_relro(dst)
            if name == "libc++.so":
                zero_init_arrays(dst)
                print("  (libc++ INIT/FINI arrays disabled for bring-up)")
            ok += 1
        except Exception as e:
            print("%-28s FAILED: %s" % (name, e))
            fail += 1
    print("fixed %d, failed %d -> %s" % (ok, fail, out))
    return 1 if fail else 0


if __name__ == "__main__":
    sys.exit(main())
