#!/usr/bin/env python3
"""Reconstruct an ext4 image from an Android block OTA.

Format used by this build's transfer list:
  <version>
  <total blocks>
  ...
  new   <n>,<start>,<end>,<start>,<end>,...   (half-open [start,end))
  zero  <n>,<start>,<end>,...
  erase <n>,<start>,<end>,...

Usage: sdat2img.py <system.new.dat[.br]> <system.transfer.list> <out.img>
"""
import os
import sys

BLOCK = 4096


def stream_decompress(src, dst):
    import brotli
    dec = brotli.Decompressor()
    n_in = n_out = 0
    with open(src, "rb") as fi, open(dst, "wb") as fo:
        while True:
            chunk = fi.read(1 << 20)
            if not chunk:
                break
            n_in += len(chunk)
            out = dec.process(chunk)
            fo.write(out)
            n_out += len(out)
    sys.stderr.write("brotli: %d -> %d bytes\n" % (n_in, n_out))


def ranges_of(vals):
    return [(vals[i], vals[i + 1]) for i in range(0, len(vals) - 1, 2)]


def main():
    dat_path, tl_path, out_path = sys.argv[1], sys.argv[2], sys.argv[3]
    if dat_path.endswith(".br"):
        flat = dat_path[:-3]
        if not os.path.exists(flat) or os.path.getsize(flat) == 0:
            stream_decompress(dat_path, flat)
        dat_path = flat

    lines = [l.strip() for l in open(tl_path, encoding="utf-8", errors="replace") if l.strip()]
    total_blocks = int(lines[1])
    size = total_blocks * BLOCK
    sys.stderr.write("transfer-list v%s, %d blocks (%.1f MiB)\n" %
                     (lines[0], total_blocks, size / 1048576))

    zero = b"\x00" * BLOCK
    written = 0
    with open(dat_path, "rb") as dat, open(out_path, "wb") as out:
        out.truncate(size)
        for line in lines[2:]:
            if " " not in line:
                continue
            cmd, rest = line.split(" ", 1)
            nums = [int(x) for x in rest.split(",") if x]
            rs = ranges_of(nums[1:])
            if cmd == "new":
                for a, b in rs:
                    for blk in range(a, b):
                        chunk = dat.read(BLOCK)
                        if len(chunk) != BLOCK:
                            sys.stderr.write("dat exhausted at dest block %d\n" % blk)
                            out.close()
                            return
                        out.seek(blk * BLOCK)
                        out.write(chunk)
                        written += 1
            elif cmd in ("zero", "erase"):
                for a, b in rs:
                    for blk in range(a, b):
                        out.seek(blk * BLOCK)
                        out.write(zero)
    sys.stderr.write("wrote %s (%.2f GiB), %d data blocks\n" %
                     (out_path, size / 1073741824, written))


if __name__ == "__main__":
    main()
