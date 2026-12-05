#!/usr/bin/env python3
"""Build the unpacked BAR directory the BB10 installer expects for an APK.

This mirrors the factory `Apk2Bar` output:
  META-INF/MANIFEST.MF
  android/<apk>
  android/res/{160,240,320,480}/ic_launcher.png

User-installed apps get no `Entry-Point-System-Actions`; `permanent` is only
for preinstalled system packages and would make the app uninstallable.

Usage:
  build_apk_card.py --apk app.apk --out out/cards/app \
      --package com.example.app --activity com.example.app.MainActivity \
      --label "Example" --version 2.999 --version-code 59 \
      --icon-entry res/o-.png
"""
import argparse
import base64
import hashlib
import io
import os
import shutil
import zipfile

from PIL import Image, ImageDraw, ImageFont

ICON_SIZES = [("160", 48), ("240", 72), ("320", 96), ("480", 144)]


def sha512_digest(path):
    h = hashlib.sha512()
    with open(path, "rb") as f:
        for chunk in iter(lambda: f.read(1 << 20), b""):
            h.update(chunk)
    return base64.urlsafe_b64encode(h.digest()).decode()


def _letter_icon(label, size=144):
    im = Image.new("RGBA", (size, size), (27, 77, 138, 255))
    draw = ImageDraw.Draw(im)
    try:
        font = ImageFont.truetype("C:/Windows/Fonts/arialbd.ttf", 92)
    except Exception:
        font = ImageFont.load_default()
    text = (label or "?")[:1].upper()
    try:
        box = draw.textbbox((0, 0), text, font=font)
        tw, th = box[2] - box[0], box[3] - box[1]
    except Exception:
        tw, th = (40, 60)
    draw.text(((size - tw) // 2, (size - th) // 2 - 8), text,
              fill=(255, 255, 255, 255), font=font)
    return im


def make_icons(apk, entry, out_root, label):
    data = None
    if entry:
        try:
            with zipfile.ZipFile(apk) as z:
                data = z.read(entry)
        except Exception:
            data = None
    if data:
        try:
            im = Image.open(io.BytesIO(data)).convert("RGBA")
        except Exception:
            im = _letter_icon(label)
    else:
        im = _letter_icon(label)
    # center-crop to a square so the four sizes stay consistent
    side = min(im.width, im.height)
    left = (im.width - side) // 2
    top = (im.height - side) // 2
    im = im.crop((left, top, left + side, top + side))
    rels = []
    for dpi, px in ICON_SIZES:
        d = os.path.join(out_root, "android", "res", dpi)
        os.makedirs(d, exist_ok=True)
        p = os.path.join(d, "ic_launcher.png")
        im.resize((px, px), Image.LANCZOS).save(p, "PNG")
        rels.append("android/res/%s/ic_launcher.png" % dpi)
    # The stock BAR install_apk path copies the card icon from native/.
    nd = os.path.join(out_root, "native")
    os.makedirs(nd, exist_ok=True)
    native_rel = "native/icon.png"
    im.resize((144, 144), Image.LANCZOS).save(
        os.path.join(out_root, native_rel), "PNG")
    return rels, native_rel


def version_display(version, version_code):
    code = "".join(c for c in (version_code or "") if c.isdigit())
    if code:
        return "1.0.0.%s" % code
    return version or "1.0.0.0"


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--apk", required=True)
    ap.add_argument("--out", required=True)
    ap.add_argument("--package", required=True)
    ap.add_argument("--activity", required=True)
    ap.add_argument("--label", required=True)
    ap.add_argument("--version", default="1.0")
    ap.add_argument("--version-code", default="")
    ap.add_argument("--icon-entry", default="")
    ap.add_argument("--user-actions",
                    default="access_shared,access_internet,play_audio,"
                            "post_notification")
    # Leave empty for normal user-installed apps.  "permanent" is only for
    # preinstalled system packages.
    ap.add_argument("--system-actions", default="")
    args = ap.parse_args()

    pkg = args.package
    label = args.label
    author = label
    pkg_id = ("andr" + "".join(
        c for c in pkg.title() if c.isalnum()))[:27].ljust(27, "0")
    author_id = ("andr" + "".join(
        c for c in author if c.isalnum()))[:27].ljust(27, "0")
    app_id = ("andr" + "".join(
        c for c in (pkg + "app").title() if c.isalnum()))[:27].ljust(27, "0")
    ver_id = ("andr" + "".join(
        c for c in (pkg + "ver").title() if c.isalnum()))[:27].ljust(27, "0")
    ver = version_display(args.version, args.version_code)

    out = os.path.abspath(args.out)
    if os.path.isdir(out):
        shutil.rmtree(out)
    os.makedirs(os.path.join(out, "META-INF"))
    os.makedirs(os.path.join(out, "android"))

    apk_name = os.path.basename(args.apk)
    apk_dst = os.path.join(out, "android", apk_name)
    shutil.copy2(args.apk, apk_dst)
    icon_rels, native_rel = make_icons(
        args.apk, args.icon_entry, out, label)
    uri = "android://%s?activity-name=%s" % (pkg, args.activity)

    assets = []
    for rel in icon_rels + [native_rel, "android/" + apk_name]:
        assets.append((rel, sha512_digest(os.path.join(out, rel))))

    icon_field = "{144x144}%s" % native_rel
    lines = [
        "Archive-Manifest-Version: 1.5",
        "Archive-Created-By: Embedded Apk2Bar version 1.0",
        "",
        "Package-Author: %s" % author,
        "Package-Author-Id: %s" % author_id,
        "Package-Name: %s" % pkg,
        "Package-Description: %s" % pkg,
        "Package-Id: %s" % pkg_id,
        "Package-Version: %s" % ver,
        "Package-Version-Id: %s" % ver_id,
        "Package-Type: application",
        "Package-Architecture: armle-v7",
        "",
        "Application-Name: %s" % label,
        "Application-Description: %s %s" % (label, args.version),
        "Application-Id: %s" % app_id,
        "Application-Version: %s" % ver,
        "Application-Version-Id: %s" % ver_id,
        "",
        "Entry-Point-Name: %s" % label,
        "Entry-Point-Icon: %s" % icon_field,
        "Entry-Point-Type: Qnx/Android",
        "Entry-Point: %s" % uri,
        "Entry-Point-User-Actions: %s" % args.user_actions,
    ]
    if args.system_actions:
        lines.append("Entry-Point-System-Actions: %s" % args.system_actions)
    for rel, digest in assets:
        lines += ["", "Archive-Asset-Name: %s" % rel,
                  "Archive-Asset-SHA-512-Digest: %s" % digest]
    manifest = "\n".join(lines) + "\n"
    with open(os.path.join(out, "META-INF", "MANIFEST.MF"), "w",
              newline="\n") as f:
        f.write(manifest)

    dname = pkg + "." + pkg_id.replace("-", ".")
    print("built   :", out)
    print("package :", pkg)
    print("dname   :", dname)
    print("uri     :", uri)
    print("icons   :", ", ".join(icon_rels + [native_rel]))
    print("manifest:")
    print(manifest)


if __name__ == "__main__":
    main()
