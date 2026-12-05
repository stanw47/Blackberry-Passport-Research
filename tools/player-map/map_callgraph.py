#!/usr/bin/env python3
"""Build a function-level call graph from objdump output (ARM/Thumb handled by objdump)."""
import os, re, sys, subprocess
from collections import Counter

OBJDUMP = r"C:\Program Files (x86)\Arm GNU Toolchain arm-none-eabi\12.2 mpacbti-rel1\bin\arm-none-eabi-objdump.exe"
ROOT, OUT = sys.argv[1], sys.argv[2]
MAXSIZE = int(sys.argv[3]) if len(sys.argv) > 3 else 2_000_000

RE_FUNC = re.compile(r"^([0-9a-f]{8}) <(.+)>:$")
RE_CALL = re.compile(r"^\s*[0-9a-f]+:\s+[0-9a-f ]+\s+(bl|blx|b|bx)\s+[0-9a-f]+ <([^>]+)>")

edges = []
files = 0
skipped = []
for dp, _, fs in os.walk(ROOT):
    for f in sorted(fs):
        p = os.path.join(dp, f)
        try:
            if open(p, "rb").read(4) != b"\x7fELF":
                continue
            sz = os.path.getsize(p)
        except OSError:
            continue
        if sz > MAXSIZE:
            skipped.append((p, sz))
            continue
        rel = os.path.relpath(p, ROOT).replace("\\", "/")
        try:
            out = subprocess.run([OBJDUMP, "-d", p], capture_output=True, text=True, errors="replace").stdout
        except Exception:
            continue
        cur = None
        for line in out.splitlines():
            m = RE_FUNC.match(line)
            if m:
                cur = m.group(2)
                continue
            if cur:
                c = RE_CALL.match(line)
                if c:
                    edges.append((rel, cur, c.group(2), c.group(1)))
        files += 1

with open(os.path.join(OUT, "callgraph.tsv"), "w", encoding="utf-8") as fh:
    fh.write("file\tcaller\tcallee\tinsn\n")
    for e in edges:
        fh.write("\t".join(e) + "\n")

# aggregate: most-called symbols across the whole runtime
callee = Counter(e[2] for e in edges)
with open(os.path.join(OUT, "callgraph-hubs.md"), "w", encoding="utf-8") as fh:
    fh.write("# Most-called symbols across the runtime (from callgraph.tsv)\n\n")
    fh.write(f"files disassembled: **{files}**, edges: **{len(edges)}**, "
             f"skipped (> {MAXSIZE} B): **{len(skipped)}**\n\n")
    for sym, n in callee.most_common(60):
        fh.write(f"- `{sym}` — {n}\n")
    if skipped:
        fh.write("\n## Skipped (large binaries)\n\n")
        for p, s in skipped:
            fh.write(f"- `{os.path.relpath(p, ROOT)}` ({s} B)\n")

print("files:", files, "edges:", len(edges), "skipped:", len(skipped))
print("top:", callee.most_common(10))
