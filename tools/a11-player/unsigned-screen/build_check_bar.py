#!/usr/bin/env python3
"""Build a safe unsigned Qnx/Elf proof BAR: sys.a11check.

Mimics the player's system actions (run_native,permanent,hidden), has no
signature files, and carries a fully self-consistent SHA-512 manifest.
The entry script only writes a log and sleeps, so this cannot affect the
stock Android player.
"""
import base64, hashlib, os, shutil, struct, zipfile, zlib

ROOT = os.path.dirname(os.path.abspath(__file__))
OUT = os.path.join(ROOT, "sys.a11check.bar")
STAGE = os.path.join(ROOT, "check_stage")

PKGNAME = "sys.a11check"
PKGID = "gYABgA11CHECK00000000000-ns"
PKGVER = "10.3.3.1"
AUTHOR = "A11 Research"
AUTHORID = "gYAAgA11checkauthor000000000"
APPNAME = "A11 Check"
APPID = "gYAAgA11checkapplication000"
APPVERID = "gYAAgA11checkappversion0000"
DNAME = PKGNAME + "." + PKGID.replace("-", ".")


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
    if os.path.isdir(STAGE):
        shutil.rmtree(STAGE)
    os.makedirs(os.path.join(STAGE, "native", "sbin"))
    os.makedirs(os.path.join(STAGE, "META-INF"))

    script = """#!/bin/sh
echo "A11CHECK RUN uid=$(id) date=$(date)" > /dev/shmem/a11check.log
echo "A11CHECK ARGS $0 $*" >> /dev/shmem/a11check.log
sleep 600
"""
    with open(os.path.join(STAGE, "native", "sbin", "checkapp"), "w", newline="\n") as f:
        f.write(script)
    os.chmod(os.path.join(STAGE, "native", "sbin", "checkapp"), 0o755)

    with open(os.path.join(STAGE, "native", "icon.png"), "wb") as f:
        f.write(png(86, 86))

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
    <action system="true">run_native,permanent,hidden</action>
    <asset type="qnx/elf" entry="true">sbin/checkapp</asset>
</qnx>
""".format(pkgname=PKGNAME, appname=APPNAME, author=AUTHOR, pkgid=PKGID,
           authorid=AUTHORID, ver=PKGVER)
    with open(os.path.join(STAGE, "native", "bar-descriptor.xml"), "w", newline="\n") as f:
        f.write(descriptor)

    rels = []
    for root, _dirs, files in os.walk(os.path.join(STAGE, "native")):
        for fn in files:
            rels.append(os.path.relpath(os.path.join(root, fn), STAGE).replace(os.sep, "/"))
    rels.sort()

    sections = []
    for rel in rels:
        with open(os.path.join(STAGE, rel), "rb") as f:
            digest = base64.urlsafe_b64encode(hashlib.sha512(f.read()).digest()).decode().rstrip("=")
        sections.append("Archive-Asset-Name: {}\nArchive-Asset-SHA-512-Digest: {}\n".format(rel, digest))

    head = """Archive-Manifest-Version: 1.5
Archive-Created-By: a11check-builder 1.0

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
Entry-Point: app/native/sbin/checkapp
Entry-Point-Type: Qnx/Elf
Entry-Point-Icon: {{86x86}}native/icon.png
Entry-Point-Orientation: auto
Entry-Point-User-Actions: access_shared
Entry-Point-System-Actions: run_native,permanent,hidden
""".format(author=AUTHOR, authorid=AUTHORID, pkgname=PKGNAME, pkgid=PKGID,
           ver=PKGVER, verid=APPVERID, appname=APPNAME, appid=APPID)

    manifest = head + "\n" + "\n".join(sections)
    with open(os.path.join(STAGE, "META-INF", "MANIFEST.MF"), "w", newline="\n") as f:
        f.write(manifest)

    if os.path.exists(OUT):
        os.remove(OUT)
    with zipfile.ZipFile(OUT, "w", zipfile.ZIP_DEFLATED) as z:
        for rel in rels:
            zi = zipfile.ZipInfo(rel)
            zi.external_attr = (0o100755 if rel.endswith("checkapp") else 0o100644) << 16
            with open(os.path.join(STAGE, rel), "rb") as f:
                z.writestr(zi, f.read())
        zi = zipfile.ZipInfo("META-INF/MANIFEST.MF")
        zi.external_attr = 0o100644 << 16
        z.writestr(zi, manifest)

    print("dname:", DNAME)
    print("assets:", rels)
    print("wrote", OUT, os.path.getsize(OUT), "bytes")


if __name__ == "__main__":
    main()
