#!/usr/bin/env python3
"""Extend callgraph.tssv with the large binaries that were skipped."""
import os, re, sys, subprocess
from collections import Counter

OBJDUMP = r"C:\Program Files (x86)\Arm GNU Toolchain arm-none-eabi\12.2 mpacbti-rel1\bin\arm-none-eabi-objdump.exe"
ROOT, OUT = sys.argv[1], sys.argv[2]
TARGETS = ["libLLVM.so", "libwebcore.so", "libskia.so", "libchromium_net.so"]

RE_FUNC = re.compile(r"^([0-9a-f]{8}) <(.+)>:$")
RE_CALL = re.compile(r"^\s*[0-9a-f]+:\s+[0-9a-f ]+\s+(bl|blx|b|bx)\s+[0-9a-f]+ <([^>]+)>")

edges = []
for name in TARGETS:
    p = None
    for dp, _, fs in os.walk(ROOT):
        if name in fs:
            p = os.path.join(dp, name)
            break
    if not p:
        print("missing", name)
        continue
    rel = os.path.relpath(p, ROOT).replace("\\", "/")
    print("disassembling", name, os.path.getsize(p))
    out = subprocess.run([OBJDUMP, "-d", p], capture_output=True, text=True, errors="replace").stdout
    cur = None
    n0 = len(edges)
    for line in out.splitlines():
        m = RE_FUNC.match(line)
        if m:
            cur = m.group(2)
            continue
        if cur:
            c = RE_CALL.match(line)
            if c:
                edges.append((rel, cur, c.group(2), c.group(1)))
    print("  edges:", len(edges) - n0)

with open(os.path.join(OUT, "callgraph-large.tsv"), "w", encoding="utf-8") as fh:
    fh.write("file\tcaller\tcallee\tinsn\n")
    for e in edges:
        fh.write("\t".join(e) + "\n")
print("total large edges:", len(edges))
print("top:", Counter(e[2] for e in edges).most_common(10))
