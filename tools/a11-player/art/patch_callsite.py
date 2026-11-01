#!/usr/bin/env python3
"""Nop out a specific virtual/direct call inside one dex method.

Usage:
  patch_callsite.py <in.jar> <out.jar> <class> <method> <sig> \
      <target-class> <target-method> <target-sig>

Example (skip the QNX-unsupported dock UEventObserver):
  patch_callsite.py services.jar services.dockfix.jar \
      'Lcom/android/server/DockObserver;' '<init>' '(Landroid/content/Context;)V' \
      'Landroid/os/UEventObserver;' 'startObserving' '(Ljava/lang/String;)V'

The call instruction is 3 code units (35c/3rc); each is overwritten with
nop (0x0000).  Instruction/try-block boundaries are preserved because the
replacement has exactly the same size.
"""
import hashlib
import os
import struct
import sys
import zipfile
import zlib

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import gen_servers_stub as g  # noqa: E402
from patch_services_method import insn_units  # noqa: E402


def method_desc(dex, idx):
    mo = dex.u32(92) + 8 * idx
    return (dex.type_str(dex.u16(mo)) + "." +
            dex.string(dex.u32(mo + 4)) + dex.proto_sig(dex.u16(mo + 2)))


def find_code(dex, cls, name, sig):
    base = dex.u32(100)
    n = dex.u32(96)
    for i in range(n):
        off = base + 32 * i
        if dex.type_str(dex.u32(off)) != cls:
            continue
        data_off = dex.u32(off + 24)
        if not data_off:
            return None
        o = data_off
        sf, o = dex.uleb(o)
        inf, o = dex.uleb(o)
        dm, o = dex.uleb(o)
        vm, o = dex.uleb(o)
        for _ in range(sf + inf):
            _, o = dex.uleb(o)
            _, o = dex.uleb(o)
        for count in (dm, vm):
            mid = 0
            for _ in range(count):
                diff, o = dex.uleb(o)
                mid += diff
                _, o = dex.uleb(o)
                code, o = dex.uleb(o)
                mo = dex.u32(92) + 8 * mid
                if (dex.string(dex.u32(mo + 4)) == name and
                        dex.proto_sig(dex.u16(mo + 2)) == sig):
                    return code
        return None
    return None


def patch(data):
    dex = g.Dex(bytearray(data))
    code = find_code(dex, CLS, NAME, SIG)
    if not code:
        return None
    insns = code + 16
    units = dex.u32(code + 12)
    target = TCLASS + "." + TNAME + TSIG
    i = 0
    while i < units:
        op = data[insns + 2 * i]
        n = insn_units(op)
        if 0x6e <= op <= 0x72 or 0x74 <= op <= 0x78:
            idx = data[insns + 2 * i + 2] | (data[insns + 2 * i + 3] << 8)
            if method_desc(dex, idx) == target:
                for k in range(3):
                    data[insns + 2 * (i + k)] = 0
                    data[insns + 2 * (i + k) + 1] = 0
                return (code, i, target)
        i += n
    return None


def main():
    (src, dst, cls, name, sig, tcls, tname, tsig) = sys.argv[1:9]
    global CLS, NAME, SIG, TCLASS, TNAME, TSIG
    CLS, NAME, SIG = cls, name, sig
    TCLASS, TNAME, TSIG = tcls, tname, tsig
    z = zipfile.ZipFile(src)
    items = [(i, z.read(i.filename)) for i in z.infolist()]
    hits = 0
    for idx, (info, data) in enumerate(items):
        if not (info.filename.startswith("classes") and
                info.filename.endswith(".dex")):
            continue
        buf = bytearray(data)
        r = patch(buf)
        if r is None:
            continue
        print("patched %s.%s%s call to %s at dex 0x%x unit %d" %
              (cls, name, sig, r[2], r[0], r[1]))
        buf[12:32] = hashlib.sha1(bytes(buf[32:])).digest()
        struct.pack_into("<I", buf, 8,
                         zlib.adler32(bytes(buf[12:])) & 0xffffffff)
        items[idx] = (info, bytes(buf))
        hits += 1
    out = zipfile.ZipFile(dst, "w", zipfile.ZIP_DEFLATED)
    for info, data in items:
        out.writestr(info, data)
    out.close()
    print("patched %d call site(s) -> %s (%d bytes)" %
          (hits, dst, os.path.getsize(dst)))
    if hits == 0:
        raise SystemExit(1)


if __name__ == "__main__":
    main()
