#!/usr/bin/env python3
"""Build one visible BB10 launcher BAR per installed Linux app.

Reads store-catalog.json, writes a per-app share/app.conf and a letter icon,
packages the generic linuxshell viewer, and calls build_bar.py with unique IDs.

Usage:
  python build_launchers.py --catalog C:\\bb\\src\\linux-player\\apk-repo\\store-catalog.json \
      --binary C:\\bb\\src\\linux-player\\linuxshell \
      --out C:\\bb\\src\\linux-player\\launchers
"""
import argparse
import json
import os
import re
import shutil
import struct
import subprocess
import sys
import zlib

FONT = {
    "A": ["01110", "10001", "10001", "11111", "10001", "10001", "10001"],
    "B": ["11110", "10001", "10001", "11110", "10001", "10001", "11110"],
    "C": ["01110", "10001", "10000", "10000", "10000", "10001", "01110"],
    "D": ["11110", "10001", "10001", "10001", "10001", "10001", "11110"],
    "E": ["11111", "10000", "10000", "11110", "10000", "10000", "11111"],
    "F": ["11111", "10000", "10000", "11110", "10000", "10000", "10000"],
    "G": ["01110", "10001", "10000", "10111", "10001", "10001", "01110"],
    "H": ["10001", "10001", "10001", "11111", "10001", "10001", "10001"],
    "I": ["11111", "00100", "00100", "00100", "00100", "00100", "11111"],
    "J": ["00111", "00010", "00010", "00010", "00010", "10010", "01100"],
    "K": ["10001", "10010", "10100", "11000", "10100", "10010", "10001"],
    "L": ["10000", "10000", "10000", "10000", "10000", "10000", "11111"],
    "M": ["10001", "11011", "10101", "10101", "10001", "10001", "10001"],
    "N": ["10001", "11001", "10101", "10011", "10001", "10001", "10001"],
    "O": ["01110", "10001", "10001", "10001", "10001", "10001", "01110"],
    "P": ["11110", "10001", "10001", "11110", "10000", "10000", "10000"],
    "Q": ["01110", "10001", "10001", "10001", "10101", "10010", "01101"],
    "R": ["11110", "10001", "10001", "11110", "10100", "10010", "10001"],
    "S": ["01111", "10000", "10000", "01110", "00001", "00001", "11110"],
    "T": ["11111", "00100", "00100", "00100", "00100", "00100", "00100"],
    "U": ["10001", "10001", "10001", "10001", "10001", "10001", "01110"],
    "V": ["10001", "10001", "10001", "10001", "10001", "01010", "00100"],
    "W": ["10001", "10001", "10001", "10101", "10101", "11011", "10001"],
    "X": ["10001", "10001", "01010", "00100", "01010", "10001", "10001"],
    "Y": ["10001", "10001", "01010", "00100", "00100", "00100", "00100"],
    "Z": ["11111", "00001", "00010", "00100", "01000", "10000", "11111"],
}

PALETTE = [
    (0x1B, 0x4D, 0x8A), (0x0F, 0x76, 0x6E), (0x2E, 0x6B, 0x2E),
    (0x6A, 0x3D, 0x9A), (0xB0, 0x5A, 0x12), (0x9A, 0x2B, 0x2B),
    (0x3A, 0x4A, 0x5A), (0x7A, 0x5A, 0x1A), (0x1A, 0x6A, 0x5A),
    (0x5A, 0x1A, 0x6A),
]


def chunk(typ, data):
    c = typ + data
    return struct.pack(">I", len(data)) + c + struct.pack(">I", zlib.crc32(c) & 0xFFFFFFFF)


