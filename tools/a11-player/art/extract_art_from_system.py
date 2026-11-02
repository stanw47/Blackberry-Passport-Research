import os
import sys
sys.path.insert(0, r"C:\Users\Stanley Williamson\Desktop\Blackberry-Passport-Research\tools\player-map")
from ext4read import Ext4

img = r"F:\FLASH-AFTER-REPAIR\system.img"
fs = Ext4(img)

outroot = r"C:\Users\Stanley Williamson\Desktop\Blackberry-Passport-Research\tools\a11-player\art\rom_art"
paths = [
    "/system/apex/com.android.art.release/bin/dex2oat32",
    "/system/apex/com.android.art.release/bin/dalvikvm32",
    "/system/apex/com.android.art.release/bin/oatdump",
    "/system/apex/com.android.art.release/bin/profman",
    "/system/apex/com.android.art.release/bin/dexoptanalyzer",
    "/system/apex/com.android.art.release/apex_manifest.pb",
    "/system/apex/com.android.art.release/javalib/arm/boot.art",
    "/system/apex/com.android.art.release/javalib/arm/boot.oat",
    "/system/apex/com.android.art.release/javalib/arm/boot.vdex",
]
for name in ("libart.so", "libartbase.so", "libart-compiler.so",
             "libdexfile.so", "libprofile.so", "libsigchain.so",
             "libartpalette.so"):
    paths.append("/system/apex/com.android.art.release/lib/" + name)

done = 0
for p in paths:
    ino = fs.lookup(p)
    if not ino:
        print("MISSING", p)
        continue
    size, raw = fs.inode_size(ino)
    mode = int.from_bytes(raw[0:2], "little")
    if mode & 0xF000 == 0xA000:  # symlink
        target = fs.read_file(ino, size)
        print("SYMLINK", p, "->", target)
        continue
    data = fs.read_file(ino, size)
    dest = os.path.join(outroot, p.replace("/system/apex/com.android.art.release/", "").replace("/", "\\"))
    os.makedirs(os.path.dirname(dest), exist_ok=True)
    open(dest, "wb").write(data)
    print("wrote %-70s %d bytes -> %s" % (p, size, dest))
    done += 1
print("done", done)
