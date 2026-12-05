#!/usr/bin/env python3
"""On-demand container test: BB10 card -> stock shell -> A11 start -> app.

Preconditions:
  - stock BB10 shell/navigator is healthy
  - the SkyTube card is registered
  - no A11 runtime is running (the relay starts it)
  - /dev/shmem control files are writable

The root relay mirrors the stock player's control object and starts A11 only
after the shell delivers a real android:// launch message.
"""
import os
import sys
import time

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import bb  # noqa: E402

BASE = "/accounts/devuser/a11art"
PKG = "free.rm.skytube.legacy.oss"
ACT = "free.rm.skytube.gui.activities.MainActivity"
URI = "android://%s?activity-name=%s" % (PKG, ACT)
TMP = os.path.join(os.environ.get("TEMP", "/tmp"), "opencode")


def main():
    c = bb.connect()
    print("connected")

    # Clean only A11; leave the stock runtime to the relay.
    print(bb.run(c,
                 "cd %s; /bin/pidin -f aNA 2>/dev/null | "
                 "/usr/bin/grep -e a11_guard -e a11dispd -e a11artprobe "
                 "-e a11framecap | while read pid rest; do "
                 "kill -9 $pid 2>/dev/null; done; rm -rf guard.lock; "
                 "rm -f /dev/shmem/a11_launch_uri /dev/shmem/a11_group_name "
                 "a11_control_relay.log a11dispd.log zy_boot.txt "
                 "a11_guard.log a11_guard_out.log frame.ppm; "
                 "echo CLEANED" % BASE, timeout=40))

    # Start the root control relay.  It is a normal shell script; the root
    # channel can run stock /bin/sh with it.
    print(bb.root(c, "on -d /bin/sh %s/control_relay.sh; sleep 2; "
                     "ls -l /dev/shmem/a11_control_relay.log 2>&1" % BASE,
                  timeout=40))

    # Send the exact factory navigator invoke.  This is the same message
    # scripts/launch-app.sh writes; we only inline it to avoid executing an
    # untrusted helper file through the root channel.
    msg = ("printf 'msg::invoke\\ndat::android://%s\\n' > "
           "/pps/services/navigator/control" % PKG)
    print(bb.root(c, msg + "; echo INVOKED", timeout=40))

    # The relay stops the 4.3 core and starts A11; give it time to boot.
    time.sleep(180)

    print(bb.root(c, "echo ===RELAY; cat /dev/shmem/a11_control_relay.log 2>&1; "
                     "echo ===ONDEMAND; ls -l /dev/shmem/a11_ondemand.lock 2>&1; "
                     "echo ===PROCS; /bin/pidin ar 2>/dev/null | "
                     "/usr/bin/grep -e a11artprobe -e a11dispd -e a11framecap "
                     "-e system_server -e zygote; echo DONE", timeout=60))

    for remote, local in [
        (BASE + "/zy_boot.txt", os.path.join(TMP, "zy_ondemand.txt")),
        (BASE + "/a11dispd.log", os.path.join(TMP, "a11dispd_ondemand.txt")),
        (BASE + "/a11_guard.log", os.path.join(TMP, "guard_ondemand.txt")),
        ("/dev/shmem/a11_control_relay.log",
         os.path.join(TMP, "relay_ondemand.txt")),
        (BASE + "/frame.ppm", os.path.join(TMP, "frame_ondemand.ppm")),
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
