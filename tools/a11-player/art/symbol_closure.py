#!/usr/bin/env python3
"""Resolve the dynamic-symbol closure of A11 libart against the staged sysroot
and the WS1 libc shim.

Answers one question before any device time is spent: does libart.so have every
symbol it needs from the A11 libraries plus ws1/build/libc.so?

Usage:
  symbol_closure.py [sysroot] [ws1-libc] [roots...]

Default roots: libart.so, libartbase.so, libartpalette.so, libdexfile.so
"""
import os
import sys
from collections import defaultdict

from elftools.elf.elffile import ELFFile


def scan(path):
    with open(path, "rb") as f:
        elf = ELFFile(f)
        defined = {}
        undef = set()
        needed = []
        for secname in (".dynsym",):
            sec = elf.get_section_by_name(secname)
            if not sec:
                continue
            for sym in sec.iter_symbols():
                name = sym.name
                if not name:
                    continue
                shndx = sym["st_shndx"]
                bind = sym["st_info"]["bind"]
                if shndx == "SHN_UNDEF":
                    undef.add(name)
                elif bind in ("STB_GLOBAL", "STB_WEAK"):
                    defined[name] = sym["st_info"]["type"]
        dyn = elf.get_section_by_name(".dynamic")
        if dyn is not None:
            for tag in dyn.iter_tags():
                if tag.entry.d_tag == "DT_NEEDED":
                    needed.append(tag.needed)
        return {"path": path, "defined": defined, "undef": undef, "needed": needed}


def index_sysroot(root):
    """basename -> path, later groups do not override earlier ones."""
    idx = {}
    order = ["apex-art", "apex-runtime", "apex-runtime-bionic", "system-lib",
             "apex-art-javalib"]
    for group in order:
        d = os.path.join(root, group)
        if not os.path.isdir(d):
            continue
        for name in sorted(os.listdir(d)):
            p = os.path.join(d, name)
            if os.path.isfile(p) and (".so" in name or name in ("linker",)):
                idx.setdefault(name, p)
    return idx


def main():
    root = sys.argv[1] if len(sys.argv) > 1 else r"F:\a11\sysroot"
    ws1 = (sys.argv[2] if len(sys.argv) > 2 else
           r"C:\Users\Stanley Williamson\Desktop\Blackberry-Classic-Research\ws1\build\libc.so")
    roots = sys.argv[3:] or ["libart.so", "libartbase.so", "libartpalette.so",
                             "libdexfile.so", "libdexfile_external.so"]
    idx = index_sysroot(root)
    print("staged libraries indexed: %d" % len(idx))

    # libc.so is the WS1 shim (QNX host), not A11 bionic.
    special = {"libc.so": ws1}
    loaded = {}
    queue = list(roots)
    missing_libs = []
    while queue:
        name = queue.pop(0)
        if name in loaded:
            continue
        p = special.get(name) or idx.get(name)
        if not p or not os.path.exists(p):
            missing_libs.append(name)
            continue
        info = scan(p)
        loaded[name] = info
        for dep in info["needed"]:
            if dep not in loaded:
                queue.append(dep)

    providers = defaultdict(list)
    for name, info in loaded.items():
        for sym in info["defined"]:
            providers[sym].append(name)

    print("closure libraries: %d" % len(loaded))
    print("missing libraries: %s" % (", ".join(missing_libs) if missing_libs else "none"))
    print()

    all_undef = set()
    for info in loaded.values():
        all_undef |= info["undef"]
    unresolved = sorted(s for s in all_undef if s not in providers)
    print("unique undefined symbols: %d" % len(all_undef))
    print("unresolved (no provider): %d" % len(unresolved))
    for s in unresolved[:80]:
        print("  %s" % s)
    if len(unresolved) > 80:
        print("  ... %d more" % (len(unresolved) - 80))
    print()

    for name in sorted(loaded):
        info = loaded[name]
        bad = [s for s in info["undef"] if s not in providers]
        print("%-28s undef=%4d unresolved=%4d" %
              (name, len(info["undef"]), len(bad)))
        if bad:
            for s in bad[:8]:
                print("      %s" % s)

    return 0 if not missing_libs and not unresolved else 1


if __name__ == "__main__":
    sys.exit(main())
