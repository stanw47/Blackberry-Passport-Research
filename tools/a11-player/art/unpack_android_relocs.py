#!/usr/bin/env python3
"""Unpack Android packed relocations (APS2 + RELR) into a standard ELF32
DT_REL table that QNX's loader understands.

Android 11 libs carry DT_ANDROID_REL (APS2) and DT_ANDROID_RELR instead of
DT_REL.  QNX ignores both, so .init_array and all data pointers stay
unrelocated (observed: libc++.so calls raw offset 0x48514 and dies).

What this does, per library:
  1. decode APS2 (sleb128 groups) and RELR into (r_offset, r_info) pairs;
  2. append an 8-byte-per-entry REL table at a page-aligned file/vaddr;
  3. repurpose PT_NOTE as a PT_LOAD covering that table;
  4. retag DT_ANDROID_REL/RELSZ as DT_REL/DT_RELSZ and point them at it.

Usage: unpack_android_relocs.py <in.so> <out.so> [...]
"""
import os
import struct
import sys

PT_LOAD = 1
PT_NOTE = 4
PT_ARM_EXIDX = 0x70000001
PT_GNU_EH_FRAME = 0x6474E550
PT_GNU_RELRO = 0x6474E552

DT_NULL = 0
DT_REL = 17
DT_RELSZ = 18
DT_RELENT = 19
DT_ANDROID_REL = 0x6000000F
DT_ANDROID_RELSZ = 0x60000010
DT_ANDROID_RELA = 0x60000011
DT_ANDROID_RELASZ = 0x60000012
DT_ANDROID_RELR = 0x6FFFE000
DT_ANDROID_RELRSZ = 0x6FFFE001
DT_ANDROID_RELRENT = 0x6FFFE003

R_ARM_RELATIVE = 23
PAGE = 0x1000


def align_up(v, a=PAGE):
    return (v + a - 1) & ~(a - 1)


def sleb128(data, pos):
    result = 0
    shift = 0
    while True:
        b = data[pos]
        pos += 1
        result |= (b & 0x7F) << shift
        shift += 7
        if not (b & 0x80):
            break
    if shift < 32 and (b & 0x40):
        result -= 1 << shift
    return result & 0xFFFFFFFF, pos


def decode_aps2(data, off, size):
    """Return list of (r_offset, r_info) from an APS2 REL blob.

    Exact Android 11 format (bionic linker_reloc_iterators.h):
      total_relocs, initial_r_offset,
      then groups of: group_size, group_flags, [grouped delta], [grouped info],
      and per relocation: [delta], [r_info].
    """
    if data[off:off + 4] != b"APS2":
        raise ValueError("bad APS2 magic at %#x" % off)
    pos = off + 4
    end = off + size
    num_relocs, pos = sleb128(data, pos)
    r_offset, pos = sleb128(data, pos)
    out = []
    groups = 0
    while len(out) < num_relocs and pos < end:
        group_size, pos = sleb128(data, pos)
        group_flags, pos = sleb128(data, pos)
        group_offset_delta = 0
        group_info = 0
        if group_flags & 2:      # GROUPED_BY_OFFSET_DELTA
            group_offset_delta, pos = sleb128(data, pos)
        if group_flags & 1:      # GROUPED_BY_INFO
            group_info, pos = sleb128(data, pos)
        if group_flags & 8:      # REL has no addends; this would be corrupt
            raise ValueError("APS2 REL carries an addend flag at %#x" % pos)
        for _ in range(group_size):
            if not (group_flags & 2):
                group_offset_delta, pos = sleb128(data, pos)
            r_offset = (r_offset + group_offset_delta) & 0xFFFFFFFF
            if not (group_flags & 1):
                group_info, pos = sleb128(data, pos)
            out.append((r_offset, group_info & 0xFFFFFFFF))
            if pos > end:
                raise ValueError("APS2 item past end at %#x (group %d)" % (pos, groups))
        groups += 1
    if len(out) != num_relocs:
        raise ValueError("APS2 decoded %d of %d relocs" % (len(out), num_relocs))
    print("    APS2: %d relocs in %d groups" % (num_relocs, groups))
    return out


def decode_relr(data, off, size):
    """Return list of (r_offset, R_ARM_RELATIVE) from an Android RELR table."""
    n = size // 4
    entries = struct.unpack_from("<%dI" % n, data, off)
    out = []
    r_offset = 0
    for e in entries:
        if (e & 1) == 0:
            r_offset = e
            out.append((r_offset, R_ARM_RELATIVE))
            r_offset += 4
        else:
            for j in range(31):
                if e & (2 << j):
                    out.append((r_offset + j * 4, R_ARM_RELATIVE))
            r_offset += 31 * 4
    return out


