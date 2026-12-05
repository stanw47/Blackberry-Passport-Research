#!/usr/bin/env python3
"""Extract focused installer evidence from a dexdump -d report.

The report from dexdump on Windows is UTF-16LE with a BOM.  This script
tracks the current class and method while scanning, then prints only the
relevant method blocks and string constants.
"""
import re
import sys

DUMP = sys.argv[1] if len(sys.argv) > 1 else r"C:\Users\STANLE~1\AppData\Local\Temp\opencode\services_dump.txt"

CLASS_RE = re.compile(r"Class descriptor\s*:\s*'(L[^']+;)'")
METHOD_RE = re.compile(r"name\s*:\s*'([^']+)'")
TYPE_RE = re.compile(r"type\s*:\s*'([^']+)'")
STR_RE = re.compile(r'const-string(?:/jumbo)?\s+v\d+,\s+"([^"]*)"')

KEYS = (
    "apk::create_manifest", "apk::go", "apk::done", "apk::cleanup_manifest",
    "apkDir", "apkFile", "apkName", "apkPath", "apkStr", "apkStream",
    "apk_manifest_", "apk_ia_", "apk_cleanup_",
    "android_install_", "android_uninstall_", "package_location",
    "create_manifest", "doneMessage", "manifest file", "MANIFEST.MF",
)


def main():
    with open(DUMP, encoding="utf-16") as f:
        lines = f.read().splitlines()
    print("lines:", len(lines))

    cur_class = ""
    cur_method = ""
    cur_type = ""
    hits = []
    for i, line in enumerate(lines):
        m = CLASS_RE.search(line)
        if m:
            cur_class = m.group(1)
            cur_method = ""
            cur_type = ""
        m = METHOD_RE.search(line)
        if m:
            cur_method = m.group(1)
        m = TYPE_RE.search(line)
        if m:
            cur_type = m.group(1)
        if any(k in line for k in KEYS):
            hits.append((i, cur_class, cur_method, cur_type, line.strip()))

    print("\n=== keyword hits (%d) ===" % len(hits))
    last = None
    for i, cls, meth, typ, line in hits:
        key = (cls, meth)
        if key != last:
            print("\n--- %s :: %s%s" % (cls, meth, typ))
            last = key
        print("%7d  %s" % (i + 1, line))

    targets = (
        "Lcom/qnx/internal/installer/Apk2Bar;",
        "Lcom/qnx/internal/installer/AndroidManifest;",
        "Lcom/qnx/internal/installer/IQNXInstallerService;",
        "Lcom/qnx/internal/installer/IQNXInstallerService$Stub;",
        "Lcom/android/server/pm/QNXInstallerService;",
    )
    print("\n=== target class method/string blocks ===")
    for target in targets:
        start = None
        for i, line in enumerate(lines):
            m = CLASS_RE.search(line)
            if m and m.group(1) == target:
                start = i
                break
        if start is None:
            print("\n### %s NOT FOUND" % target)
            continue
        end = len(lines)
        for j in range(start + 1, len(lines)):
            if CLASS_RE.search(lines[j]):
                end = j
                break
        print("\n### %s  (lines %d-%d)" % (target, start + 1, end))
        for i in range(start, end):
            line = lines[i]
            if (
                "name          :" in line
                or "type          :" in line
                or "const-string" in line
                or any(k in line for k in KEYS)
                or "#0" in line
                or "#1" in line
                or "#2" in line
                or "#3" in line
                or "#4" in line
                or "#5" in line
            ):
                print("%7d  %s" % (i + 1, line.rstrip()))
        print()


if __name__ == "__main__":
    main()
