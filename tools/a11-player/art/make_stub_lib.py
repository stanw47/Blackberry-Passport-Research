#!/usr/bin/env python3
"""Generate a stub shared library exporting the dynamic symbols of a real .so.

Used to satisfy libandroid_runtime's NEEDED list without pulling in heavy
graphics/media subsystems.  Functions return immediately; data objects are
zero-filled.  Only valid while the subsystem is not actually used.

Usage: make_stub_lib.py <real.so> <out.so> [arm-bin-dir]
"""
import os
import struct
import subprocess
import sys
import tempfile


def dynsyms(path):
    from elftools.elf.elffile import ELFFile
    e = ELFFile(open(path, "rb"))
    sym = e.get_section_by_name(".dynsym")
    if not sym:
        return []
    out = []
    for s in sym.iter_symbols():
        if not s.name or s["st_shndx"] == "SHN_UNDEF":
            continue
        # Never re-export the C++ runtime / libc++ ABI from a stub: the real
        # libc++ must win, otherwise a stub's "return arg" body shadows it.
        if s.name.startswith((
                "_ZNSt3__1", "_ZNKSt3__1", "_ZSt", "__cxa_", "_Unwind_",
                "_Znw", "_Zna", "_Zdl", "_Zda",
                "_ZTIN10__cxxabiv1", "_ZTVN10__cxxabiv1",
                "_ZTSN10__cxxabiv1", "_ZN10__cxxabiv1", "__gxx_",
                "_ZGV")):
            continue
        bind = s["st_info"]["bind"]
        typ = s["st_info"]["type"]
        if bind not in ("STB_GLOBAL", "STB_WEAK"):
            continue
        if typ not in ("STT_FUNC", "STT_OBJECT", "STT_NOTYPE"):
            continue
        out.append((s.name, 2 if typ == "STT_FUNC" else 1,
                    max(s["st_size"], 4)))
    return out

def main(src, dst, arm=None):
    arm = arm or r"C:\Program Files (x86)\Arm GNU Toolchain arm-none-eabi\12.2 mpacbti-rel1\bin"
    syms = dynsyms(src)
    if not syms:
        print("no symbols")
        return 1
    lines = [".syntax unified", ".thumb", ".section .text"]
    objs = []
    for nm, typ, size in syms:
        if typ == 2:  # FUNC
            lines += [".global " + nm, ".thumb_func", ".type " + nm + ", %function",
                      nm + ":", "    bx lr"]
        else:
            objs.append((nm, size))
    if objs:
        lines += [".section .bss"]
        for nm, size in objs:
            lines += [".global " + nm, ".align 2",
                      ".type " + nm + ", %object",
                      nm + ":", "    .space " + str(size)]
    asm = os.path.join(tempfile.gettempdir(), "stub_" + os.path.basename(dst) + ".s")
    obj = asm + ".o"
    open(asm, "w").write("\n".join(lines) + "\n")
    subprocess.run([os.path.join(arm, "arm-none-eabi-as.exe"), "-o", obj, asm],
                   check=True)
    subprocess.run([os.path.join(arm, "arm-none-eabi-ld.exe"), "-shared",
                    "-z", "now", "-soname", os.path.basename(dst),
                    "-o", dst, obj], check=True)
    print("stub %s: %d functions, %d objects" %
          (os.path.basename(dst), len(syms) - len(objs), len(objs)))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1], sys.argv[2],
                  sys.argv[3] if len(sys.argv) > 3 else None))