def letter_icon(letter, name):
    size = 86
    bg = PALETTE[sum(ord(c) for c in name) % len(PALETTE)]
    fg = (0xFF, 0xFF, 0xFF)
    border = tuple(min(255, c + 40) for c in bg)
    px = [[(0, 0, 0, 0) for _ in range(size)] for _ in range(size)]
    for y in range(size):
        for x in range(size):
            if x < 3 or y < 3 or x >= size - 3 or y >= size - 3:
                px[y][x] = border + (255,)
            else:
                px[y][x] = bg + (255,)
    glyph = FONT.get(letter.upper())
    if glyph:
        cell = 8
        gw, gh = 5 * cell, 7 * cell
        ox, oy = (size - gw) // 2, (size - gh) // 2
        for gy, row in enumerate(glyph):
            for gx, bit in enumerate(row):
                if bit == "1":
                    for yy in range(oy + gy * cell, oy + (gy + 1) * cell):
                        for xx in range(ox + gx * cell, ox + (gx + 1) * cell):
                            px[yy][xx] = fg + (255,)
    raw = b"".join(b"\x00" + b"".join(bytes(p) for p in row) for row in px)
    return (b"\x89PNG\r\n\x1a\n"
            + chunk(b"IHDR", struct.pack(">IIBBBBB", size, size, 8, 6, 0, 0, 0))
            + chunk(b"IDAT", zlib.compress(raw, 9))
            + chunk(b"IEND", b""))


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--catalog", required=True)
    ap.add_argument("--binary", required=True)
    ap.add_argument("--out", required=True)
    args = ap.parse_args()

    here = os.path.dirname(os.path.abspath(__file__))
    builder = os.path.join(here, "build_bar.py")
    with open(args.catalog) as f:
        catalog = json.load(f)
    apps = catalog["apps"]

    bars = os.path.join(args.out, "bars")
    stage_root = os.path.join(args.out, "stage")
    os.makedirs(bars, exist_ok=True)
    shutil.rmtree(stage_root, ignore_errors=True)

    map_lines = []
    for i, app in enumerate(apps):
        pkg = app["pkg"]
        name = app["name"]
        cmd = app["cmd"]
        term = int(app.get("term", 0))
        # Console tools are catalogued as /mnt/run-console.sh <app> for the
        # old single-window path.  The per-app player opens one xterm for
        # term=1, so strip the wrapper instead of starting xterm inside xterm.
        wrapper = "/mnt/run-console.sh "
        if cmd.startswith(wrapper):
            cmd = cmd[len(wrapper):]
            term = 1
        slug = re.sub(r"[^A-Za-z0-9]", "_", pkg)
        stage = os.path.join(stage_root, slug)
        native = os.path.join(stage, "native")
        os.makedirs(os.path.join(native, "sbin"), exist_ok=True)
        os.makedirs(os.path.join(native, "share"), exist_ok=True)
        shutil.copy2(args.binary, os.path.join(native, "sbin", "linuxshell"))
        with open(os.path.join(native, "share", "app.conf"), "w", newline="\n") as f:
            f.write("name=%s\npkg=%s\ncmd=%s\nterm=%d\n"
                    % (name, pkg, cmd, term))
        with open(os.path.join(native, "icon.png"), "wb") as f:
            f.write(letter_icon(name[0], pkg))

        pkgname = "com.linuxplayer.app." + slug
        pkgid = "gYABgL%05d" % i + "0" * 13 + "-ns"
        appid = "gYAAgL%05d" % i + "0" * 16
        verid = "gYACgL%05d" % i + "0" * 16
        authorid = "gYAAgLINUXPLAYERauthor000000"
        assert len(pkgid) == 27 and len(appid) == 27 and len(verid) == 27
        bar = os.path.join(bars, slug + ".bar")
        cmdline = [sys.executable, builder, "--stage", stage, "--out", bar,
                   "--name", pkgname, "--appname", name, "--pkgid", pkgid,
                   "--author", "Linux Player Research", "--authorid", authorid,
                   "--appid", appid, "--verid", verid, "--ver", "1.0.0.14",
                   "--entry", "sbin/linuxshell",
                   "--invoke-uri", "linuxshell-" + slug]
        r = subprocess.run(cmdline, capture_output=True, text=True)
        if r.returncode != 0:
            print("FAILED", pkg, r.stdout, r.stderr, file=sys.stderr)
            return 1
        dname = pkgname + "." + pkgid.replace("-", ".")
        map_lines.append("%s %s %s %s" % (pkg, slug + ".bar", dname, name))
        print("%-24s %-46s %s" % (pkg, slug + ".bar", name))

    with open(os.path.join(args.out, "launcher-map.txt"), "w", newline="\n") as f:
        f.write("\n".join(map_lines) + "\n")
    print("built", len(apps), "launchers in", bars)
    return 0


if __name__ == "__main__":
    sys.exit(main())
