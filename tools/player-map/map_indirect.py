#!/usr/bin/env python3
"""Resolve indirect-call targets: relocated function-pointer tables (incl. C++ vtables)
plus counts of register-indirect call sites (blx/bx) per ELF."""
import os, re, struct, subprocess, sys, gzip, bisect

READELF = r"C:\Program Files (x86)\Arm GNU Toolchain arm-none-eabi\12.2 mpacbti-rel1\bin\arm-none-eabi-readelf.exe"
ROOT, OUTDIR = sys.argv[1], sys.argv[2]
os.makedirs(OUTDIR, exist_ok=True)

def secs_of(path):
    out = subprocess.run([READELF, "-SW", path], capture_output=True, text=True, errors="replace").stdout
    s = []
    for line in out.splitlines():
        m = re.match(r"\s*\[\s*\d+\]\s+(\S+)\s+(\S+)\s+([0-9a-f]+)\s+([0-9a-f]+)\s+([0-9a-f]+)\s+\S+\s+(\S*)", line)
        if m:
            s.append((m.group(1), int(m.group(3), 16), int(m.group(4), 16), int(m.group(5), 16), m.group(6)))
    return s

def syms_of(path):
    out = subprocess.run([READELF, "-sW", path], capture_output=True, text=True, errors="replace").stdout
    funcs, alls = [], []
    for line in out.splitlines():
        m = re.match(r"\s*\d+:\s+([0-9a-f]{8})\s+(\d+)\s+(FUNC|OBJECT)\s+\S+\s+\S+\s+(\S+)\s+(.+)$", line)
        if not m or m.group(3) == "UND":
            continue
        addr, size, typ, name = int(m.group(1), 16), int(m.group(2)), m.group(3), m.group(5).strip()
        alls.append((addr, name))
        if typ == "FUNC":
            funcs.append((addr, size, name))
    funcs.sort(); alls.sort()
    fa = [f[0] for f in funcs]
    aa = [a[0] for a in alls]
    def lookup_fn(va):
        v = va & ~1
        i = bisect.bisect_right(fa, v) - 1
        if i >= 0:
            a, sz, nm = funcs[i]
            if v < a + max(sz, 2):
                return nm, v - a
        return "", v
    def lookup_any(va):
        i = bisect.bisect_right(aa, va) - 1
        if i >= 0:
            return alls[i][1], va - alls[i][0]
        return "", va
    return lookup_fn, lookup_any

rows = []
summary = []
bx_total = 0
for dp, _, fs in os.walk(ROOT):
    for f in sorted(fs):
        p = os.path.join(dp, f)
        try:
            if open(p, "rb").read(4) != b"\x7fELF":
                continue
        except OSError:
            continue
        rel = os.path.relpath(p, ROOT).replace("\\", "/")
        data = open(p, "rb").read()
        secs = secs_of(p)
        exec_ranges = [(a, a + s) for n, a, o, s, fl in secs if "X" in fl]
        def in_exec(va):
            return any(lo <= va < hi for lo, hi in exec_ranges)
        cnt = 0
        for i in range(0, len(data) - 3, 4):
            w = struct.unpack_from("<I", data, i)[0]
            if (w & 0xFFFFFFF0) in (0xE12FFF30, 0xE12FFF10):
                cnt += 1
        bx_total += cnt
        reloc = {}
        for n, a, o, s, fl in secs:
            if n == ".rel.dyn" and s >= 8:
                for i in range(0, s - 7, 8):
                    off, info = struct.unpack_from("<II", data, o + i)
                    fo = None
                    for n2, a2, o2, s2, f2 in secs:
                        if a2 <= off < a2 + s2:
                            fo = o2 + (off - a2)
                            break
                    if fo is None or fo + 4 > len(data):
                        continue
                    val = struct.unpack_from("<I", data, fo)[0]
                    if val:
                        reloc[off] = val
        if not reloc:
            summary.append((rel, 0, 0, cnt))
            continue
        lookup_fn, lookup_any = syms_of(p)
        tables, cur = [], []
        for off in sorted(reloc):
            add = reloc[off]
            if in_exec(add):
                if cur and off == cur[-1][0] + 4:
                    cur.append((off, add))
                else:
                    if len(cur) >= 3:
                        tables.append(cur)
                    cur = [(off, add)]
            else:
                if len(cur) >= 3:
                    tables.append(cur)
                cur = []
        if len(cur) >= 3:
            tables.append(cur)
        for t in tables:
            base = t[0][0]
            kind, tname = "fptr-table", ""
            for probe in (base, base - 4, base - 8):
                nm, dl = lookup_any(probe)
                if nm.startswith("_ZTV") and dl == 0:
                    kind, tname = "vtable", nm
                    break
            for idx, (off, add) in enumerate(t):
                tname2, tdelta = lookup_fn(add)
                rows.append((rel, base, kind, tname, idx, add, tname2, tdelta))
        summary.append((rel, len(tables), sum(len(t) for t in tables), cnt))

with gzip.open(os.path.join(OUTDIR, "indirect-calls.tsv.gz"), "wt", encoding="utf-8") as g:
    g.write("file\ttable_va\tkind\ttable_symbol\tindex\ttarget_va\ttarget_symbol\toffset\n")
    for r in rows:
        g.write(f"{r[0]}\t0x{r[1]:08x}\t{r[2]}\t{r[3]}\t{r[4]}\t0x{r[5]:08x}\t{r[6]}\t{r[7]}\n")

vt = sum(1 for r in rows if r[2] == "vtable")
with open(os.path.join(OUTDIR, "indirect-summary.md"), "w", encoding="utf-8") as f:
    f.write("# Indirect calls / function-pointer tables\n\n")
    f.write(f"- ELFs scanned: **{len(summary)}**\n")
    f.write(f"- relocated pointer tables: **{sum(s[1] for s in summary)}** "
            f"({len(rows)} entries; **{vt}** vtable entries)\n")
    f.write(f"- register-indirect call sites (blx/bx reg): **{bx_total}**\n\n")
    f.write("A `blx rN` site cannot be resolved statically without dataflow; the\n")
    f.write("pointer tables give the actual dispatch targets for vtables and\n")
    f.write("function-pointer structs.\n\n")
    f.write("## Files with the most indirect dispatch\n\n| file | tables | entries | blx/bx |\n|---|---|---|---|\n")
    for rel, t, e, c in sorted(summary, key=lambda x: -x[2])[:25]:
        f.write(f"| `{rel}` | {t} | {e} | {c} |\n")

print("rows:", len(rows), "tables:", sum(s[1] for s in summary), "vtable entries:", vt, "bx:", bx_total)
