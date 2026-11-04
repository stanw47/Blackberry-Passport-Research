#!/usr/bin/env python3
"""Host-side safety watchdog for the A11-on-QNX bring-up.

The A11 runtime shares the QNX process table with BB10/4.3.  This watchdog
uses one persistent SSH connection (fresh key enrolled by Connect.jar) and
checks the stock 4.3 player status, navigator state, cellular UI C, and free
memory.  If the stock state disappears, it stops ONLY the A11 processes
(a11artprobe / a11dispd).  It never touches a QNX/4.3 service or PPS value.

Usage:
    set BB_KEY=%TEMP%\\opencode\\bb\\bb_keyNN
    python qnx_watchdog.py
"""
import datetime
import os
import re
import sys
import time

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import bb  # noqa: E402

LOG = os.path.join(HERE, "out", "qnx_watchdog.log")
# 700 MB was too strict for the A11 system_server boot transient; the stock
# player stayed healthy at ~500 MB free.  Use a hard floor well below that for
# first-light bring-up, but keep enough headroom for the stock 4.3 player.
MEM_FLOOR_KB = 150 * 1024
FAIL_LIMIT = 2
SAMPLE_TIMEOUT = 15


def log(msg):
    line = "%s %s" % (datetime.datetime.now().strftime("%H:%M:%S"), msg)
    print(line, flush=True)
    try:
        with open(LOG, "a", encoding="utf-8") as f:
            f.write(line + "\n")
    except OSError:
        pass


def sample(c):
    out = bb.root(
        c,
        "cat /pps/services/android/status 2>&1; echo ===NAV; "
        "cat /pps/services/navigator/state 2>&1; echo ===MEM; "
        "cat /proc/meminfo 2>&1; echo ===CELL; "
        "ls /pps/services/cellular/uicc 2>&1",
        timeout=SAMPLE_TIMEOUT,
    )
    parts = out.split("===NAV")
    android = parts[0] if parts else ""
    rest = parts[1] if len(parts) > 1 else ""
    nav, mem, cell = "", "", ""
    if "===MEM" in rest:
        nav, rest = rest.split("===MEM", 1)
    if "===CELL" in rest:
        mem, cell = rest.split("===CELL", 1)
    else:
        mem = rest
    m = re.search(r"MemFree:\s+(\d+)\s+kB", mem)
    free_kb = int(m.group(1)) if m else -1
    ok = "state::running" in android and "homescreen::ready" in nav
    if free_kb < 0 or free_kb < MEM_FLOOR_KB:
        ok = False
    if "No such file" in cell or not cell.strip():
        ok = False
    return ok, android.strip(), nav.strip(), free_kb, cell.strip()


def stop_a11(c):
    try:
        bb.run(c, "slay -f -s 9 a11artprobe a11dispd 2>/dev/null; "
                  "echo A11_STOPPED", timeout=30)
        log("STOPPED A11 (slay a11artprobe a11dispd)")
    except Exception as exc:  # noqa: BLE001
        log("STOP FAILED: %r" % (exc,))
        try:
            bb.run(c, "slay -f -s 9 a11artprobe 2>/dev/null; "
                      "slay -f -s 9 a11dispd 2>/dev/null; echo A11_STOPPED2",
                   timeout=30)
            log("STOPPED A11 (second attempt)")
        except Exception as exc2:  # noqa: BLE001
            log("STOP FAILED twice: %r" % (exc2,))


def main():
    c = bb.connect()
    log("WATCHDOG connected")
    ok, android, nav, free_kb, cell = sample(c)
    log("preflight ok=%s free_kb=%s" % (ok, free_kb))
    if not ok:
        log("preflight FAILED; refusing to start A11")
        log("android=%s" % android.replace("\n", " | "))
        log("nav=%s" % nav.replace("\n", " | "))
        log("cell=%s" % cell.replace("\n", " | "))
        return 1
    log("WATCHDOG READY")
    fails = 0
    while True:
        time.sleep(2)
        try:
            ok, android, nav, free_kb, cell = sample(c)
        except Exception as exc:  # noqa: BLE001
            fails += 1
            log("sample error (%d/%d): %r" % (fails, FAIL_LIMIT, exc))
            if fails >= FAIL_LIMIT:
                stop_a11(c)
                return 3
            continue
        if not ok:
            fails += 1
            log("UNHEALTHY (%d/%d) free_kb=%s" % (fails, FAIL_LIMIT, free_kb))
            log("android=%s" % android.replace("\n", " | "))
            log("nav=%s" % nav.replace("\n", " | "))
            log("cell=%s" % cell.replace("\n", " | "))
            if fails >= FAIL_LIMIT:
                stop_a11(c)
                return 2
        else:
            if fails:
                log("healthy again")
            fails = 0


if __name__ == "__main__":
    try:
        sys.exit(main())
    except KeyboardInterrupt:
        sys.exit(0)
