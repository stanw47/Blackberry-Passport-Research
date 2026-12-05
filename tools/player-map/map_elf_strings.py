#!/usr/bin/env python3
"""Complete per-ELF string tables (not a filtered subset).

Emits elf-strings.tsv.gz: file<TAB>string, unique per file, printable runs >= 4.
"""
import gzip
import os
import re
import sys

ROOT, OUT = sys.argv[1], sys.argv[2]
PRINT = re.compile(rb"[ -~]{4,}")

n_files = n_strings = 0
with gzip.open(OUT, "wt", encoding="utf-8", errors="replace") as fh:
    fh.write("file\tstring\n")
    for dirpath, _, files in os.walk(ROOT):
        for name in sorted(files):
            path = os.path.join(dirpath, name)
            try:
                with open(path, "rb") as f:
                    if f.read(4) != b"\x7fELF":
                        continue
            except OSError:
                continue
            rel = os.path.relpath(path, ROOT).replace("\\", "/")
            data = open(path, "rb").read()
            seen = set()
            for m in PRINT.finditer(data):
                s = m.group().decode("ascii", "replace")
                if len(s) > 300:
                    s = s[:300]
                if s in seen:
                    continue
                seen.add(s)
                fh.write(f"{rel}\t{s}\n")
            n_files += 1
            n_strings += len(seen)

print(f"files={n_files} unique_strings={n_strings}")
