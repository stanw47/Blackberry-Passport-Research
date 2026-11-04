#!/usr/bin/env python3
"""Complete stock Android 4.3 runtime dependency audit.

Reads the private stock43 extraction (system/bin, system/lib,
system/framework, system/etc, system/usr, system/fonts, build.cfg) and
writes inventory, ELF NEEDED/SONAME, boot-classpath, and process maps.
No device access; read-only analysis of the pulled player runtime.
"""
import os
import re
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
PRIV = os.path.normpath(os.path.join(
    HERE, "..", "..", "..", "notes", "private", "runtime-audit"))
ROOT = os.path.join(PRIV, "stock43", "system")
OUT = PRIV
READELF = (r"C:\Program Files (x86)\Arm GNU Toolchain "
           r"arm-none-eabi\12.2 mpacbti-rel1\bin\arm-none-eabi-readelf.exe")
SCRIPTS = os.path.normpath(os.path.join(
    HERE, "..", "..", "..", "notes", "private", "stock-player", "scripts"))
PS_BASE = os.path.normpath(os.path.join(
    HERE, "..", "..", "..", "notes", "private", "stock-player",
    "stock_baseline_ps.txt"))
PS_APPS = os.path.normpath(os.path.join(
    HERE, "..", "..", "..", "notes", "private", "stock-player",
    "stock_apps_ps.txt"))


def readelf(args):
    try:
        p = subprocess.run([READELF] + args, capture_output=True,
                           text=True, timeout=20)
        return p.stdout
    except Exception:
        return ""


def elf_info(path):
    out = readelf(["-h", path])
    if "ELF" not in out:
        return None
    info = {"class": "", "type": "", "machine": "", "needed": [],
            "soname": "", "rpath": "", "runpath": ""}
    for line in out.splitlines():
        s = line.strip()
        if s.startswith("Class:"):
            info["class"] = s.split(":", 1)[1].strip()
        elif s.startswith("Type:"):
            info["type"] = s.split(":", 1)[1].strip()
        elif s.startswith("Machine:"):
            info["machine"] = s.split(":", 1)[1].strip()
    d = readelf(["-d", path])
    for line in d.splitlines():
        if "(NEEDED)" in line:
            m = re.search(r"\[([^\]]+)\]", line)
            if m:
                info["needed"].append(m.group(1))
        elif "(SONAME)" in line:
            m = re.search(r"\[([^\]]+)\]", line)
            if m:
                info["soname"] = m.group(1)
        elif "(RPATH)" in line:
            m = re.search(r"\[([^\]]+)\]", line)
            if m:
                info["rpath"] = m.group(1)
        elif "(RUNPATH)" in line:
            m = re.search(r"\[([^\]]+)\]", line)
            if m:
                info["runpath"] = m.group(1)
    return info


def kind_of(path, first):
    if first[:4] == b"\x7fELF":
        return "elf"
    if first[:4] == b"dey\n":
        return "odex"
    if first[:2] == b"PK":
        return "jar/apk"
    if first[:1] == b"#":
        return "script"
    return "data"


