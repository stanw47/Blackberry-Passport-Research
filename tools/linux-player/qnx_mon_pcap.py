#!/usr/bin/env python3
"""Convert a QNX/Broadcom `bcm0` monitor capture for aircrack-ng.

The QNX tcpdump labels every packet as EN10MB, but `wl monitor 1` actually
delivers:

  * pure 802.11 management/data frames starting at byte 0 (beacons, QoS data)
  * the associated interface's normal Ethernet frames (duplicates)
  * data frames with an 8-byte Broadcom monitor field between the 802.11
    MAC header and the LLC/SNAP header

This tool keeps the 802.11 frames, drops the Ethernet duplicates, moves the
LLC/SNAP header back next to the 802.11 header when the Broadcom field is
present, and writes a standard DLT_IEEE802_11 pcap (link type 105) that
aircrack-ng can read.

Usage:
  python qnx_mon_pcap.py wifi-mon.pcap wifi-mon11.pcap
  python qnx_mon_pcap.py --stats wifi-mon.pcap wifi-mon11.pcap
"""
import argparse
import struct
import sys

DLT_IEEE802_11 = 105
LLC_SNAP = b"\xaa\xaa\x03\x00\x00\x00"
ETHERTYPES = (0x0800, 0x0806, 0x86DD)


def parse_global(data):
    if len(data) < 24:
        raise ValueError("short pcap")
    magic = data[:4]
    if magic == b"\xd4\xc3\xb2\xa1":
        endian = "<"
    elif magic == b"\xa1\xb2\xc3\xd4":
        endian = ">"
    else:
        raise ValueError("not a classic pcap")
    version, minor, thiszone, sigfigs, snaplen, network = struct.unpack(
        endian + "HHiIII", data[4:24])
    if version != 2:
        raise ValueError("unsupported pcap version")
    return endian, snaplen, network


def eth_duplicate(frame):
    """True when the packet is the associated interface's Ethernet copy."""
    if len(frame) < 14:
        return False
    ethertype = struct.unpack(">H", frame[12:14])[0]
    if ethertype not in ETHERTYPES:
        return False
    # A normal Ethernet/IP copy has an IP header immediately after.
    if ethertype == 0x0800 and len(frame) >= 15 and (frame[14] >> 4) == 4:
        return True
    if ethertype == 0x86DD and len(frame) >= 15 and (frame[14] >> 4) == 6:
        return True
    if ethertype == 0x0806 and len(frame) >= 22:
        return True
    return False


def mac_header_len(fc, subtype, frame_len):
    """Length of the 802.11 MAC header for this frame, or None."""
    version = fc & 3
    ftype = (fc >> 2) & 3
    if version != 0 or ftype > 2:
        return None
    if ftype == 1:  # control: no LLC; keep short frames as-is
        return 10 if frame_len >= 10 else None
    if ftype == 0:  # management
        return 24 if frame_len >= 24 else None
    # data
    to_ds = (fc >> 8) & 1
    from_ds = (fc >> 9) & 1
    hdr = 24
    if to_ds and from_ds:
        hdr += 6  # address4
    qos = bool(subtype & 0x8)
    if qos:
        hdr += 2
    if fc & 0x8000 and qos:
        hdr += 4  # HT control
    if frame_len < hdr:
        return None
    return hdr


def normalize(frame):
    """Return (802.11 frame or None, rewritten?)."""
    if len(frame) < 2:
        return None, False
    if eth_duplicate(frame):
        return None, False
    fc = struct.unpack("<H", frame[:2])[0]
    subtype = (fc >> 4) & 0xF
    ftype = (fc >> 2) & 3
    hdr = mac_header_len(fc, subtype, len(frame))
    if hdr is None:
        return None, False
    if ftype != 2:
        return frame, False
    # Data frames should carry LLC/SNAP.  Broadcom may insert an 8-byte
    # monitor field before it; move the LLC back to the MAC header.
    for pos in range(hdr, min(hdr + 13, len(frame))):
        if frame.startswith(LLC_SNAP, pos):
            if pos == hdr:
                return frame, False
            return frame[:hdr] + frame[pos:], True
    return frame, False


def convert(src, dst, stats):
    raw = open(src, "rb").read()
    endian, snaplen, network = parse_global(raw)
    off = 24
    kept = dropped = rewritten = 0
    out = bytearray()
    out += b"\xd4\xc3\xb2\xa1"
    out += struct.pack(endian + "HHiIII", 2, 4, 0, 0, 65535,
                       DLT_IEEE802_11)
    while off + 16 <= len(raw):
        ts_sec, ts_usec, incl, orig = struct.unpack(
            endian + "IIII", raw[off:off + 16])
        off += 16
        if off + incl > len(raw):
            break
        frame = raw[off:off + incl]
        off += incl
        norm, changed = normalize(frame)
        if norm is None:
            dropped += 1
            continue
        kept += 1
        rewritten += int(changed)
        out += struct.pack(endian + "IIII", ts_sec, ts_usec,
                           len(norm), len(norm))
        out += norm
    open(dst, "wb").write(out)
    if stats:
        print("input linktype=%d packets kept=%d dropped=%d rewritten=%d"
              % (network, kept, dropped, rewritten))
        print("wrote %s (%d bytes, DLT_IEEE802_11)" % (dst, len(out)))
    return 0


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("src")
    ap.add_argument("dst")
    ap.add_argument("--stats", action="store_true")
    args = ap.parse_args()
    try:
        return convert(args.src, args.dst, args.stats)
    except (OSError, ValueError) as e:
        print("error: %s" % e, file=sys.stderr)
        return 1


if __name__ == "__main__":
    sys.exit(main())
