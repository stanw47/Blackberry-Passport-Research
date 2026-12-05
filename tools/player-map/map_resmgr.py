#!/usr/bin/env python3
"""Inventory android_resmgr / shrimp: imports, paths, PPS objects, sockets."""
import os, re, sys, subprocess
from collections import Counter

READELF = r"C:\Program Files (x86)\Arm GNU Toolchain arm-none-eabi\12.2 mpacbti-rel1\bin\arm-none-eabi-readelf.exe"
OUT = sys.argv[1]

TARGETS = {
    "android_resmgr": sys.argv[2],
    "shrimp": sys.argv[3],
}

INTEREST = [
    (re.compile(rb"/dev/[A-Za-z0-9_./-]+"), "dev"),
    (re.compile(rb"/pps/[A-Za-z0-9_./-]+"), "pps"),
    (re.compile(rb"/data/A-Za-z0-9_./-]*"), "path"),
    (re.compile(rb"/accounts/[A-Za-z0-9_./-]+"), "path"),
    (re.compile(rb"/system/[A-Za-z0-9_./-]+"), "path"),
    (re.compile(rb"/proc/[A-Za-z0-9_./-]+"), "path"),
    (re.compile(rb"/var/[A-Za-z0-9_./-]+"), "path"),
    (re.compile(rb"android:[A-Za-z0-9_./-]+"), "socket"),
]

def imports(path):
    out = subprocess.run([READELF, "-sW", path], capture_output=True, text=True, errors="replace").stdout
    und = []
    for line in out.splitlines():
        m = re.match(r"\s*\d+:\s+[0-9a-f]+\s+\d+\s+\S+\s+\S+\s+\S+\s+UND\s+(\S+)", line)
        if m:
            und.append(m.group(1))
    return sorted(set(und))

lines = ["# android_resmgr / shrimp — internals", ""]
for name, path in TARGETS.items():
    data = open(path, "rb").read()
    imps = imports(path)
    lines.append(f"## `{name}`")
    lines.append("")
    lines.append(f"- size: {len(data):,} B")
    lines.append(f"- imported symbols: {len(imps)}")
    key = [s for s in imps if re.match(r"(resmgr|dispatch|thread_pool|pps_|mmap|shm|devctl|Msg|Channel|iofunc|iomsg|pathmgr|procmgr|mmap_device|sync)", s)]
    lines.append(f"- QNX/resmgr API imports: {', '.join('`'+s+'`' for s in key[:40])}")
    found = {}
    for rx, cat in INTEREST:
        for m in rx.finditer(data):
            found.setdefault(cat, set()).add(m.group().decode("ascii", "replace"))
    lines.append("")
    for cat in ("dev", "pps", "path", "socket"):
        vals = sorted(found.get(cat, []))
        if vals:
            lines.append(f"### {cat}")
            lines.append("")
            for v in vals[:60]:
                lines.append(f"- `{v}`")
            lines.append("")
    lines.append("")

with open(OUT, "w", encoding="utf-8") as f:
    f.write("\n".join(lines))
print("wrote", OUT)
for name, path in TARGETS.items():
    data = open(path, "rb").read()
    d = sorted(set(m.group().decode() for m in re.finditer(rb"/dev/[A-Za-z0-9_./-]+", data)))
    p = sorted(set(m.group().decode() for m in re.finditer(rb"/pps/[A-Za-z0-9_./-]+", data)))
    print(f"{name}: dev={len(d)} pps={len(p)}")
    print("  dev:", d[:8])
    print("  pps:", p[:8])
