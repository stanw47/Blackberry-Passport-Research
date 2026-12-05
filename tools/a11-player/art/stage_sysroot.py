#!/usr/bin/env python3
"""Stage the A11 ART/bionic libraries out of the reconstructed ext4 image.

Extracts every .so from:
  /system/lib
  /system/apex/com.android.art.release/lib
  /system/apex/com.android.runtime/lib (+ lib/bionic)

into F:/a11/sysroot/<group>/<name>.so, resolving symlinks whose target is a
file we also extract.  Used by symbol_closure.py before any on-device attempt.

Usage: stage_sysroot.py [image] [outdir]
"""
import os
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, "..", "..", "player-map"))
from ext4read import Ext4  # noqa: E402

S_IFMT = 0o170000
S_IFLNK = 0o120000
S_IFREG = 0o100000

GROUPS = [
    ("apex-art", "/system/apex/com.android.art.release/lib"),
    ("apex-art-javalib", "/system/apex/com.android.art.release/javalib"),
    ("apex-runtime", "/system/apex/com.android.runtime/lib"),
    ("apex-runtime-bionic", "/system/apex/com.android.runtime/lib/bionic"),
    ("system-lib", "/system/lib"),
    ("system-bin", "/system/bin"),
]


def read_inode(fs, ino):
    raw = fs.inode(ino)
    mode = struct.unpack_from("<H", raw, 0)[0]
    size = struct.unpack_from("<I", raw, 4)[0]
    size |= struct.unpack_from("<I", raw, 108)[0] << 32
    return mode, size, raw


def extract(fs, ino, path):
    mode, size, raw = read_inode(fs, ino)
    if (mode & S_IFMT) == S_IFLNK:
        if size < 60:
            target = raw[40:40 + size].decode("utf-8", "replace")
        else:
            target = fs.read_file(ino, size).decode("utf-8", "replace")
        return ("link", target)
    if (mode & S_IFMT) != S_IFREG:
        return ("other", None)
    os.makedirs(os.path.dirname(path), exist_ok=True)
    data = fs.read_file(ino, size)
    with open(path, "wb") as f:
        f.write(data)
    return ("file", len(data))


def main():
    image = sys.argv[1] if len(sys.argv) > 1 else r"F:\a11\system.img"
    out = sys.argv[2] if len(sys.argv) > 2 else r"F:\a11\sysroot"
    fs = Ext4(image)
    total = 0
    links = []

    for group, path in GROUPS:
        entries = fs.listdir(path)
        if not entries:
            print("%-22s MISSING %s" % (group, path))
            continue
        n = 0
        b = 0
        for name, ino, ftype in entries:
            if not (name.endswith(".so") or ".so." in name or
                    name.endswith(".jar") or name in
                    ("linker", "linker64", "app_process32", "app_process",
                     "dalvikvm32", "dalvikvm")):
                continue
            dest = os.path.join(out, group, name)
            kind, info = extract(fs, ino, dest)
            if kind == "file":
                n += 1
                b += info
            elif kind == "link":
                links.append((dest, info))
        total += b
        print("%-22s %4d files %9.1f MB" % (group, n, b / 1048576))

    # Resolve symlinks whose target exists inside the staged tree.
    resolved = 0
    import shutil
    for dest, target in links:
        cand = target
        if cand.startswith("/"):
            # map /system/lib/foo -> system-lib/foo, /system/bin/foo -> ...
            for group, prefix in (("system-lib", "/system/lib/"),
                                  ("system-bin", "/system/bin/"),
                                  ("apex-runtime", "/system/apex/com.android.runtime/lib/"),
                                  ("apex-art", "/system/apex/com.android.art.release/lib/")):
                if cand.startswith(prefix):
                    src = os.path.join(out, group, cand[len(prefix):])
                    if os.path.exists(src):
                        os.makedirs(os.path.dirname(dest), exist_ok=True)
                        if os.path.exists(dest):
                            os.remove(dest)
                        shutil.copyfile(src, dest)
                        resolved += 1
                        break
    print("resolved symlinks: %d/%d" % (resolved, len(links)))
    print("total: %.1f MB -> %s" % (total / 1048576, out))


if __name__ == "__main__":
    main()
