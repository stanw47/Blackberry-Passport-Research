#!/usr/bin/env python3
"""Deep map of the BB10 Android runtime.

Emits into recon/player-map/:
  inventory.tsv        path, size, sha256, kind, extra
  java-classes.tsv     dex/odex/zip -> class, superclass, methods, fields
  java-methods.tsv     dex/odex/zip -> class#method(proto)  (sampled cap)
  strings-surface.tsv  interesting strings (paths/pps/props/intents) per file
  apk-packages.tsv     apk -> package name + version (from AndroidManifest, best effort)
"""
import os, re, sys, json, hashlib, struct, zipfile, io
from collections import Counter

ROOT = sys.argv[1]
OUT = sys.argv[2]
os.makedirs(OUT, exist_ok=True)

INTERESTING = [
    (r"^/pps/", "pps"),
    (r"^/dev/", "dev"),
    (r"^/accounts/", "path"),
    (r"^/apps/", "path"),
    (r"^/data/", "path"),
    (r"^/system/", "path"),
    (r"^/base/", "path"),
    (r"^/var/", "path"),
    (r"^android\.intent\.", "intent"),
    (r"^content://", "uri"),
    (r"^http", "url"),
    (r"^persist\.", "prop"),
    (r"^ro\.", "prop"),
    (r"^sys\.", "prop"),
    (r"^ctl\.start", "prop"),
    (r"^[a-z_]+\.[a-z_]+\.action\.", "action"),
]

def kind_of(name, head):
    if head[:4] == b"\x7fELF":
        return "elf"
    if name.endswith(".jar"):
        return "jar"
    if name.endswith(".apk"):
        return "apk"
    if name.endswith(".odex"):
        return "odex"
    if name.endswith(".dex"):
        return "dex"
    if name.endswith(".so") or ".so." in name:
        return "lib"
    if name.endswith(".rcfs"):
        return "rcfs"
    if head[:4] == b"\x89PNG":
        return "png"
    if name.endswith(".xml"):
        return "xml"
    if name.endswith(".db") or name.endswith("-journal") or name.endswith("-wal"):
        return "db"
    return "other"

# ---------------- dex ----------------
def dex_strings_types(buf):
    """Return (strings, types, classes, methods, fields) from a raw dex buffer."""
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
        off = struct.unpack_from("<I", buf, string_ids_off + 4 * i)[0]
        p = off
        # uleb128 utf16 length
        while buf[p] & 0x80:
            p += 1
        p += 1
        end = buf.index(b"\x00", p)
        strings.append(buf[p:end].decode("utf-8", "replace"))

    types = []
    for i in range(type_ids_size):
        s = struct.unpack_from("<I", buf, type_ids_off + 4 * i)[0]
        types.append(strings[s])

    classes = []
    for i in range(class_defs_size):
        base = class_defs_off + 32 * i
        ci = struct.unpack_from("<I", buf, base)[0]
        sup = struct.unpack_from("<I", buf, base + 8)[0]
        cname = types[ci] if ci < len(types) else "?"
        sname = types[sup] if sup < len(types) else None
        classes.append((cname, sname))

    methods = []
    for i in range(method_ids_size):
        base = method_ids_off + 8 * i
        ci, pi, ni = struct.unpack_from("<HHI", buf, base)
        cname = types[ci] if ci < len(types) else "?"
        methods.append((cname, strings[ni]))

    fields = []
    for i in range(field_ids_size):
        base = field_ids_off + 8 * i
        ci, ti, ni = struct.unpack_from("<HHI", buf, base)
        cname = types[ci] if ci < len(types) else "?"
        fields.append((cname, strings[ni]))

    return strings, types, classes, methods, fields

def oe_dex(buf):
    """odex (dey\n) -> embedded dex slice."""
    if buf[:4] != b"dey\n":
        return None
    (dex_off, dex_len) = struct.unpack_from("<II", buf, 8)
    if dex_off == 0 or dex_len == 0:
        return None
    return buf[dex_off:dex_off + dex_len]

