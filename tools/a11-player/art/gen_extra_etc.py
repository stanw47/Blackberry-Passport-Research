#!/usr/bin/env python3
"""Extract /system/etc/{permissions,sysconfig,default-permissions} from the
Android image into a tree rooted at the staged ANDROID_ROOT, then tar it.

Usage: gen_extra_etc.py [image] [outdir]
Produces <outdir>/etc/... and <outdir>.tar (extract the tar at ANDROID_ROOT).
"""
import os
import struct
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, "..", "..", "player-map"))
from ext4read import Ext4  # noqa: E402

DIRS = ("/system/etc/permissions", "/system/etc/sysconfig",
        "/system/etc/default-permissions")


def main():
    image = sys.argv[1] if len(sys.argv) > 1 else r"F:\a11\system.img"
    out = sys.argv[2] if len(sys.argv) > 2 else os.path.join(HERE, "out", "extra_etc")
    fs = Ext4(image)
    rows = []

    def walk(path):
        try:
            entries = fs.listdir(path)
        except Exception:
            return
        for name, ino, ftype in (entries or []):
            p = path + "/" + name
            if ftype == 2:
                walk(p)
            elif ftype == 1:
                raw = fs.inode(ino)
                size = struct.unpack_from("<I", raw, 4)[0]
                size |= struct.unpack_from("<I", raw, 108)[0] << 32
                rel = p[len("/system"):]          # /etc/...
                dst = os.path.join(out, rel.lstrip("/"))
                os.makedirs(os.path.dirname(dst), exist_ok=True)
                with open(dst, "wb") as f:
                    f.write(fs.read_file(ino, size))
                rows.append((rel, size))

    for d in DIRS:
        walk(d)
    with open(os.path.join(out, "manifest.txt"), "w") as f:
        f.write("\n".join("%s %d" % r for r in rows))
    tar = out.rstrip("/\\") + ".tar"
    subprocess.run(["tar", "-cf", tar, "."], cwd=out, check=False)
    print("files=%d tar=%s" % (len(rows), tar))


if __name__ == "__main__":
    main()
