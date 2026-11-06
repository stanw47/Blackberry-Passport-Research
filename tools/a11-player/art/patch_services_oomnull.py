# Patch OomAdjuster.updateUidsLocked() to skip a null UidRecord instead of
# aborting.  The original method at the loop body is:
#
#   0014: invoke-virtual {v11, v1}, ActiveUids.valueAt:(I)UidRecord
#   0017: move-result-object v3
#   0018: nop
#   0019: invoke-virtual {v3}, UidRecord.getCurProcState:()I
#   001c: move-result v4
#   001d: ...
#
# A null v3 makes the getCurProcState call throw on android.display.  Replace
# the call with a branch to the loop increment (0x00ec) and nop the
# move-result.  All normal UID bookkeeping is preserved.
#
# Usage: python patch_services_oomnull.py <in.jar> <out.jar>
import hashlib
import os
import struct
import sys
import zipfile
import zlib

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import patch_services_method as psm  # noqa: E402
import gen_servers_stub as g  # noqa: E402

CLASS = "Lcom/android/server/am/OomAdjuster;"
NAME = "updateUidsLocked"
SIG = "(Lcom/android/server/am/ActiveUids;J)V"


def patch_dex(data):
    buf = bytearray(data)
    dex = g.Dex(buf)
    code = psm.find_method(dex, CLASS, NAME, SIG)
    if code is None:
        return 0, data
    insns = code + 16
    # Offsets below are code units, so multiply by two for byte positions.
    base = insns + 2 * 0x19
    old = bytes(buf[base:base + 6])
    if old != bytes([0x6e, 0x10, 0x23, 0xa3, 0x03, 0x00]):
        raise SystemExit("unexpected getCurProcState bytes: %s" % old.hex())
    old2 = bytes(buf[base + 6:base + 8])
    if old2 != bytes([0x0a, 0x04]):
        raise SystemExit("unexpected move-result bytes: %s" % old2.hex())
    # if-eqz v3, +0xd3 (target 0x00ec), then nop; nop the move-result.
    buf[base + 0] = 0x38
    buf[base + 1] = 0x03
    buf[base + 2] = 0xd3
    buf[base + 3] = 0x00
    buf[base + 4] = 0x00
    buf[base + 5] = 0x00
    buf[base + 6] = 0x00
    buf[base + 7] = 0x00
    buf[12:32] = hashlib.sha1(bytes(buf[32:])).digest()
    struct.pack_into("<I", buf, 8, zlib.adler32(bytes(buf[12:])) & 0xffffffff)
    return 1, bytes(buf)


def main():
    if len(sys.argv) != 3:
        print("usage: patch_services_oomnull.py <in.jar> <out.jar>")
        raise SystemExit(2)
    z = zipfile.ZipFile(sys.argv[1])
    items = [(i, z.read(i.filename)) for i in z.infolist()]
    hits = 0
    for idx, (info, data) in enumerate(items):
        if not (info.filename.startswith("classes") and info.filename.endswith(".dex")):
            continue
        n, newdata = patch_dex(data)
        if n:
            print("patched %s at code insns" % info.filename)
            items[idx] = (info, newdata)
            hits += n
    out = zipfile.ZipFile(sys.argv[2], "w", zipfile.ZIP_DEFLATED)
    for info, data in items:
        out.writestr(info, data)
    out.close()
    print("patched %d method(s) -> %s" % (hits, sys.argv[2]))
    if hits != 1:
        raise SystemExit(1)


if __name__ == "__main__":
    main()
