import hashlib
import os
import struct
import sys
import zipfile
import zlib

src = sys.argv[1]
dst = sys.argv[2]
# ProcessList start-timeout branch:
# 41d6d2: if-eqz v10, +6   ; normal path -> 10000 ms
# 41d6d6: const-wide/32 v5, 0x124f80 (1,200,000 ms wrapper path)
# 41d6dc: goto ...
# 41d6de: const-wide/16 v5, 10000
# NOP the conditional so the 1.2M ms delay is always used.
OFF = 0x41D6D2

z = zipfile.ZipFile(src)
items = [(i, z.read(i.filename)) for i in z.infolist()]
hits = 0
for idx, (info, data) in enumerate(items):
    if info.filename != "classes.dex":
        continue
    buf = bytearray(data)
    old = bytes(buf[OFF:OFF + 4])
    print("classes.dex bytes at 0x%x: %s" % (OFF, old.hex()))
    if old != bytes([0x38, 0x0A, 0x06, 0x00]):
        raise SystemExit("unexpected branch instruction")
    buf[OFF:OFF + 4] = bytes([0x00, 0x00, 0x00, 0x00])
    buf[12:32] = hashlib.sha1(bytes(buf[32:])).digest()
    struct.pack_into("<I", buf, 8, zlib.adler32(bytes(buf[12:])) & 0xFFFFFFFF)
    items[idx] = (info, bytes(buf))
    hits += 1

out = zipfile.ZipFile(dst, "w", zipfile.ZIP_DEFLATED)
for info, data in items:
    out.writestr(info, data)
out.close()
print("patched %d dex(es) -> %s (%d bytes)" % (hits, dst, os.path.getsize(dst)))
