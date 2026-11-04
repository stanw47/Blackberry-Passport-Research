#!/usr/bin/env python3
"""Complete A11/Lineage runtime audit against the actual loaded boot set.

Inputs:
  out/a11player_top          rebuilt top tree (libs, androidlibs, servlibs,
                             stubs, syslib, shim, apexroot, top jars)
  out/root_backup.tar        350 MB A11 root backup
  out/zy647b.txt             successful older boot log
  out/zy_boot_guard5.txt     current guarded boot log (startReg + stub)
  run_zygote.sh              boot classpath / system server classpath

Outputs (private): tree inventory, loaded set, ELF closure, minimal manifest,
unused candidates, summary.
"""
import os
import re
import subprocess
import sys
import tarfile

HERE = os.path.dirname(os.path.abspath(__file__))
PRIV = os.path.normpath(os.path.join(
    HERE, "..", "..", "..", "notes", "private", "runtime-audit"))
TOP = os.path.join(HERE, "out", "a11player_top")
ROOT_TAR = os.path.join(HERE, "out", "root_backup.tar")
LOG_OLD = os.path.join(HERE, "out", "zy647b.txt")
LOG_CUR = os.path.join(HERE, "out", "zy_boot_guard5.txt")
RUN = os.path.join(HERE, "run_zygote.sh")
READELF = (r"C:\Program Files (x86)\Arm GNU Toolchain "
           r"arm-none-eabi\12.2 mpacbti-rel1\bin\arm-none-eabi-readelf.exe")
SEVEN = r"C:\Program Files\7-Zip\7z.exe"
SEARCH = ["shim", "stubs", "libs", "androidlibs", "syslib", "servlibs"]
SOURCE_FIX = {
    "libs/libartpalette-system.so": "out/fixed/libartpalette-system.so",
    "libs/libcutils.so": "out/fixed/libcutils.so",
    "libs/libprocessgroup.so": "out/fixed/libprocessgroup.so",
    "libs/libcgrouprc.so": "out/fixed/libcgrouprc.so",
    "libs/libtombstoned_client.so": "out/fixed/libtombstoned_client.so",
    "libs/libandroid_servers.so": "out/libandroid_servers_stub.so",
    "stubs/libstatslog.so": "out/stubs/libstatslog.so",
    "stubs/libstatssocket.so": "out/stubs/libstatssocket.so",
    "stubs/libstatspull.so": "out/stubs/libstatspull.so",
    "stubs/libstats_jni.so": "out/stats/libstats_jni.fixed.so",
}
SOURCE_DIRS = ["out/fixed", "out/stubs", "out/stats", "out/fixed_extra",
               "out/conscrypt"]


def rel_top(path):
    return os.path.relpath(path, TOP).replace("\\", "/")


def walk_tree(root):
    out = {}
    for base, dirs, names in os.walk(root):
        for n in names:
            p = os.path.join(base, n)
            try:
                size = os.path.getsize(p)
            except OSError:
                size = -1
            out[os.path.relpath(p, root).replace("\\", "/")] = size
    return out


def parse_log(path):
    got, opened, dex, boot = set(), set(), set(), []
    if not os.path.exists(path):
        return got, opened, dex, boot
    for line in open(path, encoding="utf-8", errors="replace"):
        s = line.strip()
        m = re.match(r"^(GOT|DLOPENEXT)\s+(\S+)", s)
        if m:
            got.add(m.group(2).split("(")[0])
            continue
        m = re.match(r"^(OPEN|OPEN64|OPENAT|STAT|ACCESS)\s+(\S+)", s)
        if m:
            p = m.group(2)
            if "=>" in s:
                parts = s.split("=>", 1)
                p = parts[1].strip().split()[0]
            opened.add(p)
            continue
        m = re.match(r"^DexFile\s+(\S+)", s)
        if m:
            dex.add(m.group(1))
            continue
        m = re.match(r"^setting boot class path to\s+(\S+)", s)
        if m:
            boot = [x for x in m.group(1).split(":") if x]
    return got, opened, dex, boot


