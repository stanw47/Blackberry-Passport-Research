#!/usr/bin/env python3
"""Install an APK-derived BB10 card through the stock installer.

This is the factory path the 4.3 player used: place the unpacked BAR under
/var/android and submit action::install_apk to the upd daemon.  The stock
installer creates the /apps tree, copies the APK into /data/app, and writes
registeredapps/appdetails/navigator catalog entries.

Usage:
    install_card.py --card out/cards/skytube --name skytube \
        --package free.rm.skytube.legacy.oss
"""
import argparse
import os
import posixpath
import sys
import time

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import bb  # noqa: E402

REMOTE_TMP = "/tmp/opencode"
JOBDIR = "/pps/system/installer/upd/current"


def upload_tree(sftp, local, remote):
    sftp.mkdir(remote) if not _exists(sftp, remote) else None
    for entry in sorted(os.listdir(local)):
        lp = os.path.join(local, entry)
        rp = posixpath.join(remote, entry)
        if os.path.isdir(lp):
            if not _exists(sftp, rp):
                sftp.mkdir(rp)
            upload_tree(sftp, lp, rp)
        else:
            sftp.put(lp, rp)


def _exists(sftp, path):
    try:
        sftp.stat(path)
        return True
    except IOError:
        return False


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--card", required=True)
    ap.add_argument("--name", required=True)
    ap.add_argument("--package", required=True)
    ap.add_argument("--timeout", type=int, default=90)
    args = ap.parse_args()

    card = os.path.abspath(args.card)
    if not os.path.isfile(os.path.join(card, "META-INF", "MANIFEST.MF")):
        raise SystemExit("not a card dir: %s" % card)

    c = bb.connect()
    try:
        print(bb.root(c, "mkdir -p %s; chmod 777 %s" % (REMOTE_TMP, REMOTE_TMP),
                       timeout=20).strip())
        sftp = c.open_sftp()
        remote_stage = posixpath.join(REMOTE_TMP, args.name + "_card")
        try:
            sftp.rmdir(remote_stage)
        except IOError:
            pass
        sftp.mkdir(remote_stage)
        upload_tree(sftp, card, remote_stage)
        sftp.close()
        print("uploaded", remote_stage)

        dst = "/var/android/" + args.name
        job = posixpath.join(JOBDIR, "job." + args.name)
        script = """
rm -rf {dst}
mkdir -p {dst}
cp -R {stage}/. {dst}/
chown -R root:root {dst}
chmod -R a+rX {dst}
echo 'action::install_apk' > {job}
echo 'package_location::{dst}' >> {job}
echo 'extras::' >> {job}
chown root:upd {job}
chmod 664 {job}
ls -l {job}
cat {job}
""".format(dst=dst, stage=remote_stage, job=job)
        print(bb.root(c, script, timeout=60))

        deadline = time.time() + args.timeout
        last = ""
        while time.time() < deadline:
            time.sleep(3)
            out = bb.root(
                c,
                "(cat %s 2>/dev/null; echo ===REG; "
                "/usr/bin/grep -i '%s' /pps/system/installer/registeredapps/applications "
                "2>/dev/null; echo ===NAV; "
                "/usr/bin/grep -i '%s' /pps/system/navigator/applications/applications "
                "2>/dev/null; echo ===DETAIL; "
                "/usr/bin/grep -i '%s' /pps/system/installer/appdetails/applications "
                "2>/dev/null; echo DONE)" % (job, args.package, args.package, args.package),
                timeout=25)
            if out != last:
                print(out)
                last = out
            if "result::success" in out or "result::failure" in out:
                break
            if out.count("DONE") and "===NAV" in out:
                nav_block = out.split("===NAV", 1)[1].split("===DETAIL", 1)[0]
                if args.package in nav_block or "qnx/android" in nav_block:
                    break
        print("final:")
        print(bb.root(c, "cat %s 2>/dev/null" % job, timeout=20))
    finally:
        c.close()
    return 0


if __name__ == "__main__":
    sys.exit(main())
