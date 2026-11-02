import hashlib
import os
import struct
import sys
import zipfile
import zlib

src = sys.argv[1]
dst = sys.argv[2]

# android.app.ActivityThread.handleBindApplication:
#   0x1945d0: invoke-static {v0}, StrictMode.initThreadDefaults(ApplicationInfo)V
#   0x1945da: invoke-static {v0}, StrictMode.initVmDefaults(ApplicationInfo)V
# NOP both calls (3 code units each).  StrictMode's default installation
# throws on this runtime before the app context exists.
PATCHES = [
    (0x1945D0, bytes([0x71, 0x10, 0xFA, 0xF0, 0x00, 0x00])),
    (0x1945DA, bytes([0x71, 0x10, 0xFB, 0xF0, 0x00, 0x00])),
]
NOP6 = b"\x00" * 6

z = zipfile.ZipFile(src)
items = [(i, z.read(i.filename)) for i in z.infolist()]
hits = 0
for idx, (info, data) in enumerate(items):
    if info.filename != "classes.dex":
        continue
    buf = bytearray(data)
    for off, old in PATCHES:
        cur = bytes(buf[off:off + len(old)])
        print("%s @0x%x: %s" % (info.filename, off, cur.hex()))
        if cur != old:
            raise SystemExit("unexpected bytes at 0x%x" % off)
        buf[off:off + len(old)] = NOP6
    buf[12:32] = hashlib.sha1(bytes(buf[32:])).digest()
    struct.pack_into("<I", buf, 8, zlib.adler32(bytes(buf[12:])) & 0xFFFFFFFF)
    items[idx] = (info, bytes(buf))
    hits += 1

out = zipfile.ZipFile(dst, "w", zipfile.ZIP_DEFLATED)
for info, data in items:
    out.writestr(info, data)
out.close()
print("patched %d dex(es) -> %s (%d bytes)" % (hits, dst, os.path.getsize(dst)))