def parse_run_env():
    boot, syscp = [], []
    if os.path.exists(RUN):
        txt = open(RUN, encoding="utf-8", errors="replace").read()
        m = re.search(r"A11_BOOTCLASSPATH=([^\n]+)", txt)
        if m:
            boot = [x for x in m.group(1).replace('"', "").split(":") if x]
        m = re.search(r"SYSTEMSERVERCLASSPATH=([^\n]+)", txt)
        if m:
            syscp = [x for x in m.group(1).replace('"', "").split(":") if x]
    return boot, syscp


def root_listing():
    out = {}
    if not os.path.exists(ROOT_TAR):
        return out
    p = subprocess.run([SEVEN, "l", "-slt", ROOT_TAR],
                       capture_output=True, text=True, timeout=300)
    cur = None
    for line in p.stdout.splitlines():
        s = line.strip()
        if s.startswith("Path = "):
            cur = s[7:].replace("\\", "/")
        elif s.startswith("Size = ") and cur:
            try:
                size = int(s[7:])
            except ValueError:
                size = -1
            if cur not in ("root", "root/"):
                key = cur[5:] if cur.startswith("root/") else cur
                out[key] = size
            cur = None
    return out


def host_for(a11_path):
    """Map an absolute A11 path to a host path if possible."""
    if not a11_path.startswith("/accounts/devuser/a11art/"):
        return None
    rel = a11_path[len("/accounts/devuser/a11art/"):]
    if rel.startswith("root/"):
        return None
    p = os.path.join(TOP, rel)
    if os.path.exists(p):
        return p
    if rel in SOURCE_FIX:
        p = os.path.join(HERE, SOURCE_FIX[rel])
        if os.path.exists(p):
            return p
    return None


def elf_needed(path):
    if not os.path.exists(path):
        return []
    try:
        p = subprocess.run([READELF, "-d", path], capture_output=True,
                           text=True, timeout=20)
    except Exception:
        return []
    return re.findall(r"\(NEEDED\).*\[([^\]]+)\]", p.stdout)


def resolve(name, top_files, source_files):
    for d in SEARCH:
        r = d + "/" + name
        if r in top_files:
            return "top:" + r
    for d in SOURCE_DIRS:
        r = d + "/" + name
        if os.path.exists(os.path.join(HERE, r)):
            return "src:" + r
    # soname lookup by scanning the top dirs
    for r in top_files:
        if r.split("/")[-1] == name:
            return "top:" + r
    for r in source_files:
        if r.split("/")[-1] == name:
            return "src:" + r
    return None


