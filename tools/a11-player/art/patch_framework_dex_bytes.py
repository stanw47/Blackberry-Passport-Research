import hashlib
import os
import struct
import sys
import zipfile
import zlib

src = sys.argv[1]
dst = sys.argv[2]
dexname = sys.argv[3]
off = int(sys.argv[4], 0)
newbytes = bytes.fromhex(sys.argv[5])

z = zipfile.ZipFile(src)
items = [(i, z.read(i.filename)) for i in z.infolist()]
hits = 0
for idx, (info, data) in enumerate(items):
    if info.filename != dexname:
        continue
    buf = bytearray(data)
    print("%s @0x%x old=%s" % (dexname, off, bytes(buf[off:off + len(newbytes)]).hex()))
    buf[off:off + len(newbytes)] = newbytes
    buf[12:32] = hashlib.sha1(bytes(buf[32:])).digest()
    struct.pack_into("<I", buf, 8, zlib.adler32(bytes(buf[12:])) & 0xFFFFFFFF)
    items[idx] = (info, bytes(buf))
    hits += 1

out = zipfile.ZipFile(dst, "w", zipfile.ZIP_DEFLATED)
for info, data in items:
    out.writestr(info, data)
out.close()
print("patched %d -> %s (%d bytes)" % (hits, dst, os.path.getsize(dst)))
