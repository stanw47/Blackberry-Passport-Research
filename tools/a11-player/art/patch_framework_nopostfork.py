import hashlib
import os
import struct
import sys
import zipfile
import zlib

src = sys.argv[1]
dst = sys.argv[2]
# com.android.internal.os.Zygote.forkAndSpecialize:
# 49b45e: invoke-static {}, Ldalvik/system/ZygoteHooks;.postForkCommon:()V
# Replace with three nops.  The app child then proceeds straight to
# ZygoteConnection.handleChildProc / ZygoteInit.zygoteInit without the
# QNX-hostile Daemons post-fork restart.
OFF = 0x49B45E
OLD = bytes([0x71, 0x00, 0x9B, 0xF6, 0x00, 0x00])

z = zipfile.ZipFile(src)
items = [(i, z.read(i.filename)) for i in z.infolist()]
hits = 0
for idx, (info, data) in enumerate(items):
    if info.filename != "classes3.dex":
        continue
    buf = bytearray(data)
    old = bytes(buf[OFF:OFF + 6])
    print("%s bytes at 0x%x: %s" % (info.filename, OFF, old.hex()))
    if old != OLD:
        raise SystemExit("unexpected postForkCommon call")
    buf[OFF:OFF + 6] = bytes(6)
    buf[12:32] = hashlib.sha1(bytes(buf[32:])).digest()
    struct.pack_into("<I", buf, 8, zlib.adler32(bytes(buf[12:])) & 0xFFFFFFFF)
    items[idx] = (info, bytes(buf))
    hits += 1

out = zipfile.ZipFile(dst, "w", zipfile.ZIP_DEFLATED)
for info, data in items:
    out.writestr(info, data)
out.close()
print("patched %d dex(es) -> %s (%d bytes)" % (hits, dst, os.path.getsize(dst)))
