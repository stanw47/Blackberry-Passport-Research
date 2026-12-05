#!/usr/bin/env python3
"""Run the minimal A11 container profile and capture the SkyTube frame.

Assumes:
  - stock 4.3 is running and SSH is available
  - the minimal package set and services.min.jar are staged
  - ExtServices is the android.ext.services stub
  - PermissionController is the real package (RoleManagerService needs it)

The SkyTube URI is written *before* zygote starts, so the launch watcher does
not depend on SSH staying responsive.  A11_LAUNCH_DELAY=120 gives the guard
time to trim post-boot framework processes first.
"""
import os
import sys
import time

import paramiko

_orig = paramiko.transport.Transport.__init__


def _new(self, *a, **kw):
    kw["server_sig_algs"] = False
    return _orig(self, *a, **kw)


paramiko.transport.Transport.__init__ = _new

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import bb  # noqa: E402

BASE = "/accounts/devuser/a11art"
URI = ("android://free.rm.skytube.legacy.oss?"
       "activity-name=free.rm.skytube.gui.activities.MainActivity")


def main():
    c = bb.connect()
    print("connected")
    print(bb.root(c, "echo shrink:-16 > /dev/android/lowmemorykiller; "
                     "sleep 6; echo STOPPED43", timeout=40))

    # Kill any stale guard before starting the single-instance guard.
    bb.run(c,
           "cd %s; /bin/pidin -f aNA 2>/dev/null | "
           "/usr/bin/grep a11_guard_boot | while read pid rest; do "
           "kill -9 $pid 2>/dev/null; done; rm -rf guard.lock" % BASE,
           timeout=20)

    bb.run(c,
           "echo '%s' > /dev/shmem/a11_launch_uri; "
           "cd %s; rm -f zy_boot.txt a11_guard.log a11_guard_out.log "
           "a11dispd.log frame.ppm framecap.log; "
           "slay -f -s 9 a11artprobe a11dispd a11framecap system_server zygote "
           "2>/dev/null; sleep 2; "
           "(/bin/on -C 3 sh a11_guard_boot.sh > a11_guard_out.log 2>&1 &); "
           "(A11_HEADLESS=1 /bin/on -C 1 ./a11dispd > a11dispd.log 2>&1 &); "
           "(/bin/on -C 2 ./a11framecap > framecap.log 2>&1 &); sleep 2; "
           "(A11_REG_ASSETS=1 A11_LAUNCH_DELAY=120 sh run_zygote.sh zygote "
           "> zy_boot.txt 2>&1 &); echo STARTED" % (URI, BASE),
           timeout=35)

    # Home should appear well before 120 s; pull diagnostics around launch.
    time.sleep(150)
    for remote, local in [
        (BASE + "/zy_boot.txt", os.path.join(os.environ["TEMP"], "opencode", "zy_min_app.txt")),
        (BASE + "/a11_guard.log", os.path.join(os.environ["TEMP"], "opencode", "guard_min_app.txt")),
        (BASE + "/frame.ppm", os.path.join(os.environ["TEMP"], "opencode", "frame_min_app.ppm")),
    ]:
        try:
            bb.get(c, remote, local)
            print("got", remote)
        except Exception as e:
            print("get failed", remote, e)
    c.close()
    return 0


if __name__ == "__main__":
    sys.exit(main())