def main():
    top = walk_tree(TOP) if os.path.isdir(TOP) else {}
    root = root_listing()
    src = {}
    for d in SOURCE_DIRS:
        p = os.path.join(HERE, d)
        if os.path.isdir(p):
            for r, s in walk_tree(p).items():
                src[d + "/" + r] = s
    old_got, old_open, old_dex, old_boot = parse_log(LOG_OLD)
    cur_got, cur_open, cur_dex, cur_boot = parse_log(LOG_CUR)
    run_boot, run_syscp = parse_run_env()
    loaded_log = set()
    for s in (old_got, old_open, old_dex, cur_got, cur_open, cur_dex):
        loaded_log.update(s)
    # only paths that resolve to the A11 tree / root
    top_loaded = set()
    root_loaded = set()
    for p in loaded_log:
        if p.startswith("/accounts/devuser/a11art/root/"):
            root_loaded.add(p[len("/accounts/devuser/a11art/root/"):])
        elif p.startswith("/accounts/devuser/a11art/"):
            r = p[len("/accounts/devuser/a11art/"):]
            if r.startswith("root/"):
                root_loaded.add(r[5:])
            else:
                top_loaded.add(r)
    # jars
    jars = set()
    for p in run_boot + run_syscp:
        if p.startswith("/apex/"):
            r = "apexroot/" + p[len("/apex/"):]
        elif p.startswith("/accounts/devuser/a11art/"):
            r = p[len("/accounts/devuser/a11art/"):]
        else:
            r = p.lstrip("/")
        jars.add(r)
    for p in old_boot + cur_boot:
        if p.startswith("/apex/"):
            jars.add("apexroot/" + p[len("/apex/"):])
        elif p.startswith("/accounts/devuser/a11art/"):
            jars.add(p[len("/accounts/devuser/a11art/"):])
    for r in top:
        if r.endswith(".jar"):
            jars.add(r)
    for r in list(top):
        if r.startswith("apexroot/com.android.art/javalib/") and (
                r.endswith((".jar", ".art", ".oat", ".vdex"))):
            jars.add(r)
    # top loaded + closure
    closure = set()
    queue = []
    for r in top_loaded:
        if r in top:
            queue.append(r)
    for r in jars:
        if r in top:
            queue.append(r)
    while queue:
        r = queue.pop()
        if r in closure:
            continue
        closure.add(r)
        p = os.path.join(TOP, r)
        for n in elf_needed(p):
            res = resolve(n, top, src)
            if res and res.startswith("top:"):
                nr = res[4:]
                if nr not in closure:
                    queue.append(nr)
    # source fixes that are required
    required_src = {}
    for r, sr in SOURCE_FIX.items():
        p = os.path.join(HERE, sr)
        if os.path.exists(p):
            required_src[r] = sr
    # root loaded: add loaded files and their containing app/permission dirs
    root_manifest = set()
    for r in root_loaded:
        if r in root:
            root_manifest.add(r)
    for r in list(root):
        if r.startswith("app/A11Home/") or r.startswith("etc/permissions/"):
            root_manifest.add(r)
    # top manifest = loaded + closure + jars + required source fixes
    manifest_top = set(top_loaded) | set(closure) | set(jars)
    for r in required_src:
        manifest_top.add(r)
    # loaded log classification: old-only servlibs HIDL is legacy/optional
    legacy = set()
    for p in old_got:
        r = p[len("/accounts/devuser/a11art/"):] if p.startswith(
            "/accounts/devuser/a11art/") else ""
        if r.startswith("servlibs/") and (
                "android.hardware." in r or "android.hidl." in r or
                "libcodec2_hidl" in r or "libandroid_servers" in r):
            legacy.add(r)
    # write inventory
    with open(os.path.join(PRIV, "a11_tree_inventory.txt"), "w",
              encoding="utf-8") as f:
        f.write("source|path|size|manifest|loaded|legacy\n")
        for r, s in sorted(top.items()):
            f.write("top|%s|%d|%d|%d|%d\n" % (
                r, s, int(r in manifest_top), int(r in top_loaded),
                int(r in legacy)))
        for r, s in sorted(root.items()):
            f.write("root|root/%s|%d|%d|%d|0\n" % (
                r, s, int(r in root_manifest), int(r in root_loaded)))
        for r, s in sorted(src.items()):
            f.write("src|%s|%d|0|0|0\n" % (r, s))
    with open(os.path.join(PRIV, "a11_loaded.txt"), "w",
              encoding="utf-8") as f:
        f.write("path\n")
        for r in sorted(top_loaded | root_loaded | legacy):
            f.write("%s\n" % r)
    with open(os.path.join(PRIV, "a11_loaded_closure.txt"), "w",
              encoding="utf-8") as f:
        f.write("closure=%d\n" % len(closure))
        for r in sorted(closure):
            f.write("%s|%d\n" % (r, top.get(r, -1)))
    with open(os.path.join(PRIV, "a11_minimal_manifest.txt"), "w",
              encoding="utf-8") as f:
        f.write("[top]\n")
        for r in sorted(manifest_top):
            if r in top:
                f.write("%s|%d\n" % (r, top[r]))
            else:
                f.write("%s|source=%s\n" % (r, required_src.get(r, "?")))
        f.write("\n[root]\n")
        for r in sorted(root_manifest):
            f.write("root/%s|%d\n" % (r, root.get(r, -1)))
        f.write("\n[device_dirs]\nproc_self_task\n")
    # unused candidates
    unused_top = [r for r in top if r not in manifest_top]
    unused_root = [r for r in root if r not in root_manifest]
    with open(os.path.join(PRIV, "a11_unused_candidates.txt"), "w",
              encoding="utf-8") as f:
        f.write("[top] count=%d bytes=%d\n" % (
            len(unused_top), sum(top[r] for r in unused_top)))
        for r in sorted(unused_top):
            f.write("top|%s|%d\n" % (r, top[r]))
        f.write("\n[root] count=%d bytes=%d\n" % (
            len(unused_root), sum(root[r] for r in unused_root)))
        for r in sorted(unused_root):
            f.write("root|root/%s|%d\n" % (r, root[r]))
    # summary
    top_total = sum(top.values())
    root_total = sum(root.values())
    man_top_total = sum(top.get(r, 0) for r in manifest_top if r in top)
    man_src_total = sum(
        os.path.getsize(os.path.join(HERE, sr))
        for r, sr in required_src.items()
        if os.path.exists(os.path.join(HERE, sr)))
    man_root_total = sum(root.get(r, 0) for r in root_manifest)
    with open(os.path.join(PRIV, "a11_summary.txt"), "w",
              encoding="utf-8") as f:
        f.write("A11 runtime audit\n")
        f.write("top_files=%d top_bytes=%d\n" % (len(top), top_total))
        f.write("root_files=%d root_bytes=%d\n" % (len(root), root_total))
        f.write("source_files=%d source_bytes=%d\n" % (
            len(src), sum(src.values())))
        f.write("loaded_paths=%d closure=%d jars=%d legacy=%d\n" % (
            len(top_loaded | root_loaded), len(closure), len(jars),
            len(legacy)))
        f.write("minimal_top_files=%d minimal_top_bytes=%d\n" % (
            len(manifest_top), man_top_total + man_src_total))
        f.write("minimal_root_files=%d minimal_root_bytes=%d\n" % (
            len(root_manifest), man_root_total))
        f.write("unused_top_files=%d unused_top_bytes=%d\n" % (
            len(unused_top), sum(top[r] for r in unused_top)))
        f.write("unused_root_files=%d unused_root_bytes=%d\n" % (
            len(unused_root), sum(root[r] for r in unused_root)))
        f.write("\nby_top_dir:\n")
        by = {}
        for r, s in top.items():
            d = r.split("/")[0] if "/" in r else "(top)"
            by.setdefault(d, [0, 0])
            by[d][0] += 1
            by[d][1] += s
        for d in sorted(by):
            f.write("  %-12s files=%-5d bytes=%d\n" % (
                d, by[d][0], by[d][1]))
        f.write("\nby_root_top_dir:\n")
        by = {}
        for r, s in root.items():
            d = r.split("/")[0] if "/" in r else "(root)"
            by.setdefault(d, [0, 0])
            by[d][0] += 1
            by[d][1] += s
        for d in sorted(by):
            f.write("  %-12s files=%-5d bytes=%d\n" % (
                d, by[d][0], by[d][1]))
    print("top=%d/%d root=%d/%d closure=%d jars=%d legacy=%d" % (
        len(top), top_total, len(root), root_total, len(closure),
        len(jars), len(legacy)))
    print("minimal_top=%d/%d minimal_root=%d/%d" % (
        len(manifest_top), man_top_total + man_src_total,
        len(root_manifest), man_root_total))
    return 0


if __name__ == "__main__":
    sys.exit(main())
