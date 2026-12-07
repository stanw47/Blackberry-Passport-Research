#!/usr/bin/env python3
"""Prepare Passport LineageOS 18.1 images for microSD boot.

- extracts zImage, ramdisk and the wolverine V5+ DTB from boot.img
- patches the DTB fstab/bootargs from msm_sdcc.1 (eMMC) to msm_sdcc.2 (microSD)
- patches /system/vendor/etc/fstab.qcom inside system.img the same way
- does NOT modify the original images or the phone

Run on Windows or Linux with Python 3. Outputs go to F:\\Passport-SD-Build
by default (override with --out).
"""
import argparse
import os
import shutil
import struct
import sys
import zipfile

ROM = r'F:\FLASH-AFTER-REPAIR\lineage-18.1-20250101-UNOFFICIAL-wseries.zip'
SYSTEM = r'F:\FLASH-AFTER-REPAIR\system.img'
OUT = r'F:\Passport-SD-Build'


class Ext4:
    def __init__(self, path):
        self.f = open(path, 'r+b')
        self.f.seek(1024)
        sb = self.f.read(1024)
        if struct.unpack_from('<H', sb, 56)[0] != 0xEF53:
            raise SystemExit('not ext4: ' + path)
        self.inodes = struct.unpack_from('<I', sb, 0)[0]
        self.blocks = struct.unpack_from('<I', sb, 4)[0]
        self.log_bs = struct.unpack_from('<I', sb, 24)[0]
        self.bs = 1024 << self.log_bs
        self.ipg = struct.unpack_from('<I', sb, 40)[0]
        self.isize = struct.unpack_from('<H', sb, 88)[0]
        self.incompat = struct.unpack_from('<I', sb, 96)[0]
        self.desc_size = struct.unpack_from('<H', sb, 254)[0] if (self.incompat & 0x80) else 32
        if self.desc_size < 32:
            self.desc_size = 32
        self.gdt = (2 if self.bs == 1024 else 1) * self.bs

    def read_block(self, blk, count=1):
        self.f.seek(blk * self.bs)
        return self.f.read(self.bs * count)

    def write_block(self, blk, data):
        self.f.seek(blk * self.bs)
        self.f.write(data)

    def inode(self, ino):
        grp = (ino - 1) // self.ipg
        idx = (ino - 1) % self.ipg
        self.f.seek(self.gdt + grp * self.desc_size)
        gd = self.f.read(self.desc_size)
        table = struct.unpack_from('<I', gd, 8)[0]
        if self.desc_size >= 64:
            table |= struct.unpack_from('<I', gd, 0x28)[0] << 32
        self.f.seek(table * self.bs + idx * self.isize)
        return self.f.read(self.isize)

    def inode_size(self, ino):
        raw = self.inode(ino)
        size = struct.unpack_from('<I', raw, 4)[0]
        size |= struct.unpack_from('<I', raw, 108)[0] << 32
        return size, raw

    def extents(self, raw):
        flags = struct.unpack_from('<I', raw, 32)[0]
        if not (flags & 0x80000):
            ptrs = struct.unpack_from('<15I', raw, 40)
            for i, p in enumerate(ptrs[:12]):
                if p:
                    yield i, p, 1
            return
        data = raw[40:100]
        magic, entries, maxe, depth = struct.unpack_from('<HHHH', data, 0)
        if magic != 0xF30A:
            return
        def walk(buf, d):
            magic, entries, maxe, dd = struct.unpack_from('<HHHH', buf, 0)
            for i in range(entries):
                off = 12 + i * 12
                if dd == 0:
                    lb, ln, hi, lo = struct.unpack_from('<IHHI', buf, off)
                    yield lb, (hi << 32) | lo, ln
                else:
                    lb, leaf_lo, leaf_hi = struct.unpack_from('<IIH', buf, off)
                    yield from walk(self.read_block((leaf_hi << 32) | leaf_lo), dd - 1)
        yield from walk(data, depth)

    def read_file(self, ino):
        size, raw = self.inode_size(ino)
        out = bytearray(size)
        for lb, pb, ln in self.extents(raw):
            if ln > 32768:
                ln -= 32768
                continue
            start = lb * self.bs
            if start >= size:
                continue
            n = min(ln, (size - start + self.bs - 1) // self.bs)
            chunk = self.read_block(pb, n)
            out[start:start + len(chunk)] = chunk[:max(0, size - start)]
        return size, raw, bytes(out)

    def write_file(self, raw, data):
        pos = 0
        for lb, pb, ln in self.extents(raw):
            if ln > 32768:
                ln -= 32768
            start = lb * self.bs
            if start >= len(data):
                continue
            n = min(ln, (len(data) - start + self.bs - 1) // self.bs)
            self.write_block(pb, data[start:start + n * self.bs].ljust(n * self.bs, b'\0'))
            pos += n
        self.f.flush()

    def lookup(self, path):
        ino = 2
        for part in [p for p in path.split('/') if p]:
            size, raw = self.inode_size(ino)
            if not (struct.unpack_from('<H', raw, 0)[0] & 0x4000):
                return None
            data = self.read_file(ino)[2]
            found = None
            pos = 0
            while pos + 8 <= len(data):
                e_ino, rec, name_len, ftype = struct.unpack_from('<IHBB', data, pos)
                if rec == 0:
                    break
                name = data[pos + 8:pos + 8 + name_len].decode('utf-8', 'replace')
                if e_ino and name == part:
                    found = e_ino
                    break
                pos += rec
            if not found:
                return None
            ino = found
        return ino


def patch_bytes(data, old=b'msm_sdcc.1', new=b'msm_sdcc.2'):
    n = data.count(old)
    return data.replace(old, new), n


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--rom', default=ROM)
    ap.add_argument('--system', default=SYSTEM)
    ap.add_argument('--out', default=OUT)
    args = ap.parse_args()
    os.makedirs(args.out, exist_ok=True)

    with zipfile.ZipFile(args.rom) as z:
        boot = z.read('boot.img')
    boot_path = os.path.join(args.out, 'boot.img')
    open(boot_path, 'wb').write(boot)
    magic, ksize, kaddr, rsize, raddr, ssize, saddr, tags, page, dtsize, osver = \
        struct.unpack_from('<8sIIIIIIIIII', boot, 0)
    print('boot: kernel=%d ramdisk=%d dt=%d page=%d' % (ksize, rsize, dtsize, page))
    off = page
    kernel = boot[off:off + ksize]
    off += (ksize + page - 1) // page * page
    ramdisk = boot[off:off + rsize]
    off += (rsize + page - 1) // page * page
    dt = boot[off:off + dtsize]
    open(os.path.join(args.out, 'zImage'), 'wb').write(kernel)
    open(os.path.join(args.out, 'ramdisk.gz'), 'wb').write(ramdisk)
    open(os.path.join(args.out, 'dtb-all'), 'wb').write(dt)
    print('wrote zImage/ramdisk.gz/dtb-all')

    # find the six DTBs and select qcom,msm8974-wolverine + V5+
    starts = []
    i = 0
    while True:
        i = dt.find(b'\xd0\x0d\xfe\xed', i)
        if i < 0:
            break
        starts.append(i)
        i += 4
    print('DTB starts:', starts)
    selected = None
    for idx, s in enumerate(starts):
        end = starts[idx + 1] if idx + 1 < len(starts) else len(dt)
        blob = dt[s:end]
        if b'qcom,msm8974-wolverine' in blob and b'V5+' in blob:
            selected = (idx, s, end, blob)
            break
    if selected is None:
        raise SystemExit('wolverine V5+ DTB not found')
    idx, s, end, blob = selected
    print('selected DTB %d offset %d size %d' % (idx, s, end - s))
    patched, n = patch_bytes(blob)
    print('DTB msm_sdcc.1 occurrences:', n)
    open(os.path.join(args.out, 'dtb-wolverine-v5-sd.dtb'), 'wb').write(patched)
    open(os.path.join(args.out, 'bootargs.txt'), 'w').write(
        'androidboot.hardware=qcom user_debug=31 msm_rtb.filter=0x3b7 ehci-hcd.park=3 '
        'androidboot.bootdevice=msm_sdcc.2 androidboot.selinux=permissive buildvariant=userdebug\n')
    print('wrote dtb-wolverine-v5-sd.dtb and bootargs.txt')

    # system.img copy + fstab patch
    dst = os.path.join(args.out, 'system-sd.img')
    if not os.path.exists(dst) or os.path.getsize(dst) != os.path.getsize(args.system):
        print('copying system.img (2 GiB)...')
        shutil.copyfile(args.system, dst)
    print('opening', dst)
    fs = Ext4(dst)
    ino = fs.lookup('/system/vendor/etc/fstab.qcom')
    if not ino:
        raise SystemExit('fstab not found in system.img')
    size, raw, data = fs.read_file(ino)
    patched, n = patch_bytes(data)
    print('system fstab size %d, msm_sdcc.1 occurrences: %d' % (size, n))
    if n:
        fs.write_file(raw, patched)
        fs.f.close()
        # verify
        fs2 = Ext4(dst)
        ino2 = fs2.lookup('/system/vendor/etc/fstab.qcom')
        _, _, check = fs2.read_file(ino2)
        print('verify msm_sdcc.1 left:', check.count(b'msm_sdcc.1'),
              'msm_sdcc.2:', check.count(b'msm_sdcc.2'))
    else:
        fs.f.close()
    print('done ->', args.out)


if __name__ == '__main__':
    main()
