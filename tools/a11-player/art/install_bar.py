#!/usr/bin/env python3
"""Install a prepared BAR through the stock installer (action::install).

This is the card-registration path that does not ask the 4.3 package manager
to install an APK.  It is the candidate for new APK cards after cutover.
"""
import argparse
import os
import posixpath
import sys
import time

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import bb  # noqa: E402

REMOTE_TMP = "/var/tmp"
JOBDIR = "/pps/system/installer/upd/current"


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--bar", required=True)
    ap.add_argument("--name", required=True)
    ap.add_argument("--package", required=True)
    ap.add_argument("--timeout", type=int, default=90)
    args = ap.parse_args()

    bar = os.path.abspath(args.bar)
    remote = posixpath.join(REMOTE_TMP, args.name + ".bar")
    job = posixpath.join(JOBDIR, "job." + args.name)
    c = bb.connect()
    try:
        print(bb.root(c, "mkdir -p %s; chmod 777 %s" %
                       (REMOTE_TMP, REMOTE_TMP), timeout=20).strip())
        bb.put(c, bar, remote)
        print(bb.root(c, "chmod 644 %s; ls -l %s" % (remote, remote),
                      timeout=20).strip())

        script = """
echo 'action::install' > {job}
echo 'package_location::{bar}' >> {job}
echo 'extras::' >> {job}
chown root:upd {job}
chmod 664 {job}
ls -l {job}
cat {job}
""".format(job=job, bar=remote)
        print(bb.root(c, script, timeout=30))

        deadline = time.time() + args.timeout
        last = ""
        while time.time() < deadline:
            time.sleep(3)
            out = bb.root(
                c,
                "(cat {job} 2>/dev/null; echo ===REG; "
                "cat /pps/system/installer/registeredapps/applications "
                "2>/dev/null | /usr/bin/grep -i '{pkg}'; echo ===NAV; "
                "cat /pps/system/navigator/applications/applications "
                "2>/dev/null | /usr/bin/grep -i '{pkg}'; echo DONE)"
                .format(job=job, pkg=args.package),
                timeout=30)
            if out != last:
                print(out)
                last = out
            if "result::success" in out or "result::failure" in out:
                break
            if args.package in out:
                break
        print("final:")
        print(bb.root(c, "cat %s 2>/dev/null" % job, timeout=20))
    finally:
        c.close()
    return 0


if __name__ == "__main__":
    sys.exit(main())