inv = open(os.path.join(OUT, "inventory.tsv"), "w", encoding="utf-8")
inv.write("path\tsize\tsha256\tkind\tdetail\n")
jc = open(os.path.join(OUT, "java-classes.tsv"), "w", encoding="utf-8")
jc.write("source\tclass\tsuper\tmethods\tfields\n")
jm = open(os.path.join(OUT, "java-methods.tsv"), "w", encoding="utf-8")
jm.write("source\tclass\tmethod\n")
ss = open(os.path.join(OUT, "strings-surface.tsv"), "w", encoding="utf-8")
ss.write("file\tkind\tstring\n")
apk = open(os.path.join(OUT, "apk-packages.tsv"), "w", encoding="utf-8")
apk.write("file\tpackage\tnote\n")

stats = Counter()
for dp, _, fs in os.walk(ROOT):
    for f in sorted(fs):
        p = os.path.join(dp, f)
        rel = os.path.relpath(p, ROOT).replace("\\", "/")
        try:
            data = open(p, "rb").read()
        except OSError:
            continue
        size = len(data)
        kind = kind_of(f, data)
        sha = hashlib.sha256(data).hexdigest()
        detail = ""
        stats[kind] += 1

        dexbuf = None
        src = None
        if kind == "dex":
            dexbuf, src = data, rel
        elif kind == "odex":
            dexbuf, src = oe_dex(data), rel
        elif kind in ("jar", "apk"):
            try:
                with zipfile.ZipFile(io.BytesIO(data)) as z:
                    names = z.namelist()
                    detail = "entries=%d" % len(names)
                    if "classes.dex" in names:
                        dexbuf, src = z.read("classes.dex"), rel + "!classes.dex"
                    if kind == "apk":
                        mf = z.read("AndroidManifest.xml") if "AndroidManifest.xml" in names else b""
                        # binary XML: package is a UTF-16 string in the pool; best-effort
                        m = re.findall(rb"(?:[a-zA-Z][a-zA-Z0-9_]*\.)+[a-zA-Z][a-zA-Z0-9_]*", mf)
                        cands = [x.decode() for x in m if x.count(b".") >= 2 and 4 < len(x) < 60]
                        pkg = ""
                        for c in cands:
                            if c.startswith("com.") or c.startswith("org.") or c.startswith("net."):
                                pkg = c
                                break
                        apk.write(f"{rel}\t{pkg}\t{detail}\n")
            except Exception as e:
                detail = "zip-error:%s" % e

        if dexbuf:
            try:
                r = dex_strings_types(dexbuf)
                if r:
                    strings, types, classes, methods, fields = r
                    mc, fc = Counter(), Counter()
                    for c, n in methods:
                        mc[c] += 1
                    for c, n in fields:
                        fc[c] += 1
                    for c, s in classes:
                        jc.write(f"{src}\t{c}\t{s or ''}\t{mc.get(c,0)}\t{fc.get(c,0)}\n")
                    # cap methods per source to keep the file manageable
                    lim = 40000
                    for i, (c, n) in enumerate(methods):
                        if i >= lim:
                            break
                        jm.write(f"{src}\t{c}\t{n}\n")
                    detail = (detail + " " if detail else "") + f"classes={len(classes)} methods={len(methods)} fields={len(fields)}"
            except Exception as e:
                detail = (detail + " " if detail else "") + "dex-error:%s" % e

        if kind == "elf":
            for m in re.finditer(rb"[ -~]{6,}", data):
                s = m.group().decode("ascii", "replace")
                for pat, cat in INTERESTING:
                    if re.match(pat, s):
                        ss.write(f"{rel}\t{cat}\t{s}\n")
                        break
            detail = "elf32"

        inv.write(f"{rel}\t{size}\t{sha}\t{kind}\t{detail}\n")

for f in (inv, jc, jm, ss, apk):
    f.close()
print("kinds:", dict(stats))
print("done")
