#!/usr/bin/env python3
"""Return-early patcher for a method in services.jar (or any dex jar).

Usage:
  patch_services_method.py <in.jar> <out.jar> <class-desc> <name> <sig> [ret]

  class-desc e.g. Lcom/android/server/Foo;
  sig        e.g. (ILandroid/os/IBinder;)V
  ret        void (default) | zero | null | wide

Patches the first instructions of the method to return immediately, then
recomputes each modified dex's SHA-1 signature and adler32 checksum.  Used to
skip bring-up host-dependent code paths (health HAL, vold, ...).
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

RET = {
    # values are code units (16-bit), little-endian when written
    "void": [0x000e],
    "zero": [0x0012, 0x000f],
    "null": [0x0012, 0x0011],
    "wide": [0x0012, 0x0010],
}


def insn_units(op):
    """Dalvik instruction size in 16-bit code units."""
    if op in (0x03, 0x06, 0x09, 0x14, 0x17, 0x1b, 0x24, 0x25, 0x26,
              0x2a, 0x2b, 0x2c, 0x6e, 0x6f, 0x70, 0x71, 0x72,
              0x74, 0x75, 0x76, 0x77, 0x78, 0xfc, 0xfd):
        return 3
    if op in (0xfa, 0xfb):
        return 4
    if op == 0x18:
        return 5
    if op in (0x02, 0x05, 0x08, 0x13, 0x15, 0x16, 0x19, 0x1a, 0x1c,
              0x1f, 0x20, 0x22, 0x23, 0x29, 0x2d, 0x2e, 0x2f, 0x30, 0x31,
              0x32, 0x33, 0x34, 0x35, 0x36, 0x37,
              0x38, 0x39, 0x3a, 0x3b, 0x3c, 0x3d,
              0x44, 0x45, 0x46, 0x47, 0x48, 0x49, 0x4a, 0x4b,
              0x4c, 0x4d, 0x4e, 0x4f, 0x50, 0x51,
              0x52, 0x53, 0x54, 0x55, 0x56, 0x57, 0x58, 0x59,
              0x5a, 0x5b, 0x5c, 0x5d, 0x5e, 0x5f,
              0x60, 0x61, 0x62, 0x63, 0x64, 0x65, 0x66, 0x67,
              0x68, 0x69, 0x6a, 0x6b, 0x6c, 0x6d,
              0x90, 0x91, 0x92, 0x93, 0x94, 0x95, 0x96, 0x97,
              0x98, 0x99, 0x9a, 0x9b, 0x9c, 0x9d, 0x9e, 0x9f,
              0xa0, 0xa1, 0xa2, 0xa3, 0xa4, 0xa5, 0xa6, 0xa7,
              0xa8, 0xa9, 0xaa, 0xab, 0xac, 0xad, 0xae, 0xaf,
              0xd0, 0xd1, 0xd2, 0xd3, 0xd4, 0xd5, 0xd6, 0xd7,
              0xd8, 0xd9, 0xda, 0xdb, 0xdc, 0xdd, 0xde, 0xdf,
              0xe0, 0xe1, 0xe2, 0xfe, 0xff):
        return 2
    return 1


def write_stub(buf, insns, first_op, units):
    """Write a verifier-safe early return.

    The original first instruction may span 1..3 code units.  Overwriting
    only its first unit leaves the remaining units to be decoded as bogus
    instructions, which shifts instruction boundaries and makes the ART
    verifier reject the whole class (seen with fstrim/runIdleMaint and
    connectNativeNetdService).  Pad with nops to the original length so
    every later instruction/try-block boundary is unchanged.
    """
    n = insn_units(first_op)
    stub = list(units)
    if len(stub) > n:
        if n != 1:
            raise SystemExit("cannot fit return stub over %d-unit insn" % n)
        # const/4 v0,#0 at unit 0, single-unit return at unit 1.
        out = [stub[0], stub[1]]
    else:
        out = stub + [0x0000] * (n - len(stub))
    for i, u in enumerate(out):
        buf[insns + 2 * i] = u & 0xff
        buf[insns + 2 * i + 1] = (u >> 8) & 0xff


def find_method(dex, cls, name, sig):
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
            mid_base = 0
            for _ in range(count):
                diff, o = dex.uleb(o)
                mid_base += diff
                _, o = dex.uleb(o)
                code, o = dex.uleb(o)
                mo = dex.u32(92) + 8 * mid_base
                if dex.string(dex.u32(mo + 4)) != name:
                    continue
                if dex.proto_sig(dex.u16(mo + 2)) != sig:
                    continue
                return code
        return None
    return None


def main():
    src, dst, cls, name, sig = sys.argv[1:6]
    ret = sys.argv[6] if len(sys.argv) > 6 else "void"
    units = RET[ret]
    z = zipfile.ZipFile(src)
    items = [(i, z.read(i.filename)) for i in z.infolist()]
    hits = 0
    for idx, (info, data) in enumerate(items):
        if not (info.filename.startswith("classes") and
                info.filename.endswith(".dex")):
            continue
        buf = bytearray(data)
        dex = g.Dex(buf)
        code = find_method(dex, cls, name, sig)
        if code is None:
            continue
        insns = code + 16
        print("patch %s.%s%s at dex 0x%x insns 0x%x" % (cls, name, sig, code, insns))
        write_stub(buf, insns, buf[insns], units)
        buf[12:32] = hashlib.sha1(bytes(buf[32:])).digest()
        struct.pack_into("<I", buf, 8, zlib.adler32(bytes(buf[12:])) & 0xffffffff)
        items[idx] = (info, bytes(buf))
        hits += 1
    out = zipfile.ZipFile(dst, "w", zipfile.ZIP_DEFLATED)
    for info, data in items:
        out.writestr(info, data)
    out.close()
    print("patched %d method(s) -> %s (%d bytes)" %
          (hits, dst, os.path.getsize(dst)))
    if hits == 0:
        raise SystemExit(1)


if __name__ == "__main__":
    main()
