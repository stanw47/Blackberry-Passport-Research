#!/usr/bin/env python3
"""Convert Android packed relocations into a standard ARM REL table for QNX.

QNX 8.0's ldqnx applies neither DT_ANDROID_REL (APS2) nor DT_ANDROID_RELR.
Stock Android 11 libraries keep symbolic relocations (ABS32 / GLOB_DAT) in
APS2 and every relative pointer (vtables, init_array, .data.rel.ro) in the
Android RELR stream.

The converter:
  * decodes APS2 exactly like bionic's AndroidRelocationIterator
    (offsets/addends are deltas, r_info is absolute when not grouped),
  * decodes RELR (explicit base words + 31-bit bitmaps),
  * folds both into one sorted Elf32_Rel table (RELR entries become
    R_ARM_RELATIVE),
  * puts the table in a new page-aligned PT_LOAD made from the unused PT_NOTE
    (or PT_ARM_EXIDX) program header.  Extending an existing segment is wrong
    when a trailing BSS PT_LOAD exists: the extension overlaps the BSS virtual
    range and QNX rejects the load with ENOMEM,
  * retags the dynamic entries:
        APS2 present : DT_ANDROID_REL->DT_REL, DT_ANDROID_RELSZ->DT_RELSZ,
                       DT_ANDROID_RELRSZ=0
        RELR only    : DT_ANDROID_RELR->DT_REL, DT_ANDROID_RELRSZ->DT_RELSZ,
                       DT_ANDROID_RELRENT->DT_RELENT

Usage: fix_android_relocs.py <in.so> <out.so>
"""
import struct
import sys

PT_LOAD = 1
PT_DYNAMIC = 2
PT_NOTE = 4
PT_ARM_EXIDX = 0x70000001
DT_REL = 17
DT_RELSZ = 18
DT_RELENT = 19
DT_ANDROID_REL = 0x6000000F
DT_ANDROID_RELSZ = 0x60000010
DT_ANDROID_RELR = 0x6FFFE000
DT_ANDROID_RELRSZ = 0x6FFFE001
DT_ANDROID_RELRENT = 0x6FFFE003
R_ARM_RELATIVE = 23

G_INFO = 1
G_OFF = 2
G_ADD = 4
H_ADD = 8


def align(x, a):
    return (x + a - 1) & ~(a - 1)


def sleb(d, o):
    r = 0
    s = 0
    while True:
        b = d[o]
        o += 1
        r |= (b & 0x7F) << s
        s += 7
        if not (b & 0x80):
            if b & 0x40:
                r -= (1 << s)
            return r, o


def aps2_decode(d, off, size):
    blob = d[off:off + size]
    if blob[:4] != b"APS2":
        raise ValueError("not APS2: %r" % blob[:4])
    o = 4
    total, o = sleb(blob, o)
    initial, o = sleb(blob, o)
    offset = initial
    info = 0
    addend = 0
    out = []
    while len(out) < total:
        cnt, o = sleb(blob, o)
        flags, o = sleb(blob, o)
        delta = 0
        if flags & G_OFF:
            delta, o = sleb(blob, o)
        if flags & G_INFO:
            info, o = sleb(blob, o)
        add_delta = 0
        if (flags & H_ADD) and (flags & G_ADD):
            add_delta, o = sleb(blob, o)
        for _ in range(cnt):
            if flags & G_OFF:
                offset += delta
            else:
                v, o = sleb(blob, o)
                offset += v
            if not (flags & G_INFO):
                # bionic assigns r_info absolutely (only offsets are deltas)
                info, o = sleb(blob, o)
            if flags & H_ADD:
                if flags & G_ADD:
                    addend += add_delta
                else:
                    v, o = sleb(blob, o)
                    addend += v
            out.append((offset & 0xFFFFFFFF, info & 0xFFFFFFFF))
    return out


def relr_decode(d, off, size):
    blob = d[off:off + size]
    out = []
    base = 0
    i = 0
    while i + 4 <= len(blob):
        v = struct.unpack_from("<I", blob, i)[0]
        i += 4
        if (v & 1) == 0:
            base = v
            out.append(base)
        else:
            for b in range(31):
                if v & (2 << b):
                    out.append(base + 4 * (b + 1))
            base += 4 * 31
    return out


