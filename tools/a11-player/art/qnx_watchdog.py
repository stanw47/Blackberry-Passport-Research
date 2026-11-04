#!/usr/bin/env python3
"""Host-side safety watchdog for the A11-on-QNX bring-up.

Each sample runs bb.py in a separate process with a hard timeout, so a hung
SSH channel or an unresponsive QNX shell cannot wedge the watchdog.  On an
unhealthy sample (stock player state, navigator state, SIM, or free memory)
it stops ONLY the A11 processes (a11artprobe / a11dispd).  It never touches a
QNX/4.3 service or PPS value.

Usage:
    set BB_HOST=169.254.0.1
    set BB_KEY=%TEMP%\\opencode\\bb\\bb_keyNN
    python qnx_watchdog.py
"""
import datetime
import os
import re
import subprocess
import sys
import time

HERE = os.path.dirname(os.path.abspath(__file__))
LOG = os.path.join(HERE, "out", "qnx_watchdog.log")
BB = os.path.join(HERE, "bb.py")
PY = sys.executable

MEM_FLOOR_KB = 128 * 1024
TRIM_KB = 300 * 1024
FAIL_LIMIT = 2
SAMPLE_TIMEOUT = 20
SLEEP_SECONDS = 8
TRIM_INTERVAL = 8


def log(msg):
    line = "%s %s" % (datetime.datetime.now().strftime("%H:%M:%S"), msg)
    print(line, flush=True)
    try:
        with open(LOG, "a", encoding="utf-8") as f:
            f.write(line + "\n")
    except OSError:
        pass


def bb(args, timeout):
    env = os.environ.copy()
    env.setdefault("BB_HOST", "169.254.0.1")
    kwargs = {}
    if os.name == "nt":
        kwargs["creationflags"] = 0x08000000  # CREATE_NO_WINDOW
    try:
        p = subprocess.run(
            [PY, BB] + args,
            capture_output=True,
            text=True,
            timeout=timeout,
            env=env,
            **kwargs
        )
        return (p.stdout or "") + (p.stderr or "")
    except subprocess.TimeoutExpired:
        raise RuntimeError("bb.py timed out after %ss" % timeout)


def sample():
    out = bb([
        "root",
        "cat /pps/services/android/status 2>&1; echo ===NAV; "
        "cat /pps/services/navigator/state 2>&1; echo ===MEM; "
        "cat /proc/meminfo 2>&1; echo ===CELL; "
        "ls /pps/services/cellular/uicc 2>&1",
    ], SAMPLE_TIMEOUT)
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


def trim_a11():
    try:
        out = bb(["run", "sh /accounts/devuser/a11art/trim_a11.sh"], 20)
        for line in out.splitlines():
            if "TRIM" in line:
                log(line.strip())
    except Exception as exc:  # noqa: BLE001
        log("trim error: %r" % (exc,))


def stop_a11():
    try:
        bb([
            "run",
            "slay -f -s 9 a11artprobe 2>/dev/null; "
            "slay -f -s 9 a11dispd 2>/dev/null; echo A11_STOPPED",
        ], 30)
        log("STOPPED A11 (slay a11artprobe a11dispd)")
    except Exception as exc:  # noqa: BLE001
        log("STOP FAILED: %r" % (exc,))
        try:
            bb(["run", "slay -f -s 9 a11artprobe 2>/dev/null"], 20)
            log("STOPPED a11artprobe on retry")
        except Exception as exc2:  # noqa: BLE001
            log("RETRY STOP FAILED: %r" % (exc2,))


def main():
    log("WATCHDOG start pid=%d" % os.getpid())
    try:
        ok, android, nav, free_kb, cell = sample()
    except Exception as exc:  # noqa: BLE001
        log("preflight error: %r" % (exc,))
        return 1
    log("preflight ok=%s free_kb=%s" % (ok, free_kb))
    if not ok:
        log("preflight FAILED; refusing to start A11")
        log("android=%s" % android.replace("\n", " | "))
        log("nav=%s" % nav.replace("\n", " | "))
        log("cell=%s" % cell.replace("\n", " | "))
        return 1
    log("WATCHDOG READY")

    fails = 0
    a11_stopped = False
    healthy_samples = 0
    last_trim = 0.0
    while True:
        time.sleep(SLEEP_SECONDS)
        try:
            ok, android, nav, free_kb, cell = sample()
        except Exception as exc:  # noqa: BLE001
            fails += 1
            healthy_samples = 0
            log("sample error (%d/%d): %r" % (fails, FAIL_LIMIT, exc))
            if fails >= FAIL_LIMIT:
                if not a11_stopped:
                    stop_a11()
                    a11_stopped = True
                    log("A11 stopped; continuing stock-only monitoring")
                else:
                    log("stock-only monitoring: sample still failing")
                fails = 0
            continue
        if not ok:
            fails += 1
            healthy_samples = 0
            log("UNHEALTHY (%d/%d) free_kb=%s" % (fails, FAIL_LIMIT, free_kb))
            log("android=%s" % android.replace("\n", " | "))
            log("nav=%s" % nav.replace("\n", " | "))
            log("cell=%s" % cell.replace("\n", " | "))
            if fails >= FAIL_LIMIT:
                if not a11_stopped:
                    stop_a11()
                    a11_stopped = True
                    log("A11 stopped; continuing stock-only monitoring")
                else:
                    log("stock-only monitoring: stock still unhealthy")
                fails = 0
        else:
            if fails:
                log("healthy again")
            fails = 0
            healthy_samples += 1
            if a11_stopped and healthy_samples >= 3:
                a11_stopped = False
                log("RE-ARMED watchdog for next A11 run")
            now = time.time()
            if 0 <= free_kb < TRIM_KB and now - last_trim >= TRIM_INTERVAL:
                last_trim = now
                trim_a11()


if __name__ == "__main__":
    sys.exit(main())
