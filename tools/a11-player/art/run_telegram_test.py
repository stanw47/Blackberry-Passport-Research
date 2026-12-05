#!/usr/bin/env python3
"""Stage the official Telegram APK and run it on the 720p A11 profile.

The APK is copied on-device from BB10 Downloads; it is never repacked.
"""
import os
import sys
import time

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import bb  # noqa: E402

BASE = "/accounts/devuser/a11art"
PKG = "org.telegram.messenger.web"
ACT = "org.telegram.ui.LaunchActivity"
URI = "android://%s?activity-name=%s" % (PKG, ACT)
APK = BASE + "/root/app/telegram/telegram.apk"
TMP = os.path.join(os.environ.get("TEMP", "/tmp"), "opencode")


def main():
    c = bb.connect()
    print("connected")

    print(bb.root(c, "if [ -e /dev/android/lowmemorykiller ]; then "
                     "echo shrink:-16 > /dev/android/lowmemorykiller; fi; "
                     "sleep 8; echo STOPPED43", timeout=45))

    stage = """
cd {base}/root/app
/usr/bin/grep -v '^org.telegram.messenger.web|' index.txt > index.tmp 2>/dev/null
echo 'org.telegram.messenger.web|org.telegram.ui.LaunchActivity|{apk}' >> index.tmp
mv index.tmp index.txt
chown devuser:devuser index.txt
chmod 644 index.txt
chown -R devuser:devuser {base}/root/app/telegram
chmod 644 {apk}
echo '{uri}' > /dev/shmem/a11_launch_uri
chmod 666 /dev/shmem/a11_launch_uri
echo '{uri}' > {base}/root/data/a11_launch_uri
chmod 666 {base}/root/data/a11_launch_uri
ls -l {apk}
cat index.txt
cat /dev/shmem/a11_launch_uri
cat {base}/root/data/a11_launch_uri
""".format(base=BASE, apk=APK, uri=URI)
    print(bb.root(c, stage, timeout=60))

    print(bb.run(c,
                 "cd %s; /bin/pidin -f aNA 2>/dev/null | "
                 "/usr/bin/grep -e a11_guard -e a11dispd -e a11artprobe "
                 "-e a11framecap | while read pid rest; do "
                 "kill -9 $pid 2>/dev/null; done; rm -rf guard.lock; "
                 "rm -f zy_boot.txt a11_guard.log a11_guard_out.log "
                 "a11dispd.log a11framecap.log frame.ppm; "
                 "test -s /dev/shmem/a11_launch_uri && echo URI_KEPT; "
                 "sleep 2; echo CLEANED" % BASE, timeout=35))

    print(bb.run(c,
                 "cd %s; (/bin/on -C 3 sh a11_guard_boot.sh > "
                 "a11_guard_out.log 2>&1 &); "
                 "(A11_HEADLESS=1 /bin/on -C 1 ./a11dispd > a11dispd.log 2>&1 &); "
                 "(/bin/on -C 2 ./a11framecap > a11framecap.log 2>&1 &); "
                 "sleep 3; echo HELPERS_STARTED" % BASE, timeout=40))

    print(bb.run(c,
                 "cd %s; (A11_REG_ASSETS=1 A11_LAUNCH_DELAY=150 "
                 "sh run_zygote.sh zygote > zy_boot.txt 2>&1 &); "
                 "echo ZYGOTE_STARTED" % BASE, timeout=40))

    # Let the runtime boot, trim optional processes, and launch Telegram.
    time.sleep(240)

    for remote, local in [
        (BASE + "/zy_boot.txt", os.path.join(TMP, "zy_telegram.txt")),
        (BASE + "/a11dispd.log", os.path.join(TMP, "a11dispd_telegram.txt")),
        (BASE + "/a11_guard.log", os.path.join(TMP, "guard_telegram.txt")),
        (BASE + "/frame.ppm", os.path.join(TMP, "frame_telegram.ppm")),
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
