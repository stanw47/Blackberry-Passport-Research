#!/usr/bin/env python3
"""End-to-end card test: stock BB10 card -> A11 player -> SkyTube.

Sequence:
  1. Stop only the 4.3 runtime core through the reversible lowmemorykiller path.
  2. Start the A11 safety guard, a11dispd in player mode, and frame capture.
  3. Boot A11 zygote/system_server/Home.
  4. Invoke the installed SkyTube BB10 card with the factory launch-app script.
  5. Verify a11dispd receives the shell's android_uri and A11 launches SkyTube.
"""
import os
import sys
import time

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import bb  # noqa: E402

BASE = "/accounts/devuser/a11art"
PKG = "free.rm.skytube.legacy.oss"
URI = ("android://free.rm.skytube.legacy.oss?"
       "activity-name=free.rm.skytube.gui.activities.MainActivity")
TMP = os.path.join(os.environ.get("TEMP", "/tmp"), "opencode")


def main():
    c = bb.connect()
    print("connected")

    print(bb.root(c, "echo shrink:-16 > /dev/android/lowmemorykiller; "
                     "sleep 8; echo STOPPED43", timeout=45))

    print(bb.run(c,
                 "cd %s; /bin/pidin -f aNA 2>/dev/null | "
                 "/usr/bin/grep -e a11_guard -e a11dispd -e a11artprobe "
                 "-e a11framecap | while read pid rest; do "
                 "kill -9 $pid 2>/dev/null; done; rm -rf guard.lock; "
                 "rm -f /dev/shmem/a11_launch_uri zy_boot.txt a11_guard.log "
                 "a11_guard_out.log a11dispd.log a11framecap.log frame.ppm; "
                 "sleep 2; echo CLEANED" % BASE, timeout=35))

    print(bb.run(c,
                 "cd %s; (/bin/on -C 3 sh a11_guard_safe.sh > "
                 "a11_guard_out.log 2>&1 &); "
                 "(A11_PLAYER=1 /bin/on -C 1 ./a11dispd > a11dispd.log 2>&1 &); "
                 "(/bin/on -C 2 ./a11framecap > a11framecap.log 2>&1 &); "
                 "sleep 3; echo HELPERS_STARTED" % BASE, timeout=40))

    print(bb.run(c,
                 "cd %s; (A11_REG_ASSETS=1 A11_LAUNCH_DELAY=45 "
                 "sh run_zygote.sh zygote > zy_boot.txt 2>&1 &); "
                 "echo ZYGOTE_STARTED" % BASE, timeout=40))

    home = False
    for i in range(120):
        time.sleep(3)
        out = bb.run(c,
                     "cd %s; /usr/bin/grep -c 'A11HOME onCreate' "
                     "zy_boot.txt 2>/dev/null" % BASE, timeout=25)
        if out.strip().splitlines() and out.strip().splitlines()[0] == "1":
            home = True
            print("home after %ds" % (i * 3))
            break
        if i % 5 == 0:
            print("waiting for home %ds" % (i * 3))
    if not home:
        print(bb.run(c, "cd %s; tail -50 zy_boot.txt 2>/dev/null; "
                        "echo ===D; tail -30 a11dispd.log 2>/dev/null" % BASE,
                     timeout=30))
        c.close()
        return 2

    local_launch = os.path.join(HERE, "out", "player_scripts_extracted",
                                "player_scripts", "launch-app.sh")
    bb.put(c, local_launch, "/tmp/opencode/launch-app.sh")
    print(bb.root(c, "chmod 755 /tmp/opencode/launch-app.sh; "
                     "sh /tmp/opencode/launch-app.sh %s; echo INVOKED" % PKG,
                  timeout=35))

    launched = False
    for i in range(45):
        time.sleep(3)
        out = bb.run(c,
                     "cd %s; echo ===D; tail -35 a11dispd.log 2>/dev/null; "
                     "echo ===Z; /usr/bin/grep -e 'INPROC uri' "
                     "-e 'DIRECTLAUNCH begin' -e 'DIRECTLAUNCH display view set' "
                     "-e 'A11LAUNCH' -e 'DIRECTLAUNCH failed' "
                     "zy_boot.txt 2>/dev/null | tail -25; echo END" % BASE,
                     timeout=30)
        if "android_uri=" in out or "DIRECTLAUNCH" in out:
            print(out)
        if "DIRECTLAUNCH display view set" in out:
            launched = True
            break
    print("launched =", launched)

    time.sleep(20)
    for remote, local in [
        (BASE + "/zy_boot.txt", os.path.join(TMP, "zy_card.txt")),
        (BASE + "/a11dispd.log", os.path.join(TMP, "a11dispd_card.txt")),
        (BASE + "/a11_guard.log", os.path.join(TMP, "guard_card.txt")),
        (BASE + "/frame.ppm", os.path.join(TMP, "frame_card.ppm")),
    ]:
        try:
            bb.get(c, remote, local)
            print("got", remote)
        except Exception as e:
            print("get failed", remote, e)
    c.close()
    return 0 if launched else 3


if __name__ == "__main__":
    sys.exit(main())
