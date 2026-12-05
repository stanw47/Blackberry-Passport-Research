#!/usr/bin/env python3
"""Extract JNINativeMethod tables from an ARM shared library.

Heuristic: JNINativeMethod = { const char* name; const char* signature; void* fnPtr; }
Scan writable data sections for aligned 32-bit triples where the first two point
into a read-only section at printable NUL-terminated strings and the third points
into an executable section.
"""
import os, re, struct, sys, subprocess

READELF = r"C:\Program Files (x86)\Arm GNU Toolchain arm-none-eabi\12.2 mpacbti-rel1\bin\arm-none-eabi-readelf.exe"

def sections(path):
    out = subprocess.run([READELF, "-SW", path], capture_output=True, text=True, errors="replace").stdout
    secs = []
    for line in out.splitlines():
        m = re.match(r"\s*\[\s*\d+\]\s+(\S+)\s+(\S+)\s+([0-9a-f]+)\s+([0-9a-f]+)\s+([0-9a-f]+)\s+\S+\s+(\S*)", line)
        if m:
            name, typ, addr, off, size, flags = m.groups()
            secs.append((name, int(addr, 16), int(off, 16), int(size, 16), flags))
    return secs

def main(path, out):
    data = open(path, "rb").read()
    secs = sections(path)
    def va2off(va):
        for n, a, o, s, f in secs:
            if a <= va < a + s:
                return o + (va - a)
        return None
    def is_str(va):
        o = va2off(va)
        if o is None or o >= len(data):
            return None
        end = data.find(b"\x00", o, min(o + 200, len(data)))
        if end <= o:
            return None
        raw = data[o:end]
        if not raw or any(c < 0x20 or c > 0x7e for c in raw):
            return None
        return raw.decode("ascii")
    exec_ranges = [(a, a + s) for n, a, o, s, f in secs if "X" in f]

    found = []
    seen = set()
    for n, a, o, s, f in secs:
        if "W" not in f or s < 12:
            continue
        base = o
        for i in range(0, s - 11, 4):
            p = base + i
            if p + 12 > len(data):
                break
            v0, v1, v2 = struct.unpack_from("<III", data, p)
            name = is_str(v0)
            if not name:
                continue
            sig = is_str(v1)
            if not sig or not sig.startswith("("):
                continue
            if not any(lo <= v2 < hi for lo, hi in exec_ranges):
                continue
            key = (name, sig, v2)
            if key in seen:
                continue
            seen.add(key)
            found.append((name, sig, v2))

    with open(out, "w", encoding="utf-8") as fh:
        fh.write("name\tsignature\tfn_va\n")
        for name, sig, fn in sorted(found):
            fh.write(f"{name}\t{sig}\t0x{fn:08x}\n")
    print(os.path.basename(path), "natives:", len(found))
    from collections import Counter
    print("top names:", Counter(x[0] for x in found).most_common(8))

if __name__ == "__main__":
    main(sys.argv[1], sys.argv[2])
