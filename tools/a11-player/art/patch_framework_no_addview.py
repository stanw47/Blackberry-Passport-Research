import hashlib
import os
import struct
import sys
import zipfile
import zlib

src = sys.argv[1]
dst = sys.argv[2]
# android.view.WindowManagerGlobal.addView(View, LayoutParams, Display, Window, int)V
# first instruction at 0x2b97d4: if-eqz v7, +0xdf
OFF = 0x2B97D4
OLD = bytes([0x38, 0x07])

z = zipfile.ZipFile(src)
items = [(i, z.read(i.filename)) for i in z.infolist()]
hits = 0
for idx, (info, data) in enumerate(items):
    if info.filename != "classes3.dex":
        continue
    buf = bytearray(data)
    old = bytes(buf[OFF:OFF + 2])
    print("%s bytes at 0x%x: %s" % (info.filename, OFF, old.hex()))
    if old != OLD:
        raise SystemExit("unexpected addView instruction")
    buf[OFF:OFF + 2] = bytes([0x0E, 0x00])  # return-void
    buf[12:32] = hashlib.sha1(bytes(buf[32:])).digest()
    struct.pack_into("<I", buf, 8, zlib.adler32(bytes(buf[12:])) & 0xFFFFFFFF)
    items[idx] = (info, bytes(buf))
    hits += 1

out = zipfile.ZipFile(dst, "w", zipfile.ZIP_DEFLATED)
for info, data in items:
    out.writestr(info, data)
out.close()
print("patched %d dex(es) -> %s (%d bytes)" % (hits, dst, os.path.getsize(dst)))
