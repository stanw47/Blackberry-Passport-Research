#!/usr/bin/env python3
"""Generate the Passport Linux Store catalog from the real Alpine indexes.

The catalog is curated (so every entry is known to work on Xorg/fbdev), but
all metadata, versions, sizes and dependency closures come from the actual
Alpine 3.20 riscv64 APKINDEX.  The generated apps.tcl is sourced by the Tk
Store UI; store-catalog.json is kept for the future native Store.

Usage:
  python build_catalog.py --repo C:\\bb\\src\\linux-player\\apk-repo \
      --out C:\\bb\\src\\linux-player\\apk-repo
"""
import argparse
import json
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import apk_repo

# (display name, package, category, launch command, optional description)
APPS = [
    # Desktop / utilities
    ("X Terminal", "xterm", "Desktop", "xterm -fa Monospace -fs 12", ""),
    ("X Clock", "xclock", "Desktop", "xclock -digital", ""),
    ("X Calculator", "xcalc", "Desktop", "xcalc", ""),
    ("X Eyes", "xeyes", "Desktop", "xeyes", ""),
    ("X Font Selector", "xfontsel", "Desktop", "xfontsel", ""),
    ("X Message", "xmessage", "Desktop", "xmessage Hello-from-Alpine", ""),
    ("PCMan File Manager", "pcmanfm", "Desktop", "pcmanfm", ""),
    ("Mousepad", "mousepad", "Desktop", "mousepad", ""),
    ("Galculator", "galculator", "Desktop", "galculator", ""),
    ("Xarchiver", "xarchiver", "Desktop", "xarchiver", ""),
    ("Geany IDE", "geany", "Development", "geany", ""),
    ("GParted", "gparted", "System", "gparted", ""),
    ("htop", "htop", "System", "run-console.sh htop", ""),
    ("Midnight Commander", "mc", "System", "run-console.sh mc", ""),
    ("tmux", "tmux", "System", "run-console.sh tmux", ""),
    ("Vim", "vim", "Development", "run-console.sh vim", ""),
    ("nano", "nano", "Development", "run-console.sh nano", ""),

    # Internet
    ("Dillo Browser", "dillo", "Internet", "dillo", ""),
    ("Epiphany Browser", "epiphany", "Internet", "epiphany", ""),
    ("Claws Mail", "claws-mail", "Internet", "claws-mail", ""),
    ("Transmission", "transmission-gtk", "Internet", "transmission-gtk", ""),
    ("Remmina", "remmina", "Internet", "remmina", ""),
    ("TigerVNC Viewer", "tigervnc", "Internet", "vncviewer", ""),
    ("x11vnc Server", "x11vnc", "Internet", "run-console.sh x11vnc -display :0 -forever", ""),
    ("whois", "whois", "Internet", "run-console.sh whois", ""),
    ("mtr", "mtr", "Internet", "run-console.sh mtr", ""),

    # Office
    ("AbiWord", "abiword", "Office", "abiword", ""),
    ("Gnumeric", "gnumeric", "Office", "gnumeric", ""),
    ("LibreOffice Writer", "libreoffice-writer", "Office", "libreoffice --writer", ""),
    ("LibreOffice Calc", "libreoffice-calc", "Office", "libreoffice --calc", ""),
    ("Osmo PIM", "osmo", "Office", "osmo", ""),

    # Graphics
    ("GIMP", "gimp", "Graphics", "gimp", ""),
    ("Inkscape", "inkscape", "Graphics", "inkscape", ""),
    ("GPicView", "gpicview", "Graphics", "gpicview", ""),
    ("Xpdf", "xpdf", "Graphics", "xpdf", ""),
    ("Evince", "evince", "Graphics", "evince", ""),

    # Media
    ("MPV", "mpv", "Media", "mpv", ""),
    ("Audacious", "audacious", "Media", "audacious", ""),

    # Security
    ("Nmap", "nmap", "Security", "run-console.sh nmap", ""),
    ("tcpdump", "tcpdump", "Security", "run-console.sh tcpdump", ""),
    ("tshark", "tshark", "Security", "run-console.sh tshark", ""),
    ("Wireshark", "wireshark", "Security", "wireshark", ""),
    ("Aircrack-ng", "aircrack-ng", "Security", "run-console.sh aircrack-ng", ""),
    ("Hydra", "hydra", "Security", "run-console.sh hydra", ""),
    ("John the Ripper", "john", "Security", "run-console.sh john", ""),
    ("Nikto", "nikto", "Security", "run-console.sh nikto", ""),
    ("arp-scan", "arp-scan", "Security", "run-console.sh arp-scan", ""),
    ("masscan", "masscan", "Security", "run-console.sh masscan", ""),

    # Development
    ("GCC", "gcc", "Development", "run-console.sh gcc --version", ""),
    ("Python 3", "python3", "Development", "run-console.sh python3", ""),
    ("Git", "git", "Development", "run-console.sh sh", ""),
]

