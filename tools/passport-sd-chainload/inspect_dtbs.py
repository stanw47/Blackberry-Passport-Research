import glob
import os
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import fdt_patch

BUILD = r'F:\Passport-SD-Build'


def root_prop(root, name):
    for k, v in root.props:
        if k == name:
            return v.rstrip(b'\0').decode('ascii', 'replace')
    return None


def child(node, name):
    for c in node.children:
        if c.name == name:
            return c
    return None


def prop(node, name):
    for k, v in node.props:
        if k == name:
            return v
    return None


print('=== DTBs ===')
for path in sorted(glob.glob(os.path.join(BUILD, '*.dtb'))):
    try:
        data, root, rsv, ver, last, cpu = fdt_patch.parse(path)
        model = root_prop(root, 'model')
        compat = root_prop(root, 'compatible')
        mem = child(root, 'memory')
        reg = prop(mem, 'reg') if mem is not None else None
        mems = ''
        if reg:
            for i in range(0, len(reg) - 7, 8):
                base, size = struct.unpack_from('>II', reg, i)
                mems += ' %#x+%#x' % (base, size)
        print('%-52s %8d  model=%s' % (os.path.basename(path), len(data), model))
        print('    compatible=%s' % compat)
        print('    memory=%s' % (mems or '(none)'))
    except Exception as e:
        print('%-52s ERROR %s' % (os.path.basename(path), e))

print()
print('=== boot.img header ===')
boot = os.path.join(BUILD, 'boot.img')
if os.path.exists(boot):
    with open(boot, 'rb') as f:
        hdr = f.read(2048)
    magic = hdr[:8]
    (kernel_size, kernel_addr, ramdisk_size, ramdisk_addr, second_size, second_addr,
     tags_addr, page_size, header_version, os_version) = struct.unpack_from('<10I', hdr, 8)
    board = hdr[48:64].split(b'\0')[0].decode('ascii', 'replace')
    cmdline = hdr[64:576].split(b'\0')[0].decode('ascii', 'replace')
    print('magic=%r file=%d' % (magic, os.path.getsize(boot)))
    print('kernel  size=%d addr=%#x' % (kernel_size, kernel_addr))
    print('ramdisk size=%d addr=%#x' % (ramdisk_size, ramdisk_addr))
    print('second  size=%d addr=%#x' % (second_size, second_addr))
    print('tags    addr=%#x page=%d hdrver=%d os=%#x' % (tags_addr, page_size, header_version, os_version))
    print('board=%r' % board)
    print('cmdline=%r' % cmdline)
else:
    print('boot.img not found')

print()
print('=== zImage header ===')
z = os.path.join(BUILD, 'zImage')
if os.path.exists(z):
    with open(z, 'rb') as f:
        d = f.read(0x40)
    print('first insn %08x  magic %08x' % (struct.unpack_from('<I', d, 0)[0],
                                           struct.unpack_from('<I', d, 0x24)[0]))
    start, end, flags = struct.unpack_from('<3I', d, 0x28)
    print('header start=%#x end=%#x flags=%#x' % (start, end, flags))
    print('size=%d' % os.path.getsize(z))
else:
    print('zImage not found')
