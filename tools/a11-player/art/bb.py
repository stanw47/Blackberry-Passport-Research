#!/usr/bin/env python3
"""Minimal Passport QNX SSH helper (paramiko, legacy algorithms).

Usage:
  python bb.py run "cmd1; cmd2"
  python bb.py put local remote
  python bb.py get remote local

Default key: %TEMP%/opencode/bb/bb_key8 (session-73 key, already authorized).
Override with BB_KEY / BB_HOST / BB_USER.
"""
import os
import sys

import paramiko

_orig = paramiko.transport.Transport.__init__


def _new(self, *a, **kw):
    kw["server_sig_algs"] = False
    return _orig(self, *a, **kw)


paramiko.transport.Transport.__init__ = _new

HOST = os.environ.get("BB_HOST", "169.254.0.1")
PORT = int(os.environ.get("BB_PORT", "22"))
USER = os.environ.get("BB_USER", "devuser")
KEY = os.environ.get(
    "BB_KEY",
    os.path.join(os.environ.get("TEMP", "/tmp"), "opencode", "bb", "bb_key8"),
)


def connect():
    k = paramiko.RSAKey.from_private_key_file(KEY)
    c = paramiko.SSHClient()
    c.set_missing_host_key_policy(paramiko.AutoAddPolicy())
    c.connect(
        HOST, PORT, username=USER, pkey=k,
        timeout=60, auth_timeout=180, banner_timeout=180,
        allow_agent=False, look_for_keys=False,
        disabled_algorithms={"pubkeys": ["rsa-sha2-512", "rsa-sha2-256"]},
    )
    return c


def run(c, cmd, timeout=120):
    _, o, e = c.exec_command(cmd, timeout=timeout)
    out = o.read() + e.read()
    return out.decode(errors="replace")


def root(c, script, timeout=120):
    """Run a ksh script through /base/bin/__root (AutoRoot v4 root channel)."""
    stdin, o, e = c.exec_command("/base/bin/__root", timeout=timeout)
    if not script.endswith("\n"):
        script += "\n"
    stdin.write(script)
    stdin.flush()
    stdin.channel.shutdown_write()
    out = o.read() + e.read()
    return out.decode(errors="replace")


def put(c, local, remote):
    sftp = c.open_sftp()
    sftp.put(local, remote)
    sftp.close()


def putr(c, local, remote):
    """Resumable upload: continue at the remote file's current size."""
    total = os.path.getsize(local)
    sftp = c.open_sftp()
    try:
        off = sftp.stat(remote).st_size
    except IOError:
        off = 0
    if off > total:
        sftp.remove(remote)
        off = 0
    with open(local, "rb") as f:
        f.seek(off)
        rf = sftp.open(remote, "ab" if off else "wb")
        rf.set_pipelined(True)
        while True:
            chunk = f.read(256 * 1024)
            if not chunk:
                break
            rf.write(chunk)
        rf.close()
    sftp.close()
    print("putr %s -> %s (%d/%d bytes)" % (local, remote, total, total))


def putraw(c, local, remote):
    """Resumable raw upload over a single SSH stream (no SFTP overhead)."""
    total = os.path.getsize(local)
    t = c.get_transport()
    if t:
        t.set_keepalive(5)
    off = 0
    try:
        _, o, e = c.exec_command("wc -c < %s" % remote, timeout=30)
        txt = o.read().decode(errors="replace").strip()
        off = int(txt.split()[0]) if txt else 0
    except Exception:
        off = 0
    if off > total:
        off = 0
    if off == total:
        print("putraw %s already complete" % remote)
        return
    stdin, o, e = c.exec_command("cat >> %s" % remote, timeout=900)
    sent = off
    with open(local, "rb") as f:
        f.seek(off)
        while True:
            chunk = f.read(1024 * 1024)
            if not chunk:
                break
            stdin.write(chunk)
            stdin.flush()
            sent += len(chunk)
    stdin.channel.shutdown_write()
    try:
        o.read()
    except Exception:
        pass
    print("putraw %s -> %s (%d/%d bytes, started at %d)" %
          (local, remote, sent, total, off))


def get(c, remote, local):
    sftp = c.open_sftp()
    sftp.get(remote, local)
    sftp.close()


def main():
    if len(sys.argv) < 2:
        print(__doc__)
        return 2
    c = connect()
    try:
        cmd = sys.argv[1]
        if cmd == "run":
            sys.stdout.write(run(c, sys.argv[2], timeout=int(os.environ.get("BB_TIMEOUT", "120"))))
        elif cmd == "root":
            sys.stdout.write(root(c, sys.argv[2],
                                  timeout=int(os.environ.get("BB_TIMEOUT", "120"))))
        elif cmd == "put":
            put(c, sys.argv[2], sys.argv[3])
            print("put %s -> %s" % (sys.argv[2], sys.argv[3]))
        elif cmd == "putr":
            putr(c, sys.argv[2], sys.argv[3])
        elif cmd == "putraw":
            putraw(c, sys.argv[2], sys.argv[3])
        elif cmd == "get":
            get(c, sys.argv[2], sys.argv[3])
            print("get %s -> %s" % (sys.argv[2], sys.argv[3]))
        else:
            print("unknown command", cmd)
            return 2
    finally:
        c.close()
    return 0


if __name__ == "__main__":
    sys.exit(main())
