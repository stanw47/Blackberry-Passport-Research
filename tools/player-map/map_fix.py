#!/usr/bin/env python3
"""Fix-ups: APK package ids (binary XML), broader string surface, external aggregation."""
import os, re, sys, zipfile, io
from collections import Counter, defaultdict

ROOT, OUT = sys.argv[1], sys.argv[2]

# ---------- APK packages ----------
rows = []
for dp, _, fs in os.walk(ROOT):
    for f in fs:
        if not f.endswith(".apk"):
            continue
        p = os.path.join(dp, f)
        rel = os.path.relpath(p, ROOT).replace("\\", "/")
        pkg = ""
        try:
            with zipfile.ZipFile(p) as z:
                if "AndroidManifest.xml" in z.namelist():
                    raw = z.read("AndroidManifest.xml")
                    txt = raw.decode("utf-16-le", "ignore")
                    cands = re.findall(r"[a-zA-Z][a-zA-Z0-9_]*(?:\.[a-zA-Z][a-zA-Z0-9_]*){2,}", txt)
                    for c in cands:
                        if c.startswith(("com.", "org.", "net.", "io.", "me.", "app.", "de.", "fr.", "uk.")) and not c.startswith(("com.android.", "com.google.")):
                            pkg = c
                            break
                    if not pkg and cands:
                        pkg = cands[0]
        except Exception as e:
            pkg = "ERR:" + str(e)[:40]
        rows.append((rel, pkg))
with open(os.path.join(OUT, "apk-packages.tsv"), "w", encoding="utf-8") as f:
    f.write("file\tpackage\n")
    for rel, pkg in sorted(rows):
        f.write(f"{rel}\t{pkg}\n")
print("apks:", len(rows), "named:", sum(1 for _, p in rows if p and not p.startswith("ERR")))

# ---------- broader string surface ----------
PAT = [
    (re.compile(r"/pps/[A-Za-z0-9_./-]+"), "pps"),
    (re.compile(r"/dev/[A-Za-z0-9_./-]+"), "dev"),
    (re.compile(r"/accounts/[A-Za-z0-9_./-]+"), "path"),
    (re.compile(r"/apps/[A-Za-z0-9_./-]+"), "path"),
    (re.compile(r"/system/[A-Za-z0-9_./-]+"), "path"),
    (re.compile(r"/data/[A-Za-z0-9_./-]+"), "path"),
    (re.compile(r"/base/[A-Za-z0-9_./-]+"), "path"),
    (re.compile(r"/var/[A-Za-z0-9_./-]+"), "path"),
    (re.compile(r"android\.intent\.action\.[A-Z_]+"), "intent"),
    (re.compile(r"content://[A-Za-z0-9_./-]+"), "uri"),
    (re.compile(r"persist\.[A-Za-z0-9_.]+"), "prop"),
    (re.compile(r"\bro\.[a-z0-9_.]+"), "prop"),
    (re.compile(r"\bsys\.[a-z0-9_.]+"), "prop"),
]
out = open(os.path.join(OUT, "strings-surface.tsv"), "w", encoding="utf-8")
out.write("file\tkind\tstring\n")
seen = set()
n = 0
for dp, _, fs in os.walk(ROOT):
    for f in fs:
        p = os.path.join(dp, f)
        try:
            head = open(p, "rb").read(4)
        except OSError:
            continue
        if head != b"\x7fELF":
            continue
        rel = os.path.relpath(p, ROOT).replace("\\", "/")
        data = open(p, "rb").read()
        for m in re.finditer(rb"[ -~]{5,}", data):
            s = m.group().decode("ascii", "replace")
            for rx, cat in PAT:
                for hit in rx.findall(s):
                    key = (cat, hit)
                    if key in seen:
                        continue
                    seen.add(key)
                    out.write(f"{rel}\t{cat}\t{hit}\n")
                    n += 1
out.close()
print("surface strings:", n)

# ---------- aggregate ----------
agg = defaultdict(set)
for line in open(os.path.join(OUT, "strings-surface.tsv"), encoding="utf-8"):
    if line.startswith("file\t"):
        continue
    _, cat, s = line.rstrip("\n").split("\t", 2)
    agg[cat].add(s)
with open(os.path.join(OUT, "external-surface.md"), "w", encoding="utf-8") as f:
    f.write("# External surface referenced by the runtime binaries\n\n")
    f.write("Every path/PPS object/property/intent the Android userland strings reference.\n\n")
    for cat in ("dev", "pps", "prop", "intent", "uri", "path"):
        vals = sorted(agg.get(cat, []))
        f.write(f"## {cat} ({len(vals)})\n\n")
        for v in vals[:400]:
            f.write(f"- `{v}`\n")
        if len(vals) > 400:
            f.write(f"- … {len(vals)-400} more in strings-surface.tsv\n")
        f.write("\n")
print("aggregate written")
