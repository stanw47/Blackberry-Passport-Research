#!/usr/bin/env python3
"""Attribute JNI natives to Java classes by joining method names with the dex class table."""
import gzip, csv, sys, os
from collections import defaultdict

methods_gz = sys.argv[1]
jni_tsv = sys.argv[2]
out = sys.argv[3]

name2classes = defaultdict(set)
with gzip.open(methods_gz, "rt", encoding="utf-8", errors="replace") as f:
    r = csv.reader(f, delimiter="\t")
    next(r, None)
    for row in r:
        if len(row) < 3:
            continue
        src, cls, meth = row[0], row[1], row[2]
        name2classes[meth].add(cls.lstrip("L").rstrip(";").replace("/", "."))

rows = []
with open(jni_tsv, encoding="utf-8") as f:
    r = csv.reader(f, delimiter="\t")
    next(r, None)
    for row in r:
        if len(row) < 3:
            continue
        name, sig, fn = row
        cands = sorted(name2classes.get(name, []))
        rows.append((name, sig, fn, cands))

uniq = sum(1 for r in rows if r[3])
with open(out, "w", encoding="utf-8") as f:
    f.write("name\tsignature\tfn_va\tcandidate_classes\n")
    for name, sig, fn, cands in rows:
        f.write(f"{name}\t{sig}\t{fn}\t{','.join(cands[:6])}\n")
print("natives:", len(rows), "with class candidates:", uniq)
for r in rows[:12]:
    print(f"  {r[0]:<28} -> {', '.join(r[3][:3]) or '(none)'}")