CATEGORIES = ["All", "Desktop", "Internet", "Office", "Graphics",
              "Media", "Security", "Development", "System"]


def tq(s):
    """Tcl double-quoted word with all substitutions escaped."""
    return '"' + (s.replace("\\", "\\\\").replace('"', '\\"')
                  .replace("$", "\\$").replace("[", "\\[")
                  .replace("]", "\\]").replace("\n", " ")) + '"'


def fmt(n):
    if n >= 1048576:
        return "%.1f MiB" % (n / 1048576.0)
    return "%.0f KiB" % (n / 1024.0)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--repo", required=True)
    ap.add_argument("--out", required=True)
    ap.add_argument("--alpine", default="3.20")
    ap.add_argument("--arch", default="riscv64")
    ap.add_argument("--allow-missing", action="store_true")
    args = ap.parse_args()

    cache = os.path.join(args.repo, "index-cache")
    allp = []
    for repo in ("main", "community"):
        path = os.path.join(cache, "%s-APKINDEX.tar.gz" % repo)
        recs = apk_repo.parse_index(open(path, "rb").read())
        for r in recs:
            r["_repo"] = repo
        allp.extend(recs)

    entries = []
    missing = []
    union = {}
    for name, pkg, cat, cmd, desc in APPS:
        closure = apk_repo.resolve(allp, [pkg])
        if pkg not in closure:
            missing.append(pkg)
            continue
        files = []
        absent = []
        for p in closure.values():
            fname = p["F"] or ("%s-%s.apk" % (p["P"], p["V"]))
            if not os.path.isfile(os.path.join(args.repo, fname)):
                absent.append(fname)
            files.append((p["P"], fname))
            union[p["P"]] = p
        if absent:
            missing.append("%s (%d files)" % (pkg, len(absent)))
            if not args.allow_missing:
                continue
        top = closure[pkg]
        topfile = top["F"] or ("%s-%s.apk" % (top["P"], top["V"]))
        deps = [f for (n, f) in files if n != pkg]
        dlsize = sum(p["S"] for p in closure.values())
        instsize = sum(p["I"] for p in closure.values())
        entries.append({
            "name": name,
            "pkg": pkg,
            "category": cat,
            "cmd": cmd.replace("run-console.sh ", "/mnt/run-console.sh "),
            "desc": desc or top["T"],
            "version": top["V"],
            "file": topfile,
            "deps": deps,
            "download": dlsize,
            "installed": instsize,
        })

    entries.sort(key=lambda e: (CATEGORIES.index(e["category"]), e["name"].lower()))

    lines = ["# Generated by build_catalog.py from the real Alpine 3.20 riscv64 index.",
             "# %d curated apps, %d staged packages." % (len(entries), len(union)),
             "set apps [list \\"]
    for e in entries:
        deps = " ".join(tq(d) for d in e["deps"])
        lines.append("    [list name %s pkg %s category %s cmd %s desc %s "
                     "version %s file %s size %s installed %s deps [list %s]] \\"
                     % (tq(e["name"]), tq(e["pkg"]), tq(e["category"]),
                        tq(e["cmd"]), tq(e["desc"]), tq(e["version"]),
                        tq(e["file"]), tq(fmt(e["download"])),
                        tq(fmt(e["installed"])), deps))
    lines.append("]")
    lines.append("set staged_packages %d" % len(union))
    lines.append("set categories {%s}" % " ".join(CATEGORIES))
    with open(os.path.join(args.out, "apps.tcl"), "w", newline="\n") as f:
        f.write("\n".join(lines) + "\n")

    catalog = {
        "alpine": args.alpine,
        "arch": args.arch,
        "generated": True,
        "staged_packages": len(union),
        "apps": entries,
    }
    with open(os.path.join(args.out, "store-catalog.json"), "w") as f:
        json.dump(catalog, f, indent=2)

    total_dl = sum(p["S"] for p in union.values())
    total_inst = sum(p["I"] for p in union.values())
    print("apps=%d packages=%d dl=%.1f MiB installed=%.1f MiB"
          % (len(entries), len(union), total_dl / 1048576.0,
             total_inst / 1048576.0))
    for e in entries:
        print("  %-22s %-26s %8s  %s"
              % (e["name"], e["pkg"], fmt(e["download"]), e["category"]))
    if missing:
        print("MISSING:", ", ".join(missing), file=sys.stderr)
        return 2
    return 0


if __name__ == "__main__":
    sys.exit(main())
