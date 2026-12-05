#!/usr/bin/env python3
"""Minimal read-only ext4 extractor.

Usage:
  ext4read.py <image> ls <path>
  ext4read.py <image> cat <path> <outfile>
  ext4read.py <image> stat <path>
"""
import struct
import sys

BLOCK = 0


class Ext4:
    def __init__(self, path):
        self.f = open(path, "rb")
        self.f.seek(1024)
        sb = self.f.read(1024)
        if struct.unpack_from("<H", sb, 56)[0] != 0xEF53:
            raise SystemExit("not ext4")
        self.inodes = struct.unpack_from("<I", sb, 0)[0]
        self.blocks = struct.unpack_from("<I", sb, 4)[0]
        self.log_bs = struct.unpack_from("<I", sb, 24)[0]
        self.bs = 1024 << self.log_bs
        self.bpg = struct.unpack_from("<I", sb, 32)[0]
        self.ipg = struct.unpack_from("<I", sb, 40)[0]
        self.isize = struct.unpack_from("<H", sb, 88)[0]
        self.incompat = struct.unpack_from("<I", sb, 96)[0]
        self.desc_size = struct.unpack_from("<H", sb, 254)[0] if (self.incompat & 0x80) else 32
        if self.desc_size < 32:
            self.desc_size = 32
        self.gdt = (2 if self.bs == 1024 else 1) * self.bs

    def read_block(self, blk, count=1):
        self.f.seek(blk * self.bs)
        return self.f.read(self.bs * count)

    def inode(self, ino):
        grp = (ino - 1) // self.ipg
        idx = (ino - 1) % self.ipg
        self.f.seek(self.gdt + grp * self.desc_size)
        gd = self.f.read(self.desc_size)
        table = struct.unpack_from("<I", gd, 8)[0]
        if self.desc_size >= 64:
            table |= struct.unpack_from("<I", gd, 0x28)[0] << 32
        off = table * self.bs + idx * self.isize
        self.f.seek(off)
        return self.f.read(self.isize)

    def inode_size(self, ino):
        raw = self.inode(ino)
        size = struct.unpack_from("<I", raw, 4)[0]
        size |= struct.unpack_from("<I", raw, 108)[0] << 32
        return size, raw

    def extents(self, raw, size):
        """Yield (logical_block, physical_block, length)."""
        flags = struct.unpack_from("<I", raw, 32)[0]
        if not (flags & 0x80000):
            # direct/indirect block pointers (legacy)
            ptrs = struct.unpack_from("<15I", raw, 40)
            for i, p in enumerate(ptrs[:12]):
                if p:
                    yield i, p, 1
            return
        data = raw[40:40 + 60]
        magic, entries, maxe, depth = struct.unpack_from("<HHHH", data, 0)
        if magic != 0xF30A:
            return
        def walk(buf, depth):
            magic, entries, maxe, d = struct.unpack_from("<HHHH", buf, 0)
            for i in range(entries):
                off = 12 + i * 12
                if d == 0:
                    lb, ln, hi, lo = struct.unpack_from("<IHHI", buf, off)
                    yield lb, (hi << 32) | lo, ln if ln <= 32768 else 32768
                else:
                    lb, leaf_lo, leaf_hi = struct.unpack_from("<IIH", buf, off)
                    yield from walk(self.read_block((leaf_hi << 32) | leaf_lo), d - 1)
        yield from walk(data, depth)

    def read_file(self, ino, size):
        raw = self.inode(ino)
        bs = self.bs
        out = bytearray(size)
        maxblk = (size + bs - 1) // bs
        for lb, pb, ln in self.extents(raw, size):
            unwritten = False
            if ln > 32768:
                # Unwritten extent: data is all zeroes.
                ln -= 32768
                unwritten = True
            if lb >= maxblk:
                continue
            n = min(ln, maxblk - lb)
            start = lb * bs
            if start >= size:
                continue
            if unwritten:
                chunk = b"\x00" * (n * bs)
            else:
                chunk = self.read_block(pb, n)
            end = min(start + len(chunk), size)
            out[start:end] = chunk[:end - start]
        return bytes(out)

    def lookup(self, path):
        ino = 2
        for part in [p for p in path.split("/") if p]:
            size, raw = self.inode_size(ino)
            if not (struct.unpack_from("<H", raw, 0)[0] & 0x4000):
                return None
            data = self.read_file(ino, size)
            found = None
            pos = 0
            while pos + 8 <= len(data):
                e_ino, rec, name_len, ftype = struct.unpack_from("<IHBB", data, pos)
                if rec == 0:
                    break
                name = data[pos + 8:pos + 8 + name_len].decode("utf-8", "replace")
                if e_ino and name == part:
                    found = e_ino
                    break
                pos += rec
            if not found:
                return None
            ino = found
        return ino

    def listdir(self, path):
        ino = self.lookup(path)
        if not ino:
            return []
        size, raw = self.inode_size(ino)
        data = self.read_file(ino, size)
        out = []
        pos = 0
        while pos + 8 <= len(data):
            e_ino, rec, name_len, ftype = struct.unpack_from("<IHBB", data, pos)
            if rec == 0:
                break
            name = data[pos + 8:pos + 8 + name_len].decode("utf-8", "replace")
            if e_ino and name not in (".", ".."):
                out.append((name, e_ino, ftype))
            pos += rec
        return out


def main():
    img, cmd = sys.argv[1], sys.argv[2]
    fs = Ext4(img)
    print("block_size=%d inodes=%d blocks=%d ipg=%d inode_size=%d" %
          (fs.bs, fs.inodes, fs.blocks, fs.ipg, fs.isize))
    if cmd == "ls":
        for name, ino, ftype in fs.listdir(sys.argv[3]):
            print("%8d %s %s" % (ino, "d" if ftype == 2 else "-", name))
    elif cmd == "cat":
        ino = fs.lookup(sys.argv[3])
        if not ino:
            raise SystemExit("not found: " + sys.argv[3])
        size, _ = fs.inode_size(ino)
        data = fs.read_file(ino, size)
        open(sys.argv[4], "wb").write(data)
        print("wrote %d bytes" % len(data))
    elif cmd == "stat":
        ino = fs.lookup(sys.argv[3])
        if not ino:
            raise SystemExit("not found")
        size, raw = fs.inode_size(ino)
        mode = struct.unpack_from("<H", raw, 0)[0]
        print("ino=%d size=%d mode=%o" % (ino, size, mode))


if __name__ == "__main__":
    main()
