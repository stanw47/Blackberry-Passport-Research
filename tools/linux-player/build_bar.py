#!/usr/bin/env python3
"""Build a valid unsigned QNX/ELF BAR for the Linux player.

Generic version of the proven unsigned BAR builder.  The stage directory must
contain native/sbin/<entry>; the builder adds the icon, descriptor, complete
SHA-512 manifest and ZIP archive.  Use --hidden for the silent player; omit it
for the visible Store.

Usage:
  python build_bar.py --stage bar-store --out sys.linuxstore.bar \
    --name sys.linuxstore --appname "Linux Store" \
    --pkgid gYABgLINUXSTORE00000000000-ns \
    --author "Linux Player Research" --authorid gYAAgLINUXSTOREauthor000000 \
    --appid gYAAgLINUXSTOREapp00000000 --ver 1.0.0 --entry sbin/linuxstore
"""
import argparse
import base64
import hashlib
import os
import shutil
import struct
import zipfile
import zlib


def png(width, height, rgba=(0x1B, 0x4D, 0x8A, 0xFF)):
    def chunk(typ, data):
        c = typ + data
        return struct.pack(">I", len(data)) + c + struct.pack(">I", zlib.crc32(c) & 0xFFFFFFFF)
    sig = b"\x89PNG\r\n\x1a\n"
    ihdr = struct.pack(">IIBBBBB", width, height, 8, 6, 0, 0, 0)
    raw = b"".join(b"\x00" + bytes(rgba) * width for _ in range(height))
    idat = zlib.compress(raw, 9)
    return sig + chunk(b"IHDR", ihdr) + chunk(b"IDAT", idat) + chunk(b"IEND", b"")


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--stage", required=True)
    ap.add_argument("--out", required=True)
    ap.add_argument("--name", required=True)
    ap.add_argument("--appname", required=True)
    ap.add_argument("--pkgid", required=True)
    ap.add_argument("--author", required=True)
    ap.add_argument("--authorid", required=True)
    ap.add_argument("--appid", required=True)
    ap.add_argument("--verid", default="", help="optional 27-char version id")
    ap.add_argument("--ver", default="1.0.0.1")
    ap.add_argument("--entry", required=True, help="path under native/, e.g. sbin/linuxstore")
    ap.add_argument("--invoke-uri", default="", help="optional URI scheme, e.g. linuxstore")
    ap.add_argument("--hidden", action="store_true")
    args = ap.parse_args()

    stage = os.path.abspath(args.stage)
    native = os.path.join(stage, "native")
    entry = os.path.join(native, args.entry.replace("/", os.sep))
    if not os.path.isfile(entry):
        raise SystemExit("missing entry: " + entry)
    os.chmod(entry, 0o755)

    icon = os.path.join(native, "icon.png")
    if not os.path.isfile(icon):
        with open(icon, "wb") as f:
            f.write(png(86, 86))

    system_actions = "run_native,permanent,hidden" if args.hidden else "run_native"
    invoke = ""
    if args.invoke_uri:
        invoke = """    <invoke-target id="{pkgname}">
        <invoke-target-type>application</invoke-target-type>
        <filter>
            <action>bb.action.OPEN</action>
            <mime-type>*</mime-type>
            <property var="uris" value="{uri}:"/>
        </filter>
    </invoke-target>
""".format(pkgname=args.name, uri=args.invoke_uri)
    descriptor = """<?xml version="1.0" encoding="utf-8" standalone="no"?>
<qnx xmlns="http://www.qnx.com/schemas/application/1.0">
    <id>{pkgname}</id>
    <name>{appname}</name>
    <publisher>{author}</publisher>
    <packageId>{pkgid}</packageId>
    <authorId>{authorid}</authorId>
    <platformArchitecture>armle-v7</platformArchitecture>
    <versionNumber>{ver}</versionNumber>
    <buildId>1</buildId>
    <icon><image>icon.png</image></icon>
    <action>access_shared</action>
    <action system="true">{actions}</action>
    <asset type="qnx/elf" entry="true">{entry}</asset>
{invoke}</qnx>
""".format(pkgname=args.name, appname=args.appname, author=args.author,
           pkgid=args.pkgid, authorid=args.authorid, ver=args.ver,
           actions=system_actions, entry=args.entry, invoke=invoke)
    with open(os.path.join(native, "bar-descriptor.xml"), "w", newline="\n") as f:
        f.write(descriptor)

    rels = []
    for root, _dirs, files in os.walk(native):
        for fn in files:
            rels.append(os.path.relpath(os.path.join(root, fn), stage).replace(os.sep, "/"))
    rels.sort()

    sections = []
    for rel in rels:
        with open(os.path.join(stage, rel), "rb") as f:
            digest = base64.urlsafe_b64encode(hashlib.sha512(f.read()).digest()).decode().rstrip("=")
        sections.append("Archive-Asset-Name: {}\nArchive-Asset-SHA-512-Digest: {}\n".format(rel, digest))

    manifest = """Archive-Manifest-Version: 1.5
Archive-Created-By: linux-player-builder 1.0

Package-Type: application
Package-Author: {author}
Package-Author-Id: {authorid}
Package-Name: {pkgname}
Package-Id: {pkgid}
Package-Version: {ver}
Package-Version-Id: {verid}
Package-Architecture: armle-v7

Application-Name: {appname}
Application-Id: {appid}
Application-Version: {ver}
Application-Version-Id: {verid}
Application-Development-Mode: false

Entry-Point-Name: {appname}
Entry-Point-Key: e1
Entry-Point: app/native/{entry}
Entry-Point-Type: Qnx/Elf
Entry-Point-Icon: {{86x86}}native/icon.png
Entry-Point-Orientation: auto
Entry-Point-User-Actions: access_shared
Entry-Point-System-Actions: {actions}
""".format(author=args.author, authorid=args.authorid, pkgname=args.name,
           pkgid=args.pkgid, ver=args.ver,
           verid=(args.verid or args.appid + "v"),
           appname=args.appname, appid=args.appid, entry=args.entry,
           actions=system_actions)
    manifest = manifest + "\n" + "\n".join(sections)

    out = os.path.abspath(args.out)
    if os.path.exists(out):
        os.remove(out)
    with zipfile.ZipFile(out, "w", zipfile.ZIP_DEFLATED) as z:
        for rel in rels:
            zi = zipfile.ZipInfo(rel)
            zi.external_attr = (0o100755 if rel.startswith("native/sbin/") else 0o100644) << 16
            with open(os.path.join(stage, rel), "rb") as f:
                z.writestr(zi, f.read())
        zi = zipfile.ZipInfo("META-INF/MANIFEST.MF")
        zi.external_attr = 0o100644 << 16
        z.writestr(zi, manifest)

    print("package:", args.name)
    print("entry:", "app/native/" + args.entry)
    print("actions:", system_actions)
    print("assets:", rels)
    print("wrote", out, os.path.getsize(out), "bytes")


if __name__ == "__main__":
    main()
