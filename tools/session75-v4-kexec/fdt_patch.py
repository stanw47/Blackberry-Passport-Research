#!/usr/bin/env python3
"""Add/update /chosen properties in a DTB (host-side).

Usage:
  fdt_patch.py in.dtb out.dtb --bootargs "..." \
      [--initrd-start 0x...] [--initrd-end 0x...]

If the initrd values are placeholders, the on-device handoff tool overwrites the
same 4-byte values in place after it allocates the real physical addresses.
"""
import argparse
import struct
import sys

FDT_MAGIC = 0xd00dfeed
FDT_BEGIN_NODE = 1
FDT_END_NODE = 2
FDT_PROP = 3
FDT_NOP = 4
FDT_END = 9


def be32(d, off):
    return struct.unpack_from(">I", d, off)[0]


def align4(n):
    return (n + 3) & ~3


class Node:
    def __init__(self, name):
        self.name = name
        self.props = []      # list[(name, bytes)]
        self.children = []

    def get(self, name):
        for n, v in self.props:
            if n == name:
                return v
        return None

    def set(self, name, value):
        for i, (n, _) in enumerate(self.props):
            if n == name:
                self.props[i] = (name, value)
                return
        self.props.append((name, value))


def parse(d):
    magic, total, off_struct, off_strings, off_rsvmap, version, last_comp, \
        boot_cpuid, size_strings, size_struct = struct.unpack_from(">10I", d, 0)
    if magic != FDT_MAGIC:
        raise ValueError("not a DTB (magic %08x)" % magic)

    def cstr(base):
        end = d.index(b"\0", base)
        return d[base:end].decode()

    dummy = Node("")
    stack = [dummy]
    i = off_struct
    end = off_struct + size_struct
    while i < end:
        tok = be32(d, i)
        i += 4
        if tok == FDT_BEGIN_NODE:
            j = d.index(b"\0", i)
            node = Node(d[i:j].decode())
            stack[-1].children.append(node)
            stack.append(node)
            i = align4(j + 1)
        elif tok == FDT_END_NODE:
            stack.pop()
        elif tok == FDT_PROP:
            ln, nameoff = struct.unpack_from(">II", d, i)
            i += 8
            val = d[i:i + ln]
            i = align4(i + ln)
            stack[-1].props.append((cstr(off_strings + nameoff), val))
        elif tok == FDT_NOP:
            pass
        elif tok == FDT_END:
            break
        else:
            raise ValueError("bad FDT token %d at %x" % (tok, i - 4))
    return dummy.children[0]


def serialize(root):
    strings = bytearray()
    stroff = {}

    def st(name):
        if name not in stroff:
            stroff[name] = len(strings)
            strings.extend(name.encode() + b"\0")
        return stroff[name]

    body = bytearray()

    def emit(node):
        body.extend(struct.pack(">I", FDT_BEGIN_NODE))
        body.extend(node.name.encode() + b"\0")
        while len(body) & 3:
            body.append(0)
        for name, val in node.props:
            body.extend(struct.pack(">III", FDT_PROP, len(val), st(name)))
            body.extend(val)
            while len(body) & 3:
                body.append(0)
        for child in node.children:
            emit(child)
        body.extend(struct.pack(">I", FDT_END_NODE))

    emit(root)
    body.extend(struct.pack(">I", FDT_END))

    off_rsvmap = 0x28
    off_struct = off_rsvmap + 16          # one empty reserve-map terminator pair
    off_strings = off_struct + len(body)
    total = off_strings + len(strings)

    out = bytearray(total)
    struct.pack_into(">10I", out, 0, FDT_MAGIC, total, off_struct, off_strings,
                     off_rsvmap, 17, 16, 0, len(strings), len(body))
    # reserve map: two zero u64s (terminator)
    out[off_struct:off_struct + len(body)] = body
    out[off_strings:] = strings
    return bytes(out)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("inp")
    ap.add_argument("out")
    ap.add_argument("--bootargs")
    ap.add_argument("--initrd-start")
    ap.add_argument("--initrd-end")
    ap.add_argument("--mem-base", default="0")
    ap.add_argument("--mem-size")
    ap.add_argument("--ramconsole", action="store_true")
    ap.add_argument("--rc-base", default="0x3F000000")
    ap.add_argument("--rc-size", default="0x200000")
    a = ap.parse_args()

    root = parse(open(a.inp, "rb").read())
    chosen = next((c for c in root.children if c.name == "chosen"), None)
    if chosen is None:
        chosen = Node("chosen")
        root.children.append(chosen)

    mem = next((c for c in root.children if c.name == "memory" or c.name.startswith("memory@")), None)
    if a.mem_size is not None:
        if mem is None:
            mem = Node("memory")
            root.children.append(mem)
        mem.set("reg", struct.pack(">II", int(a.mem_base, 0), int(a.mem_size, 0)))
        mem.set("device_type", b"memory\x00")

    if a.ramconsole:
        def find_named(node, name):
            if node.name == name:
                return node
            for c in node.children:
                r = find_named(c, name)
                if r is not None:
                    return r
            return None

        rc = find_named(root, "ram_console")
        if rc is None:
            soc = next((c for c in root.children if c.name == "soc"), None)
            rc = Node("ram_console")
            (soc.children if soc is not None else root.children).append(rc)
        rc.set("compatible", b"ram_console\x00")
        rc.set("reg", struct.pack(">II", int(a.rc_base, 0), int(a.rc_size, 0)))
        rc.set("record-size", struct.pack(">I", 0x10000))
        rc.set("console-size", struct.pack(">I", 0x100000))
        rc.set("ftrace-size", struct.pack(">I", 0))
        rc.set("pmsg-size", struct.pack(">I", 0))

    if a.bootargs is not None:
        chosen.set("bootargs", a.bootargs.encode() + b"\0")
    if a.initrd_start is not None:
        chosen.set("linux,initrd-start", struct.pack(">I", int(a.initrd_start, 0)))
    if a.initrd_end is not None:
        chosen.set("linux,initrd-end", struct.pack(">I", int(a.initrd_end, 0)))

    blob = serialize(root)
    open(a.out, "wb").write(blob)
    print("wrote %s (%d bytes)" % (a.out, len(blob)))

    # verify
    ch = next((c for c in parse(blob).children if c.name == "chosen"), None)
    if ch:
        for name, val in ch.props:
            print("  %-24s %s" % (name, val[:80]))


if __name__ == "__main__":
    main()

