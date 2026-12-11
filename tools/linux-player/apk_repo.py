#!/usr/bin/env python3
"""Build a local Alpine riscv64 APK repository for the Passport Linux player.

Downloads the Alpine APKINDEX for main/community, resolves a requested package
set and its dependencies, downloads the .apk files, and writes catalog.json for
the Tk installer UI.  No guest network is required: the resulting directory is
copied to the 9P share and used with `apk add --repository ...`.

Usage:
  python apk_repo.py --alpine 3.20 --arch riscv64 \
      --packages xorg-server xf86-video-fbdev xterm twm tcl tk \
      --out C:\\bb\\src\\linux-player\\apk-repo
"""
import argparse
import gzip
import io
import json
import os
import re
import sys
import tarfile
import urllib.request

BASE = "https://dl-cdn.alpinelinux.org/alpine/v{alpine}/{repo}/{arch}/"

def fetch(url, dest=None):
    print("fetch", url, file=sys.stderr)
    with urllib.request.urlopen(url, timeout=60) as r:
        data = r.read()
    if dest:
        with open(dest, "wb") as f:
            f.write(data)
    return data

def parse_index(data):
    """Return list of package records from an APKINDEX.tar.gz."""
    recs = []
    with tarfile.open(fileobj=io.BytesIO(data), mode="r:gz") as tf:
        member = next((m for m in tf.getmembers() if m.name == "APKINDEX"), None)
        if not member:
            raise RuntimeError("APKINDEX not found")
        text = tf.extractfile(member).read().decode("utf-8", "replace")
    for block in text.split("\n\n"):
        rec = {}
        for line in block.splitlines():
            if len(line) >= 2 and line[1] == ":":
                rec.setdefault(line[0], []).append(line[2:])
        if rec.get("P") and rec.get("V"):
            rec["P"] = rec["P"][0]
            rec["V"] = rec["V"][0]
            rec["D"] = " ".join(rec.get("D", [])).split()
            rec["p"] = " ".join(rec.get("p", [])).split()
            rec["S"] = int(rec.get("S", ["0"])[0])
            rec["I"] = int(rec.get("I", ["0"])[0])
            rec["T"] = (rec.get("T") or [""])[0]
            rec["F"] = (rec.get("F") or [""])[0]
            recs.append(rec)
    return recs

def ver_key(v):
    # Good enough for the stable branch: numeric components, then -rN.
    m = re.match(r"(\d+)\.(\d+)\.(\d+)(?:-r(\d+))?", v)
    if m:
        return tuple(int(x or 0) for x in m.groups())
    return (0, 0, 0, 0)

def dep_name(tok):
    if tok.startswith("!"):
        return None
    end = len(tok)
    for sep in ("=", ">", "<", "~"):
        i = tok.find(sep)
        if 0 <= i < end:
            end = i
    return tok[:end]

def resolve(packages, wanted):
    by_name = {}
    for p in packages:
        cur = by_name.get(p["P"])
        if cur is None or ver_key(p["V"]) > ver_key(cur["V"]):
            by_name[p["P"]] = p
    provides = {}
    for p in by_name.values():
        for pr in p["p"]:
            base = dep_name(pr)
            if base:
                provides.setdefault(base, []).append(p)
    chosen = {}
    visiting = set()

    def pick(tok):
        name = dep_name(tok)
        if not name:
            return None
        if name in by_name:
            return by_name[name]
        cands = provides.get(name)
        if cands:
            return sorted(cands, key=lambda p: (-int((p.get("k") or ["0"])[0] or 0),
                                                p["P"]))[0]
        return None

    def add(name):
        if name in chosen or name in visiting:
            return
        visiting.add(name)
        p = by_name.get(name)
        if p is None:
            cands = provides.get(name)
            if cands:
                p = sorted(cands, key=lambda q: (-int((q.get("k") or ["0"])[0] or 0),
                                                 q["P"]))[0]
        if p is None:
            print("WARNING: no provider for", name, file=sys.stderr)
            visiting.discard(name)
            return
        chosen[p["P"]] = p
        for d in p["D"]:
            n = dep_name(d)
            if n and not n.startswith(("so:", "cmd:", "pc:")):
                add(n)
            elif n:
                q = pick(d)
                if q:
                    add(q["P"])
        visiting.discard(name)

    for w in wanted:
        add(w)
    return chosen

def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--alpine", default="3.20")
    ap.add_argument("--arch", default="riscv64")
    ap.add_argument("--packages", nargs="+", required=True)
    ap.add_argument("--out", required=True)
    ap.add_argument("--list-only", action="store_true")
    args = ap.parse_args()

    os.makedirs(args.out, exist_ok=True)
    cache = os.path.join(args.out, "index-cache")
    os.makedirs(cache, exist_ok=True)
    all_pkgs = []
    for repo in ("main", "community"):
        url = BASE.format(alpine=args.alpine, repo=repo, arch=args.arch) + "APKINDEX.tar.gz"
        dest = os.path.join(cache, f"{repo}-APKINDEX.tar.gz")
        if not os.path.exists(dest):
            fetch(url, dest)
        recs = parse_index(open(dest, "rb").read())
        for r in recs:
            r["_repo"] = repo
        all_pkgs.extend(recs)

    chosen = resolve(all_pkgs, args.packages)
    rows = sorted(chosen.values(), key=lambda p: p["P"])
    total = sum(p["S"] for p in rows)
    installed = sum(p["I"] for p in rows)
    print(f"packages={len(rows)} download={total/1048576:.1f} MiB installed={installed/1048576:.1f} MiB")
    for p in rows:
        print(f"  {p['P']:32} {p['V']:24} {p['S']/1024:8.0f} KiB  {p['T'][:60]}")

    if not args.list_only:
        for p in rows:
            fname = p["F"] or f"{p['P']}-{p['V']}.apk"
            url = BASE.format(alpine=args.alpine, repo=p["_repo"], arch=args.arch) + fname
            dest = os.path.join(args.out, fname)
            if not os.path.exists(dest) or os.path.getsize(dest) != p["S"]:
                data = fetch(url)
                with open(dest, "wb") as f:
                    f.write(data)
        catalog = {
            "alpine": args.alpine,
            "arch": args.arch,
            "packages": [
                {
                    "name": p["P"],
                    "version": p["V"],
                    "description": p["T"],
                    "size": p["S"],
                    "installed": p["I"],
                    "repo": p["_repo"],
                    "file": p["F"] or f"{p['P']}-{p['V']}.apk",
                }
                for p in rows
            ],
        }
        with open(os.path.join(args.out, "catalog.json"), "w") as f:
            json.dump(catalog, f, indent=2)
        print("wrote", os.path.join(args.out, "catalog.json"))

if __name__ == "__main__":
    main()