def patch(src, dst):
    data = bytearray(open(src, "rb").read())
    if data[:4] != b"\x7fELF" or data[4] != 1 or data[5] != 1:
        raise SystemExit("%s: not little-endian ELF32" % src)
    e_phoff = struct.unpack_from("<I", data, 0x1C)[0]
    e_phentsize = struct.unpack_from("<H", data, 0x2A)[0]
    e_phnum = struct.unpack_from("<H", data, 0x2C)[0]

    def ph(i):
        return e_phoff + i * e_phentsize

    dyn_off = dyn_sz = None
    loads = []
    note_ph = None
    fallback_ph = None
    for i in range(e_phnum):
        o = ph(i)
        p_type = struct.unpack_from("<I", data, o)[0]
        if p_type == PT_LOAD:
            p_vaddr = struct.unpack_from("<I", data, o + 8)[0]
            p_memsz = struct.unpack_from("<I", data, o + 20)[0]
            loads.append((p_vaddr, p_memsz))
        elif p_type == 2:  # PT_DYNAMIC
            dyn_off, dyn_sz = struct.unpack_from("<II", data, o + 4)[0], struct.unpack_from("<I", data, o + 16)[0]
        elif p_type == PT_NOTE and note_ph is None:
            note_ph = o
        elif p_type in (PT_ARM_EXIDX, PT_GNU_EH_FRAME) and fallback_ph is None:
            fallback_ph = o
    if dyn_off is None or not loads:
        raise SystemExit("%s: no PT_DYNAMIC/PT_LOAD" % src)

    relocs = []
    rel_tag = relsz_tag = None
    relr_tag = relrsz_tag = None
    relrent_off = None
    rela = False
    for o in range(dyn_off, dyn_off + dyn_sz, 8):
        tag, val = struct.unpack_from("<II", data, o)
        if tag == DT_NULL:
            break
        if tag == DT_ANDROID_REL:
            rel_tag = (o, val)
        elif tag == DT_ANDROID_RELSZ:
            relsz_tag = (o, val)
        elif tag == DT_ANDROID_RELA:
            rela = True
            rel_tag = (o, val)
        elif tag == DT_ANDROID_RELASZ:
            relsz_tag = (o, val)
        elif tag == DT_ANDROID_RELR:
            relr_tag = (o, val)
        elif tag == DT_ANDROID_RELRSZ:
            relrsz_tag = (o, val)
        elif tag == DT_ANDROID_RELRENT:
            relrent_off = o

    if rela:
        raise SystemExit("%s: RELA packed relocations are not supported" % src)
    if rel_tag is None and relr_tag is None:
        print("%s: no Android relocations (already standard?)" % src)
        open(dst, "wb").write(data)
        return 0

    if rel_tag:
        relocs += decode_aps2(data, rel_tag[1], relsz_tag[1])
    if relr_tag:
        relocs += decode_relr(data, relr_tag[1], relrsz_tag[1])

    table = bytearray()
    for o, info in relocs:
        table += struct.pack("<II", o, info)
    print("%s: %d relocations -> %d-byte DT_REL" % (src, len(relocs), len(table)))

    # New load segment at the end of the file, above all existing segments.
    max_end = max(v + m for v, m in loads)
    new_va = align_up(max_end)
    new_off = align_up(len(data))
    if len(data) < new_off:
        data += b"\0" * (new_off - len(data))
    data += table

    target_ph = note_ph if note_ph is not None else fallback_ph
    if target_ph is None:
        raise SystemExit("%s: no program header available to repurpose" % src)
    struct.pack_into("<I", data, target_ph, PT_LOAD)
    struct.pack_into("<I", data, target_ph + 4, new_off)
    struct.pack_into("<I", data, target_ph + 8, new_va)
    struct.pack_into("<I", data, target_ph + 12, new_va)
    struct.pack_into("<I", data, target_ph + 16, len(table))
    struct.pack_into("<I", data, target_ph + 20, len(table))
    struct.pack_into("<I", data, target_ph + 24, 4)      # PF_R
    struct.pack_into("<I", data, target_ph + 28, PAGE)

    # Retag the Android REL entries as standard DT_REL/DT_RELSZ.
    if rel_tag:
        struct.pack_into("<II", data, rel_tag[0], DT_REL, new_va)
        struct.pack_into("<II", data, relsz_tag[0], DT_RELSZ, len(table))
    else:
        struct.pack_into("<II", data, relr_tag[0], DT_REL, new_va)
        struct.pack_into("<II", data, relrsz_tag[0], DT_RELSZ, len(table))
    if relrent_off is not None:
        struct.pack_into("<II", data, relrent_off, DT_RELENT, 8)

    open(dst, "wb").write(data)
    print("  segment: off=%#x vaddr=%#x size=%#x (phdr @%#x)" %
          (new_off, new_va, len(table), target_ph))
    return len(relocs)


def main():
    args = sys.argv[1:]
    if len(args) < 2 or len(args) % 2:
        raise SystemExit(__doc__)
    for i in range(0, len(args), 2):
        patch(args[i], args[i + 1])
    return 0


if __name__ == "__main__":
    sys.exit(main())
