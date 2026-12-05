#!/usr/bin/env python3
"""Pull an APK from BB10 storage, inspect it, and stage it for A11.

This is the device-side companion to install_apk.ps1 for APKs the user has
downloaded on the phone itself (Downloads / microSD).  It does not touch the
stock player start chain.

Usage:
    stage_device_apk.py --device-apk /accounts/1000/shared/downloads/Telegram.apk
"""
import argparse
import os
import re
import shutil
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import bb  # noqa: E402

BASE = "/accounts/devuser/a11art"
AAPT2 = r"C:\Users\Stanley Williamson\AppData\Local\Android\Sdk\build-tools\36.1.0\aapt2.exe"
TMP = os.path.join(os.environ.get("TEMP", "/tmp"), "opencode")


def badging(apk):
    out = subprocess.check_output([AAPT2, "dump", "badging", apk],
                                  stderr=subprocess.STDOUT)
    return out.decode("utf-8", "replace")


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--device-apk", required=True)
    ap.add_argument("--stage", default="")
    ap.add_argument("--launch", action="store_true")
    ap.add_argument("--skip-checks", action="store_true")
    args = ap.parse_args()

    os.makedirs(TMP, exist_ok=True)
    local = os.path.join(TMP, os.path.basename(args.device_apk))
    c = bb.connect()
    try:
        print("pulling", args.device_apk)
        bb.get(c, args.device_apk, local)
        print("local", local, os.path.getsize(local))

        b = badging(local)
        pkg = re.search(r"package: name='([^']+)'", b)
        act = re.search(r"launchable-activity: name='([^']+)'", b)
        label = re.search(r"application: label='([^']*)'", b)
        minsdk = re.search(r"sdkVersion:'(\d+)'", b)
        native = re.search(r"native-code: '([^']*)'", b)
        if not pkg or not act:
            raise SystemExit("bad APK: missing package or launchable activity")
        pkg, act = pkg.group(1), act.group(1)
        label = label.group(1) if label else pkg
        print("package :", pkg)
        print("activity:", act)
        print("label   :", label)
        print("minSdk  :", minsdk.group(1) if minsdk else "?")
        print("native  :", native.group(1) if native else "none")
        if not args.skip_checks:
            if minsdk and int(minsdk.group(1)) > 30:
                raise SystemExit("minSdk %s > A11 API 30" % minsdk.group(1))
            if native and "armeabi" not in native.group(1):
                raise SystemExit("no 32-bit ARM ABI: %s" % native.group(1))

        stage = args.stage or pkg.split(".")[-1]
        stage = re.sub(r"[^A-Za-z0-9._-]", "_", stage) or "app"
        remote_dir = BASE + "/root/app/" + stage
        remote_apk = remote_dir + "/" + stage + ".apk"
        print(bb.root(c, "mkdir -p %s; chown devuser:devuser %s; "
                         "chmod 755 %s" % (remote_dir, remote_dir, remote_dir),
                      timeout=30).strip())
        bb.put(c, local, remote_apk)
        script = """
chown -R devuser:devuser {d}
chmod 644 {a}
echo '{p}|{act}|{a}' >> {base}/root/app/index.txt
chmod 644 {base}/root/app/index.txt
ls -l {a}
""".format(d=remote_dir, a=remote_apk, p=pkg, act=act, base=BASE)
        print(bb.root(c, script, timeout=30))

        if args.launch:
            uri = "android://%s?activity-name=%s" % (pkg, act)
            print(bb.root(c, "echo '%s' > /dev/shmem/a11_launch_uri; "
                             "chmod 666 /dev/shmem/a11_launch_uri; "
                             "cat /dev/shmem/a11_launch_uri" % uri,
                          timeout=30))
            print("launch URI:", uri)
        print("staged", remote_apk)
    finally:
        c.close()
    return 0


if __name__ == "__main__":
    sys.exit(main())
