#!/usr/bin/env python3
"""Parse binary AndroidManifest.xml (AXML) properly and extract package/version."""
import os, sys, struct, zipfile

def parse_axml(buf):
    if len(buf) < 8 or struct.unpack_from("<H", buf, 0)[0] != 0x0003:
        return {}
    pos = 8
    strings = []
    while pos + 8 <= len(buf):
        ctype, hsize, csize = struct.unpack_from("<HHI", buf, pos)
        if csize == 0:
            break
        if ctype == 0x0001:  # string pool
            scount, scount2, sflags, sstart, sstyle = struct.unpack_from("<IIIII", buf, pos + 8)
            utf8 = bool(sflags & (1 << 8))
            offs = []
            p = pos + 28
            for i in range(scount):
                offs.append(struct.unpack_from("<I", buf, p + 4 * i)[0])
            base = pos + sstart
            for off in offs:
                q = base + off
                if utf8:
                    # u16 len (varint), u8 len, bytes
                    l = buf[q]; q += 1
                    if l & 0x80:
                        q += 1
                    ln = buf[q]; q += 1
                    if ln & 0x80:
                        ln = ((ln & 0x7f) << 8) | buf[q]; q += 1
                    strings.append(buf[q:q + ln].decode("utf-8", "replace"))
                else:
                    ln = struct.unpack_from("<H", buf, q)[0]; q += 2
                    if ln & 0x8000:
                        ln2 = struct.unpack_from("<H", buf, q)[0]; q += 2
                        ln = ((ln & 0x7fff) << 16) | ln2
                    strings.append(buf[q:q + ln * 2].decode("utf-16-le", "replace"))
        elif ctype == 0x0102:  # START_ELEMENT
            # chunk: header(8) + line(4) + comment(4) + ns(4) + name(4) + attrStart(2) + attrSize(2) + attrCount(2) + id/class/style(6)
            nameIdx = struct.unpack_from("<I", buf, pos + 20)[0]
            attrStart = struct.unpack_from("<H", buf, pos + 24)[0]
            attrSize = struct.unpack_from("<H", buf, pos + 26)[0]
            attrCount = struct.unpack_from("<H", buf, pos + 28)[0]
            tag = strings[nameIdx] if nameIdx < len(strings) else ""
            attrs = {}
            ap = pos + 16 + attrStart
            for i in range(attrCount):
                a = ap + i * attrSize
                a_name = struct.unpack_from("<I", buf, a + 4)[0]
                raw = struct.unpack_from("<i", buf, a + 8)[0]
                dtype = buf[a + 15]
                data = struct.unpack_from("<i", buf, a + 16)[0]
                key = strings[a_name] if a_name < len(strings) else ""
                if raw >= 0 and raw < len(strings):
                    val = strings[raw]
                elif dtype == 0x03 and data < len(strings):
                    val = strings[data]
                else:
                    val = data
                attrs[key] = val
            if tag == "manifest":
                return attrs
        if ctype in (0x0003,):
            pos += csize
        else:
            pos += csize
    return {}

root = sys.argv[1]
out = sys.argv[2]
rows = []
for dp, _, fs in os.walk(root):
    for f in fs:
        if not f.endswith(".apk"):
            continue
        p = os.path.join(dp, f)
        rel = os.path.relpath(p, root).replace("\\", "/")
        pkg, ver = "", ""
        try:
            with zipfile.ZipFile(p) as z:
                if "AndroidManifest.xml" in z.namelist():
                    a = parse_axml(z.read("AndroidManifest.xml"))
                    pkg = str(a.get("package", ""))
                    ver = str(a.get("versionName", ""))
        except Exception as e:
            pkg = "ERR:" + str(e)[:30]
        rows.append((rel, pkg, ver))
rows.sort()
with open(os.path.join(out, "apk-packages.tsv"), "w", encoding="utf-8") as f:
    f.write("file\tpackage\tversion\n")
    for r in rows:
        f.write("\t".join(r) + "\n")
print("apks:", len(rows), "named:", sum(1 for r in rows if r[1] and not r[1].startswith("ERR")))
for r in rows[:10]:
    print(" ", r[1], "|", os.path.basename(r[0]))
