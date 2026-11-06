#!/usr/bin/env python3
"""Capture the latest A11 frame served by a11dispd on 127.0.0.1:4471.

The frame protocol is:
  uint32 magic (0x41313144), width, height, byte length
  RGBA8888 pixels

This tunnels over the existing SSH connection, so it needs no extra device
binary and no QNX screen access.  Writes a PNG for visual verification.
"""
import io
import os
import struct
import sys

import paramiko
from PIL import Image

_orig = paramiko.transport.Transport.__init__


def _new(self, *a, **kw):
    kw["server_sig_algs"] = False
    return _orig(self, *a, **kw)


paramiko.transport.Transport.__init__ = _new

HOST = os.environ.get("BB_HOST", "169.254.0.1")
USER = os.environ.get("BB_USER", "devuser")
KEY = os.environ.get(
    "BB_KEY",
    os.path.join(os.environ.get("TEMP", "/tmp"), "opencode", "bb", "bb_key8"),
)
OUT = sys.argv[1] if len(sys.argv) > 1 else "a11_frame.png"
TIMEOUT = int(os.environ.get("BB_TIMEOUT", "30"))


def main():
    k = paramiko.RSAKey.from_private_key_file(KEY)
    c = paramiko.SSHClient()
    c.set_missing_host_key_policy(paramiko.AutoAddPolicy())
    c.connect(
        HOST, 22, username=USER, pkey=k,
        timeout=60, auth_timeout=180, banner_timeout=180,
        allow_agent=False, look_for_keys=False,
        disabled_algorithms={"pubkeys": ["rsa-sha2-512", "rsa-sha2-256"]},
    )
    try:
        tr = c.get_transport()
        chan = tr.open_channel(
            "direct-tcpip",
            dest_addr=("127.0.0.1", 4471),
            src_addr=("127.0.0.1", 0),
            timeout=TIMEOUT,
        )
        chan.settimeout(TIMEOUT)
        hdr = b""
        while len(hdr) < 16:
            b = chan.recv(16 - len(hdr))
            if not b:
                raise RuntimeError("frame server closed before header")
            hdr += b
        magic, w, h, length = struct.unpack(">IIII", hdr)
        if magic != 0x41313144:
            raise RuntimeError("bad frame magic 0x%08x" % magic)
        body = b""
        while len(body) < length:
            b = chan.recv(min(65536, length - len(body)))
            if not b:
                raise RuntimeError("frame server closed at %d/%d" % (len(body), length))
            body += b
        chan.close()
        img = Image.frombytes("RGBA", (w, h), body)
        img.save(OUT)
        print("saved %s %dx%d %d bytes" % (OUT, w, h, length))
    finally:
        c.close()
    return 0


if __name__ == "__main__":
    sys.exit(main())
