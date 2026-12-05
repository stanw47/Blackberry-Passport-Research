#!/usr/bin/env python3
"""Targeted re-extraction for JNI names not covered by the capped method table."""
import os, re, struct, sys, zipfile, io

def dex_tables(buf):
    if buf[:4] != b"dex\n":
        return None
    (string_ids_size, string_ids_off) = struct.unpack_from("<II", buf, 56)
    (type_ids_size, type_ids_off) = struct.unpack_from("<II", buf, 64)
    (proto_ids_size, proto_ids_off) = struct.unpack_from("<II", buf, 72)
    (field_ids_size, field_ids_off) = struct.unpack_from("<II", buf, 80)
    (method_ids_size, method_ids_off) = struct.unpack_from("<II", buf, 88)
    (class_defs_size, class_defs_off) = struct.unpack_from("<II", buf, 96)
    strings = []
    for i in range(string_ids_size):
        p = struct.unpack_from("<I", buf, string_ids_off + 4 * i)[0]
        while buf[p] & 0x80:
            p += 1
        p += 1
        end = buf.index(b"\x00", p)
        strings.append(buf[p:end].decode("utf-8", "replace"))
    types = [strings[struct.unpack_from("<I", buf, type_ids_off + 4 * i)[0]] for i in range(type_ids_size)]
    methods = []
    for i in range(method_ids_size):
        ci, pi, ni = struct.unpack_from("<HHI", buf, method_ids_off + 8 * i)
        methods.append((types[ci] if ci < len(types) else "?", strings[ni]))
    return methods

def oe_dex(buf):
    if buf[:4] != b"dey\n":
        return None
    off, ln = struct.unpack_from("<II", buf, 8)
    return buf[off:off + ln] if off and ln else None

root = sys.argv[1]
want = set(x.strip() for x in open(sys.argv[2]) if x.strip())
found = {}
for dp, _, fs in os.walk(root):
    for f in fs:
        p = os.path.join(dp, f)
        rel = os.path.relpath(p, root).replace("\\", "/")
        data = None
        if f.endswith(".odex"):
            data = oe_dex(open(p, "rb").read())
        elif f.endswith((".jar", ".apk")):
            try:
                with zipfile.ZipFile(p) as z:
                    if "classes.dex" in z.namelist():
                        data = z.read("classes.dex")
            except Exception:
                data = None
        elif f.endswith(".dex"):
            data = open(p, "rb").read()
        if not data:
            continue
        try:
            ms = dex_tables(data)
        except Exception:
            ms = None
        if not ms:
            continue
        for cls, name in ms:
            if name in want:
                found.setdefault(name, set()).add((cls.lstrip("L").rstrip(";").replace("/", "."), rel))

for n in sorted(want):
    hits = sorted(found.get(n, []))
    print(f"{n:<28} {len(hits):>3}  " + "; ".join(h[0] for h in hits[:4]))
print("\nresolved:", len(found), "/", len(want))
