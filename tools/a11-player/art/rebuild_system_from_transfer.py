import os
import struct

tl = r"F:\FLASH-AFTER-REPAIR\lineage-18.1-20250101-UNOFFICIAL-wseries\system.transfer.list"
dat = r"F:\FLASH-AFTER-REPAIR\system.new.dat"
out = r"F:\FLASH-AFTER-REPAIR\system.img"
BS = 4096

if os.path.exists(out):
    print("exists", os.path.getsize(out))
    raise SystemExit(0)

lines = [l.strip() for l in open(tl) if l.strip()]
total = int(lines[1])
cmds = []
for l in lines[4:]:
    cmd, rest = l.split(" ", 1)
    nums = [int(x) for x in rest.split(",")]
    cnt = nums[0]
    vals = nums[1:]
    assert len(vals) == cnt, (l[:60], cnt, len(vals))
    ranges = [(vals[i], vals[i + 1]) for i in range(0, len(vals), 2)]
    cmds.append((cmd, ranges))

src = open(dat, "rb")
dst = open(out, "wb")
dst.truncate(total * BS)
src_pos = 0
written = 0
zeroed = 0
erased = 0
for ci, (cmd, ranges) in enumerate(cmds):
    if cmd == "new":
        for start, end in ranges:
            n = (end - start) * BS
            src.seek(src_pos * BS)
            chunk = src.read(n)
            if len(chunk) != n:
                raise SystemExit("short read at cmd %d src %d want %d got %d" % (ci, src_pos, n, len(chunk)))
            dst.seek(start * BS)
            dst.write(chunk)
            src_pos += (end - start)
            written += end - start
    elif cmd == "zero":
        for start, end in ranges:
            dst.seek(start * BS)
            remaining = (end - start) * BS
            block = b"\x00" * (1 << 20)
            while remaining:
                n = min(remaining, len(block))
                dst.write(block[:n])
                remaining -= n
            zeroed += end - start
    elif cmd == "erase":
        for start, end in ranges:
            erased += end - start
    else:
        raise SystemExit("unknown cmd " + cmd)
    if (ci + 1) % 50 == 0:
        print("cmd", ci + 1, "src_pos", src_pos, "written", written)
dst.flush()
dst.close()
src.close()
print("done src_pos", src_pos, "written", written, "zeroed", zeroed, "erased", erased, "total", total)
print("size", os.path.getsize(out))