def main(src, dst):
    d = bytearray(open(src, "rb").read())
    if d[:4] != b"\x7fELF" or d[4] != 1:
        print("not ELF32")
        return 1
    e_phoff = struct.unpack_from("<I", d, 0x1C)[0]
    e_phentsize = struct.unpack_from("<H", d, 0x2A)[0]
    e_phnum = struct.unpack_from("<H", d, 0x2C)[0]

    loads = []
    phdr_all = []
    dyn_ph = None
    for i in range(e_phnum):
        off = e_phoff + i * e_phentsize
        p_type = struct.unpack_from("<I", d, off)[0]
        phdr_all.append((off, p_type))
        p_offset, p_vaddr, p_paddr, p_filesz, p_memsz, p_flags, p_align = \
            struct.unpack_from("<IIIIIII", d, off + 4)
        if p_type == PT_LOAD:
            loads.append((off, p_offset, p_vaddr, p_filesz, p_memsz))
        elif p_type == PT_DYNAMIC:
            dyn_ph = (off, p_offset, p_vaddr, p_filesz, p_memsz)

    if not dyn_ph:
        print("no PT_DYNAMIC")
        return 1

    def v2f(va):
        for _, p_offset, p_vaddr, p_filesz, _ in loads:
            if p_vaddr <= va < p_vaddr + p_filesz:
                return p_offset + (va - p_vaddr)
        raise ValueError("va 0x%x not in a PT_LOAD" % va)

    dyn_off, dyn_va, dyn_filesz = dyn_ph[1], dyn_ph[2], dyn_ph[3]
    tags = {}
    o = dyn_off
    end = dyn_off + dyn_filesz
    while o + 8 <= end:
        tag, val = struct.unpack_from("<iI", d, o)
        if tag == 0:
            break
        tags.setdefault(tag, []).append((o, val))
        o += 8

    def first(tag):
        return tags.get(tag, [(None, 0)])[0]

    rel_pos, rel_off = first(DT_ANDROID_REL)
    sz_pos, rel_sz = first(DT_ANDROID_RELSZ)
    relr_pos, relr_off = first(DT_ANDROID_RELR)
    relrsz_pos, relr_sz = first(DT_ANDROID_RELRSZ)
    relrent_pos, _ = first(DT_ANDROID_RELRENT)

    if not (rel_off and rel_sz) and not (relr_off and relr_sz):
        print("no Android packed relocations")
        return 1

    rels = []
    if rel_off and rel_sz:
        rels.extend(aps2_decode(d, v2f(rel_off), rel_sz))
    if relr_off and relr_sz:
        for addr in relr_decode(d, v2f(relr_off), relr_sz):
            rels.append((addr, R_ARM_RELATIVE))

    # merge duplicates (an offset may appear in both streams), APS2 first
    seen = {}
    for off, info in rels:
        seen.setdefault(off, info)
    rels = sorted(seen.items())
    table = b"".join(struct.pack("<II", o, i) for o, i in rels)

    # New page-aligned PT_LOAD for the table.
    max_va_end = max(l[2] + l[4] for l in loads)
    new_off = align(len(d), 0x1000)
    if new_off > len(d):
        d.extend(b"\0" * (new_off - len(d)))
    new_va = align(max_va_end, 0x1000)
    d.extend(table)
    slot = None
    for off, p_type in phdr_all:
        if p_type == PT_NOTE:
            slot = off
            break
    if slot is None:
        for off, p_type in phdr_all:
            if p_type == PT_ARM_EXIDX:
                slot = off
                break
    if slot is None:
        print("no spare program header for REL table")
        return 1
    struct.pack_into("<IIIIIIII", d, slot, PT_LOAD, new_off, new_va, new_va,
                     len(table), len(table), 4, 0x1000)

    # Retag dynamic entries to standard REL.
    if rel_pos is not None and sz_pos is not None:
        struct.pack_into("<iI", d, rel_pos, DT_REL, new_va)
        struct.pack_into("<iI", d, sz_pos, DT_RELSZ, len(table))
        if relrsz_pos is not None:
            struct.pack_into("<iI", d, relrsz_pos, DT_ANDROID_RELRSZ, 0)
    else:
        struct.pack_into("<iI", d, relr_pos, DT_REL, new_va)
        struct.pack_into("<iI", d, relrsz_pos, DT_RELSZ, len(table))
        if relrent_pos is not None:
            struct.pack_into("<iI", d, relrent_pos, DT_RELENT, 8)

    open(dst, "wb").write(d)
    print("converted %d relocs -> DT_REL at va=0x%x len=%d" %
          (len(rels), new_va, len(table)))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1], sys.argv[2]))
