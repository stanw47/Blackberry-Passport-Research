#!/usr/bin/env python3
"""Dump the complete string table of every dex/odex/jar/apk in the runtime."""
import os, sys, struct, zipfile, io, gzip

def dex_strings(buf):
    if buf[:4] != b"dex\n":
        return None
    size, off = struct.unpack_from("<II", buf, 56)
    out = []
    for i in range(size):
        p = struct.unpack_from("<I", buf, off + 4 * i)[0]
        while buf[p] & 0x80:
            p += 1
        p += 1
        end = buf.index(b"\x00", p)
        out.append(buf[p:end].decode("utf-8", "replace"))
    return out

def oe_dex(buf):
    if buf[:4] != b"dey\n":
        return None
    off, ln = struct.unpack_from("<II", buf, 8)
    return buf[off:off + ln] if off and ln else None

root, outp = sys.argv[1], sys.argv[2]
n_files = n_strings = 0
with gzip.open(outp, "wt", encoding="utf-8") as w:
    w.write("source\tstring\n")
    for dp, _, fs in os.walk(root):
        for f in sorted(fs):
            p = os.path.join(dp, f)
            rel = os.path.relpath(p, root).replace("\\", "/")
            data = None
            src = rel
            if f.endswith(".dex"):
                data = open(p, "rb").read()
            elif f.endswith(".odex"):
                data = oe_dex(open(p, "rb").read())
            elif f.endswith((".jar", ".apk")):
                try:
                    with zipfile.ZipFile(p) as z:
                        if "classes.dex" in z.namelist():
                            data = z.read("classes.dex")
                            src = rel + "!classes.dex"
                except Exception:
                    data = None
            if not data:
                continue
            try:
                ss = dex_strings(data)
            except Exception:
                ss = None
            if not ss:
                continue
            n_files += 1
            for s in ss:
                s = s.replace("\t", " ").replace("\n", " ")
                w.write(f"{src}\t{s}\n")
            n_strings += len(ss)
print("sources:", n_files, "strings:", n_strings)
