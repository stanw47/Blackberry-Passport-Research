#!/usr/bin/env python3
"""Gate 2 check: A11 boot, direct-launch SkyTube, and latest frame capture."""
import os
import sys

import paramiko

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
TIMEOUT = int(os.environ.get("BB_TIMEOUT", "45"))


def connect():
    k = paramiko.RSAKey.from_private_key_file(KEY)
    c = paramiko.SSHClient()
    c.set_missing_host_key_policy(paramiko.AutoAddPolicy())
    c.connect(
        HOST, 22, username=USER, pkey=k,
        timeout=60, auth_timeout=180, banner_timeout=180,
        allow_agent=False, look_for_keys=False,
        disabled_algorithms={"pubkeys": ["rsa-sha2-512", "rsa-sha2-256"]},
    )
    return c


def run(c, cmd, timeout=TIMEOUT):
    _, o, e = c.exec_command(cmd, timeout=timeout)
    return (o.read() + e.read()).decode(errors="replace")


def main():
    c = connect()
    try:
        out = run(c, r"""
cd /accounts/devuser/a11art || exit 1
echo ===MARKERS
grep -e 'A11HOME onCreate' -e 'DISPLAY: first frame' \
     -e 'PREPARE pkg=' -e 'A11LAUNCH' -e 'DIRECTLAUNCH' \
     -e 'SkyTubeApp' -e 'FATAL EXCEPTION' -e 'bad_alloc' \
     zy_boot.txt | tail -120
echo ===TAIL
tail -16 zy_boot.txt
echo ===GUARD
tail -10 a11_guard.log 2>/dev/null
echo ===PROCS
ps -A 2>/dev/null | grep -e a11artprobe -e a11dispd
echo ===INFO
pidin info 2>/dev/null
echo ===DONE
""", timeout=90)
        print(out)
    finally:
        c.close()
    return 0


if __name__ == "__main__":
    sys.exit(main())
