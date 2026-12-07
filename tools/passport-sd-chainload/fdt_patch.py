#!/usr/bin/env python3
"""Minimal FDT editor for the Passport wolverine DTB.

Adds/replaces /chosen bootargs, linux,initrd-start and linux,initrd-end.
No external dtc needed.
"""
import struct
import sys

FDT_MAGIC = 0xD00DFEED
BEGIN_NODE, END_NODE, PROP, NOP, END = 1, 2, 3, 4, 9


class Node:
    def __init__(self, name):
        self.name = name
        self.props = []
        self.children = []


def parse(path):
    data = open(path, 'rb').read()
    magic, totalsize, off_struct, off_strings, off_rsv, version, last_comp, boot_cpuid, size_strings, size_struct = \
        struct.unpack_from('>10I', data, 0)
    if magic != FDT_MAGIC:
        raise SystemExit('not a DTB: %s' % path)
    strings = data[off_strings:off_strings + size_strings]
    struct_data = data[off_struct:off_struct + size_struct]
    rsv = data[off_rsv:off_struct]  # header -> rsvmap -> padding -> struct

    def string_at(off):
        end = strings.find(b'\0', off)
        return strings[off:end].decode('ascii')

    pos = 0
    def read_u32():
        nonlocal pos
        v = struct.unpack_from('>I', struct_data, pos)[0]
        pos += 4
        return v

    def read_name():
        nonlocal pos
        end = struct_data.find(b'\0', pos)
        name = struct_data[pos:end].decode('ascii')
        pos = (end + 4) & ~3
        return name

    def parse_node():
        nonlocal pos
        token = read_u32()
        if token != BEGIN_NODE:
            raise SystemExit('expected BEGIN_NODE at %#x, got %#x' % (pos - 4, token))
        node = Node(read_name())
        while True:
            token = read_u32()
            if token == PROP:
                length = read_u32()
                nameoff = read_u32()
                value = struct_data[pos:pos + length]
                pos = (pos + length + 3) & ~3
                node.props.append((string_at(nameoff), value))
            elif token == BEGIN_NODE:
                pos -= 4
                node.children.append(parse_node())
            elif token == END_NODE:
                return node
            elif token == NOP:
                continue
            elif token == END:
                pos -= 4
                return node
            else:
                raise SystemExit('bad token %#x at %#x' % (token, pos - 4))

    root = parse_node()
    return data, root, rsv, version, last_comp, boot_cpuid


def emit(root, rsv, version, last_comp, boot_cpuid):
    # Build string table with all property names.
    names = {}
    strings = bytearray()
    def nameoff(n):
        if n not in names:
            names[n] = len(strings)
            strings.extend(n.encode('ascii') + b'\0')
        return names[n]

    # Ensure all names are registered before emitting.
    def collect(node):
        for k, _ in node.props:
            nameoff(k)
        for c in node.children:
            collect(c)
    collect(root)

    body = bytearray()
    def pad4():
        while len(body) & 3:
            body.append(0)

    def emit_node(node):
        body.extend(struct.pack('>I', BEGIN_NODE))
        body.extend(node.name.encode('ascii') + b'\0')
        pad4()
        for k, v in node.props:
            body.extend(struct.pack('>III', PROP, len(v), names[k]))
            body.extend(v)
            pad4()
        for c in node.children:
            emit_node(c)
        body.extend(struct.pack('>I', END_NODE))

    emit_node(root)
    body.extend(struct.pack('>I', END))
    pad4()

    header_len = 40
    off_rsv = header_len
    # rsv was captured from old off_rsv to off_struct; it includes the terminator.
    if len(rsv) < 16:
        rsv = b'\0' * 16
    off_struct = off_rsv + len(rsv)
    off_strings = off_struct + len(body)
    total = off_strings + len(strings)
    hdr = struct.pack('>10I', FDT_MAGIC, total, off_struct, off_strings, off_rsv,
                      version, last_comp, boot_cpuid, len(strings), len(body))
    return hdr + rsv + bytes(body) + bytes(strings)


def find_child(node, name):
    for c in node.children:
        if c.name == name:
            return c
    c = Node(name)
    node.children.append(c)
    return c


def set_prop(node, name, value):
    for i, (k, _) in enumerate(node.props):
        if k == name:
            node.props[i] = (name, value)
            return
    node.props.append((name, value))


def set_memory(root, ranges):
    """The bootloader normally fills the /memory reg placeholder with the
    board's DDR map.  HaRET hands the kernel the DTB directly, so do it here.
    The Passport's BB10 syspage (pidin syspage=asinfo) shows:
      0x00000000-0x5fffffff  ram
      0x80000000-0xdfffffff  ram
    i.e. 3 GiB in two banks with a 512 MiB hole at 0x60000000-0x7fffffff.
    """
    mem = find_child(root, 'memory')
    value = b''.join(struct.pack('>II', base, size) for base, size in ranges)
    set_prop(mem, 'reg', value)
    return mem


def main():
    src = sys.argv[1] if len(sys.argv) > 1 else r'F:\Passport-SD-Build\dtb-wolverine-v5-sd.dtb'
    dst = sys.argv[2] if len(sys.argv) > 2 else r'F:\Passport-SD-Build\dtb-wolverine-v5-sd-boot.dtb'
    cmdline = ('androidboot.hardware=qcom user_debug=31 msm_rtb.filter=0x3b7 '
               'ehci-hcd.park=3 androidboot.bootdevice=msm_sdcc.2 '
               'androidboot.selinux=permissive buildvariant=userdebug '
               'console=tty0 loglevel=8 ignore_loglevel')
    data, root, rsv, version, last_comp, boot_cpuid = parse(src)
    chosen = find_child(root, 'chosen')
    set_prop(chosen, 'bootargs', cmdline.encode('ascii') + b'\0')
    set_prop(chosen, 'linux,initrd-start', struct.pack('>I', 0x01000000))
    set_prop(chosen, 'linux,initrd-end', struct.pack('>I', 0x010D466E))
    mem_ranges = [(0x00000000, 0x60000000), (0x80000000, 0x60000000)]
    set_memory(root, mem_ranges)
    out = emit(root, rsv, version, last_comp, boot_cpuid)
    open(dst, 'wb').write(out)
    print('wrote %s (%d bytes), chosen props: %s' % (
        dst, len(out), ', '.join(k for k, _ in chosen.props)))
    print('memory: %s' % ', '.join('%#x+%#x' % r for r in mem_ranges))


if __name__ == '__main__':
    main()