def main():
    files = []
    for base, dirs, names in os.walk(ROOT):
        for n in names:
            path = os.path.join(base, n)
            rel = os.path.relpath(path, ROOT).replace("\\", "/")
            islink = os.path.islink(path)
            target = os.readlink(path) if islink else ""
            try:
                size = os.lstat(path).st_size
            except OSError:
                size = -1
            first = b""
            try:
                with open(path, "rb") as f:
                    first = f.read(4)
            except OSError:
                pass
            kind = kind_of(path, first)
            info = elf_info(path) if kind == "elf" else None
            files.append({"rel": rel, "path": path, "size": size,
                          "link": target, "kind": kind, "info": info})
    # inventory
    with open(os.path.join(OUT, "stock43_inventory.txt"), "w",
              encoding="utf-8") as f:
        f.write("rel|size|kind|link|type|soname|needed\n")
        for e in sorted(files, key=lambda x: x["rel"]):
            info = e["info"] or {}
            f.write("%s|%d|%s|%s|%s|%s|%s\n" % (
                e["rel"], e["size"], e["kind"], e["link"],
                info.get("type", ""), info.get("soname", ""),
                ",".join(info.get("needed", []))))
    # ELF deps
    elf = [e for e in files if e["kind"] == "elf" and e["info"]]
    with open(os.path.join(OUT, "stock43_elf_deps.txt"), "w",
              encoding="utf-8") as f:
        for e in sorted(elf, key=lambda x: x["rel"]):
            i = e["info"]
            f.write("[%s]\n  type=%s class=%s machine=%s\n"
                    "  soname=%s\n  rpath=%s runpath=%s\n  needed=%s\n" % (
                        e["rel"], i["type"], i["class"], i["machine"],
                        i["soname"], i["rpath"], i["runpath"],
                        ", ".join(i["needed"])))
    # boot classpath
    boot = []
    script = os.path.join(SCRIPTS, "android-player-cmd.sh")
    if os.path.exists(script):
        txt = open(script, encoding="utf-8", errors="replace").read()
        m = re.search(r"BOOTCLASSPATH=([^\n]+)", txt)
        if m:
            boot = [x.strip() for x in m.group(1).split(":") if x.strip()]
    with open(os.path.join(OUT, "stock43_bootclasspath.txt"), "w",
              encoding="utf-8") as f:
        f.write("BOOTCLASSPATH entries=%d\n" % len(boot))
        for p in boot:
            rel = p.replace("/system/", "system/", 1).lstrip("/")
            jar = os.path.join(ROOT, os.path.relpath(rel, "system"))
            # normalize: /system/framework/core.jar -> framework/core.jar
            base = os.path.basename(p)
            jpath = os.path.join(ROOT, "framework", base)
            opath = jpath[:-4] + ".odex" if jpath.endswith(".jar") else ""
            f.write("%s | jar=%s | jar_size=%s | odex=%s | odex_size=%s\n" % (
                p, os.path.exists(jpath),
                os.path.getsize(jpath) if os.path.exists(jpath) else "-",
                os.path.exists(opath),
                os.path.getsize(opath) if os.path.exists(opath) else "-"))
    # process map
    names = ["android_resmgr", "system_server", "zygote", "servicemanager",
             "drmserver", "mediaserver", "installd", "keystore", "logcat",
             "adbd", "binder", "bootanimation", "lowmemorykiller", "epolld",
             "logd", "shrimp", "app_process", "systemui",
             "com.android.systemapps", "com.android.phone", "com.amazon",
             "free.rm.skytube"]
    hits = []
    for ps in (PS_BASE, PS_APPS):
        if not os.path.exists(ps):
            continue
        for line in open(ps, encoding="utf-8", errors="replace"):
            s = line.strip()
            if not s or s.startswith("pid "):
                continue
            if any(n in s for n in names):
                hits.append((os.path.basename(ps), s))
    with open(os.path.join(OUT, "stock43_process_map.txt"), "w",
              encoding="utf-8") as f:
        f.write("source|pid|arguments\n")
        for src, s in hits:
            parts = s.split(None, 1)
            f.write("%s|%s|%s\n" % (src, parts[0], parts[1] if len(parts) > 1 else ""))
    # summary
    bydir = {}
    for e in files:
        top = e["rel"].split("/")[0]
        bydir.setdefault(top, {"n": 0, "size": 0, "elf": 0})
        bydir[top]["n"] += 1
        bydir[top]["size"] += max(e["size"], 0)
        if e["kind"] == "elf":
            bydir[top]["elf"] += 1
    qnx = [e for e in elf if any(
        x in e["path"] or x in (e["info"]["needed"] or [])
        for x in ("libpps", "libscreen", "libsocket", "libc.so.3",
                  "libm.so.3", "android_resmgr", "libandroidloader",
                  "libhwcwindow", "libpowermanager"))]
    with open(os.path.join(OUT, "stock43_summary.txt"), "w",
              encoding="utf-8") as f:
        f.write("stock Android 4.3 runtime audit\n")
        f.write("root=%s\n" % ROOT)
        f.write("files=%d elf=%d\n" % (len(files), len(elf)))
        for d in sorted(bydir):
            f.write("dir %-10s files=%-4d elf=%-4d bytes=%d\n" % (
                d, bydir[d]["n"], bydir[d]["elf"], bydir[d]["size"]))
        f.write("\nqnx_facing_elf=%d\n" % len(qnx))
        for e in qnx:
            f.write("  %s needed=%s\n" % (
                e["rel"], ",".join(e["info"]["needed"])))
        f.write("\nbootclasspath_entries=%d\n" % len(boot))
        for p in boot:
            f.write("  %s\n" % p)
    # root closure
    byname = {}
    for e in elf:
        byname[os.path.basename(e["rel"])] = e
        if e["info"]["soname"]:
            byname[e["info"]["soname"]] = e
    roots = ["bin/init", "bin/app_process", "bin/servicemanager",
             "bin/drmserver", "bin/mediaserver", "bin/installd",
             "bin/keystore", "bin/logcat", "bin/adbd", "bin/binder",
             "bin/bootanimation", "bin/android_resmgr"]
    closures = {}
    for root in roots:
        if root not in [e["rel"] for e in elf]:
            continue
        seen = set()
        todo = [root]
        while todo:
            cur = todo.pop()
            if cur in seen:
                continue
            seen.add(cur)
            e = byname.get(os.path.basename(cur))
            if not e:
                continue
            for n in e["info"]["needed"]:
                if n not in seen:
                    todo.append(n)
        closures[root] = seen
    with open(os.path.join(OUT, "stock43_roots_closure.txt"), "w",
              encoding="utf-8") as f:
        for root, seen in sorted(closures.items()):
            f.write("[%s] closure=%d\n" % (root, len(seen)))
            for s in sorted(seen):
                f.write("  %s\n" % s)
    print("files=%d elf=%d qnx=%d boot=%d" % (
        len(files), len(elf), len(qnx), len(boot)))
    print("wrote", OUT)
    return 0


if __name__ == "__main__":
    sys.exit(main())
