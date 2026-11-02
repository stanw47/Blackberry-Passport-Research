import hashlib
import os
import struct
import sys
import zipfile
import zlib

src = sys.argv[1]
dst = sys.argv[2]
# android.app.ActivityThread.handleBindApplication:
# 0x194754: if-eqz v0, +0x17  (skip HTTP-proxy setup when connectivity null)
# Replace with goto +0x16 (jump to the traceEnd at 0x194782).
OFF = 0x194754
OLD = bytes([0x38, 0x00, 0x17, 0x00])
NEW = bytes([0x28, 0x16, 0x00, 0x00])

z = zipfile.ZipFile(src)
items = [(i, z.read(i.filename)) for i in z.infolist()]
hits = 0
for idx, (info, data) in enumerate(items):
    if info.filename != "classes.dex":
        continue
    buf = bytearray(data)
    old = bytes(buf[OFF:OFF + 4])
    print("%s bytes at 0x%x: %s" % (info.filename, OFF, old.hex()))
    if old != OLD:
        raise SystemExit("unexpected connectivity branch")
    buf[OFF:OFF + 4] = NEW
    buf[12:32] = hashlib.sha1(bytes(buf[32:])).digest()
    struct.pack_into("<I", buf, 8, zlib.adler32(bytes(buf[12:])) & 0xFFFFFFFF)
    items[idx] = (info, bytes(buf))
    hits += 1

out = zipfile.ZipFile(dst, "w", zipfile.ZIP_DEFLATED)
for info, data in items:
    out.writestr(info, data)
out.close()
print("patched %d dex(es) -> %s (%d bytes)" % (hits, dst, os.path.getsize(dst)))
