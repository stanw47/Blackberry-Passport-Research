#!/usr/bin/env python3
"""Stage the dependency closure of a system library for QNX bring-up.

Copies every DT_NEEDED entry (recursively) from the extracted Android image
into a staging directory and rewrites Android packed relocations to standard
DT_REL with fix_android_relocs.py.

Usage: stage_android_closure.py <root-soname> <dest-dir>
"""
import os
import shutil
import struct
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
SOURCES = [
    r"F:\a11\sysroot\system-lib",
    r"F:\a11\sysroot\apex-art",
    os.path.join(HERE, "out", "androidlibs"),
    os.path.join(HERE, "out", "libs"),
]
# Provided by the QNX shim / already-loaded APEX copies.
SKIP = {"libc.so", "libdl.so", "libm.so"}


def needed(path):
    d = open(path, "rb").read()
    if d[:4] != b"\x7fELF" or d[4] != 1:
        return []
    phoff = struct.unpack_from("<I", d, 0x1C)[0]
    phents = struct.unpack_from("<H", d, 0x2A)[0]
    phnum = struct.unpack_from("<H", d, 0x2C)[0]
    dyn = None
    loads = []
    for i in range(phnum):
        o = phoff + i * phents
        t = struct.unpack_from("<I", d, o)[0]
        off, va, pa, fs, ms, fl, al = struct.unpack_from("<IIIIIII", d, o + 4)
        if t == 2:
            dyn = (off, fs)
        if t == 1:
            loads.append((off, va, fs))
    if not dyn:
        return []
    doff, dsz = dyn
    ents = {}
    o = doff
    while o + 8 <= doff + dsz:
        tag, val = struct.unpack_from("<iI", d, o)
        if tag == 0:
            break
        ents.setdefault(tag, []).append(val)
        o += 8
    strtab = ents.get(5, [0])[0]
    def v2o(va):
        for off, v, fs in loads:
            if v <= va < v + fs:
                return off + (va - v)
        return None
    so = v2o(strtab)
    if so is None:
        return []
    out = []
    for v in ents.get(1, []):
        e = d.find(b"\0", so + v)
        out.append(d[so + v:e].decode("latin1"))
    return out


def index():
    idx = {}
    for r in SOURCES:
        if not os.path.isdir(r):
            continue
        for n in os.listdir(r):
            if n.endswith(".so"):
                idx.setdefault(n, os.path.join(r, n))
    return idx


def main(start, dest):
    idx = index()
    os.makedirs(dest, exist_ok=True)
    seen = {}
    q = [start]
    missing = set()
    while q:
        n = q.pop()
        if n in seen or n in SKIP:
            continue
        p = idx.get(n)
        if not p:
            missing.add(n)
            continue
        seen[n] = p
        for d in needed(p):
            if d not in seen and d not in SKIP:
                q.append(d)
    total = 0
    for n, p in sorted(seen.items()):
        dst = os.path.join(dest, n)
        if os.path.abspath(p) == os.path.abspath(dst):
            pass
        else:
            shutil.copyfile(p, dst)
        total += os.path.getsize(dst)
        # convert when Android packed relocations are present
        try:
            subprocess.run([sys.executable, os.path.join(HERE, "fix_android_relocs.py"),
                            dst, dst + ".fixed"],
                           check=False, capture_output=True)
            if os.path.exists(dst + ".fixed"):
                os.replace(dst + ".fixed", dst)
        except Exception as e:
            print("convert failed", n, e)
    print("staged %d libs, %.1f MiB, missing %d" %
          (len(seen), total / 1048576.0, len(missing)))
    for n in sorted(missing):
        print("  MISSING", n)
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1], sys.argv[2]))
