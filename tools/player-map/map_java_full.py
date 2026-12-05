#!/usr/bin/env python3
"""Complete Java layer extraction: every class, method (with descriptor) and field.

No per-source cap. Emits:
  java-classes-full.tsv        source, class, super, methods, fields
  java-methods-full.tsv.gz     source, class, method, descriptor
  java-fields-full.tsv.gz      source, class, field, type
"""
import os
import struct
import sys
import zipfile
import gzip


def uleb(buf, p):
    r = 0
    sh = 0
    while True:
        b = buf[p]
        p += 1
        r |= (b & 0x7F) << sh
        if not b & 0x80:
            return r, p
        sh += 7


def dex_full(buf):
    if buf[:4] != b"dex\n":
        return None
    s_size, s_off = struct.unpack_from("<II", buf, 56)
    t_size, t_off = struct.unpack_from("<II", buf, 64)
    p_size, p_off = struct.unpack_from("<II", buf, 72)
    f_size, f_off = struct.unpack_from("<II", buf, 80)
    m_size, m_off = struct.unpack_from("<II", buf, 88)
    c_size, c_off = struct.unpack_from("<II", buf, 96)

    strings = []
    for i in range(s_size):
        p = struct.unpack_from("<I", buf, s_off + 4 * i)[0]
        _, p = uleb(buf, p)
        end = buf.index(b"\x00", p)
        strings.append(buf[p:end].decode("utf-8", "replace"))
    types = [strings[struct.unpack_from("<I", buf, t_off + 4 * i)[0]] for i in range(t_size)]

    protos = []
    for i in range(p_size):
        _, ret, params_off = struct.unpack_from("<III", buf, p_off + 12 * i)
        parts = []
        if params_off:
            n = struct.unpack_from("<I", buf, params_off)[0]
            for k in range(n):
                ti = struct.unpack_from("<H", buf, params_off + 4 + 2 * k)[0]
                parts.append(types[ti] if ti < len(types) else "?")
        protos.append("(" + "".join(parts) + ")" + (types[ret] if ret < len(types) else "?"))

    methods = []
    for i in range(m_size):
        ci, pi, ni = struct.unpack_from("<HHI", buf, m_off + 8 * i)
        methods.append((types[ci] if ci < len(types) else "?",
                        strings[ni],
                        protos[pi] if pi < len(protos) else "()?"))

    fields = []
    for i in range(f_size):
        ci, ti, ni = struct.unpack_from("<HHI", buf, f_off + 8 * i)
        fields.append((types[ci] if ci < len(types) else "?",
                       strings[ni],
                       types[ti] if ti < len(types) else "?"))

    classes = []
    for i in range(c_size):
        base = c_off + 32 * i
        ci, acc, sup = struct.unpack_from("<III", buf, base)
        classes.append((types[ci] if ci < len(types) else "?",
                        types[sup] if sup < len(types) else ""))
    return classes, methods, fields


def odex_dex(buf):
    if buf[:4] != b"dey\n":
        return None
    off, ln = struct.unpack_from("<II", buf, 8)
    return buf[off:off + ln] if off and ln else None


def main():
    root, outdir = sys.argv[1], sys.argv[2]
    os.makedirs(outdir, exist_ok=True)
    n_src = 0
    tot_c = tot_m = tot_f = 0

    with gzip.open(os.path.join(outdir, "java-methods-full.tsv.gz"), "wt", encoding="utf-8") as fm, \
         gzip.open(os.path.join(outdir, "java-fields-full.tsv.gz"), "wt", encoding="utf-8") as ff, \
         open(os.path.join(outdir, "java-classes-full.tsv"), "w", encoding="utf-8") as fc:
        fm.write("source\tclass\tmethod\tdescriptor\n")
        ff.write("source\tclass\tfield\ttype\n")
        fc.write("source\tclass\tsuper\tmethods\tfields\n")

        for dirpath, _, files in os.walk(root):
            for name in sorted(files):
                path = os.path.join(dirpath, name)
                rel = os.path.relpath(path, root).replace("\\", "/")
                data = None
                if name.endswith(".odex"):
                    data = odex_dex(open(path, "rb").read())
                elif name.endswith((".jar", ".apk")):
                    try:
                        with zipfile.ZipFile(path) as z:
                            if "classes.dex" in z.namelist():
                                data = z.read("classes.dex")
                    except Exception:
                        data = None
                elif name.endswith(".dex"):
                    data = open(path, "rb").read()
                if not data:
                    continue
                try:
                    parsed = dex_full(data)
                except Exception as exc:
                    print("ERR", rel, exc)
                    continue
                if not parsed:
                    continue
                classes, methods, fields = parsed
                n_src += 1
                tot_c += len(classes)
                tot_m += len(methods)
                tot_f += len(fields)

                mcount = {}
                for cls, mname, desc in methods:
                    mcount[cls] = mcount.get(cls, 0) + 1
                    fm.write(f"{rel}\t{cls}\t{mname}\t{desc}\n")
                fcount = {}
                for cls, fname, ftype in fields:
                    fcount[cls] = fcount.get(cls, 0) + 1
                    ff.write(f"{rel}\t{cls}\t{fname}\t{ftype}\n")
                for cls, sup in classes:
                    fc.write(f"{rel}\t{cls}\t{sup}\t{mcount.get(cls, 0)}\t{fcount.get(cls, 0)}\n")

    print(f"sources={n_src} classes={tot_c} methods={tot_m} fields={tot_f}")


if __name__ == "__main__":
    main()
