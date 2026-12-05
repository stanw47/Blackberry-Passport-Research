#!/usr/bin/env python3
"""Deploy the rebuilt A11 bridge and QNX player daemon.

Run after the phone has booted and SSH is reachable.  Does not start A11.
"""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import bb  # noqa: E402

BASE = "/accounts/devuser/a11art"


def main():
    c = bb.connect()
    try:
        for local, remote in [
            (os.path.join(HERE, "out", "faketest_bridge.jar"),
             BASE + "/faketest.jar"),
            (os.path.join(HERE, "out", "a11dispd"),
             BASE + "/a11dispd"),
        ]:
            print("put", local)
            bb.put(c, local, remote)
        print(bb.run(c, "chmod 644 %s/faketest.jar; chmod 755 %s/a11dispd; "
                        "ls -l %s/faketest.jar %s/a11dispd" %
                        (BASE, BASE, BASE, BASE), timeout=30))
    finally:
        c.close()
    return 0


if __name__ == "__main__":
    sys.exit(main())
