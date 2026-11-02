import hashlib
import os
import struct
import sys
import zipfile
import zlib

src = sys.argv[1]
dst = sys.argv[2]
OFF = 0x41D6DE

z = zipfile.ZipFile(src)
items = [(i, z.read(i.filename)) for i in z.infolist()]
hits = 0
for idx, (info, data) in enumerate(items):
    if info.filename != "classes.dex":
        continue
    buf = bytearray(data)
    old = bytes(buf[OFF:OFF + 4])
    print("classes.dex bytes at 0x%x: %s" % (OFF, old.hex()))
    if old != bytes([0x16, 0x05, 0x10, 0x27]):
        raise SystemExit("unexpected timeout instruction")
    # const-wide/16 v5, 0x7fff  (32767 ms instead of 10000 ms)
    buf[OFF + 2:OFF + 4] = bytes([0xFF, 0x7F])
    buf[12:32] = hashlib.sha1(bytes(buf[32:])).digest()
    struct.pack_into("<I", buf, 8, zlib.adler32(bytes(buf[12:])) & 0xFFFFFFFF)
    items[idx] = (info, bytes(buf))
    hits += 1

out = zipfile.ZipFile(dst, "w", zipfile.ZIP_DEFLATED)
for info, data in items:
    out.writestr(info, data)
out.close()
print("patched %d dex(es) -> %s (%d bytes)" % (hits, dst, os.path.getsize(dst)))
