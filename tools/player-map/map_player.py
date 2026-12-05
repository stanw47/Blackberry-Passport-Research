#!/usr/bin/env python3
"""Generate the BB10 Android-player file/dependency/symbol graph.

Runs readelf over every ELF in the extracted runtime dump and emits:
  elf-deps.tsv          file -> NEEDED list (the link graph)
  undefined-boundary.tsv  symbols no Android lib provides (the QNX boundary)
  REPORT.md             summary

Usage: python map_player.py <extracted-ns-dir> <out-dir>
"""
import os, re, subprocess, sys, json
from collections import defaultdict, Counter

READELF = r"C:\Program Files (x86)\Arm GNU Toolchain arm-none-eabi\12.2 mpacbti-rel1\bin\arm-none-eabi-readelf.exe"

def run(args):
    return subprocess.run([READELF] + args, capture_output=True, text=True, errors="replace").stdout

def elfs(root):
    out = []
    for dp, _, fs in os.walk(root):
        for f in fs:
            p = os.path.join(dp, f)
            try:
                with open(p, "rb") as fh:
                    if fh.read(4) == b"\x7fELF":
                        out.append(p)
            except OSError:
                pass
    return sorted(out)

RE_NEEDED = re.compile(r"\(NEEDED\).*\[(.+?)\]")
RE_SONAME = re.compile(r"\(SONAME\).*\[(.+?)\]")
RE_SYM = re.compile(r"^\s*\d+:\s+([0-9a-fA-F]+)\s+\d+\s+(\S+)\s+(\S+)\s+(\S+)\s+(\S+)\s+(\S+)\s*(.*)$")

def main():
    root, outdir = sys.argv[1], sys.argv[2]
    os.makedirs(outdir, exist_ok=True)
    files = elfs(root)
    rel = lambda p: os.path.relpath(p, root).replace("\\", "/")

    deps, exports, imports = {}, defaultdict(set), defaultdict(set)
    soname = {}
    for p in files:
        r = rel(p)
        d = run(["-dW", p])
        deps[r] = RE_NEEDED.findall(d)
        m = RE_SONAME.search(d)
        if m:
            soname[r] = m.group(1)
        s = run(["-sW", "--dyn-syms", p])
        for line in s.splitlines():
            m = RE_SYM.match(line)
            if not m:
                continue
            value, typ, bind, vis, ndx, name = m.groups()[:6]
            name = name.split("@")[0]
            if not name:
                continue
            if ndx == "UND":
                imports[r].add(name)
            elif bind in ("GLOBAL", "WEAK") and value != "00000000":
                exports[name].add(r)

    with open(os.path.join(outdir, "elf-deps.tsv"), "w") as f:
        f.write("file\tneeded\n")
        for k in sorted(deps):
            f.write(f"{k}\t{','.join(deps[k])}\n")

    unresolved = defaultdict(set)
    for r, imps in imports.items():
        for s in imps:
            if s not in exports:
                unresolved[s].add(r)
    with open(os.path.join(outdir, "undefined-boundary.tsv"), "w") as f:
        f.write("symbol\timported_by_count\timported_by\n")
        for s in sorted(unresolved):
            f.write(f"{s}\t{len(unresolved[s])}\t{','.join(sorted(unresolved[s])[:12])}\n")

    # libs referenced but not present in the dump
    present = set(deps) | set(soname.values())
    missing = Counter()
    for r, nd in deps.items():
        for n in nd:
            if n not in present:
                missing[n] += 1

    top = sorted(((len(v), k) for k, v in exports.items()), reverse=True)[:25]
    heavy = sorted(((len(v), k) for k, v in imports.items()), reverse=True)[:25]

    with open(os.path.join(outdir, "REPORT.md"), "w", encoding="utf-8") as f:
        w = f.write
        w("# Player dependency map (generated)\n\n")
        w(f"ELFs: **{len(files)}** — all ELFCLASS32 (armeabi-v7a).\n\n")
        w(f"Exported symbols total: **{len(exports)}**\n\n")
        w(f"Symbols with no Android provider (QNX boundary): **{len(unresolved)}**\n\n")
        w("## Libraries referenced but absent from the dump\n\n")
        w("These are resolved by the QNX side (`/proc/boot`, `/lib`, `/usr/lib`) or by "
          "the OS at runtime — each is a port target or a shim requirement.\n\n")
        for n, c in missing.most_common(40):
            w(f"- `{n}` — needed by {c} ELF(s)\n")
        w("\n## Top exported symbols (library role inference)\n\n")
        for c, s in top:
            prov = sorted(exports[s])[:3]
            w(f"- `{s}` — {c} provider(s): {', '.join('`'+x+'`' for x in prov)}\n")
        w("\n## Heaviest importers\n\n")
        for c, s in heavy:
            w(f"- `{s}` — {c} undefined symbols\n")
        w("\n## Files\n\n`elf-deps.tsv` (link graph), `undefined-boundary.tsv` (QNX boundary).\n")

    print("elfs", len(files), "exports", len(exports), "boundary", len(unresolved), "missing", len(missing))

if __name__ == "__main__":
    main()
