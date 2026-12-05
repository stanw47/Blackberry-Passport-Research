#!/usr/bin/env python3
"""Build the standalone A11 container BAR.

The 4.3 player is the blueprint: same package identity, QNX-side
android_launcher, app skeleton and entry point.  Its Android runtime payload
is replaced wholesale with the A11 system:

  native/system/bin/init          A11 container init (ELF)
  native/system/a11/              A11 ART, framework, libs, apex, root
  native/system/a11/root/         A11 /system equivalent (framework-res,
                                  fonts, i18n, tzdata, permissions)
  native/system/build.prop        A11 properties

No 4.3 runtime binaries, jars or libs are copied into the result.
"""
import base64
import hashlib
import os
import re
import shutil
import sys
import tarfile
import zipfile

ART = os.path.dirname(os.path.abspath(__file__))
TEMP = os.path.join(os.environ["TEMP"], "opencode", "bb")
STOCK = os.path.join(TEMP, "player43_stage",
                     "sys.android.gYABgKAOw1czN6neiAT72SGO.ns")
TOP = os.path.join(ART, "out", "a11player_top")
ROOT_TAR = os.path.join(ART, "out", "root_backup.tar")
INIT = os.path.join(ART, "out", "a11init")
STAGE = os.path.join(TEMP, "a11container_stage")
APP = os.path.join(STAGE, "sys.android.gYABgKAOw1czN6neiAT72SGO.ns")
OUT = os.path.join(TEMP, "sys.android.a11.container.bar")
SIGNER = os.path.join(ART, "sign_bar.py")

# Payload pieces that are development-only, not part of the A11 system.
SKIP_TOP = {
    "a11shell", "a11_boot.sh", "a11_incoming.sh",
    "a11_restore_43.sh", "a11boot_start.sh", "run_zygote.sh",
    "proc_self_task",
}

# A11 /system trees that are runtime data, not needed by the player.  The
# application/priv-app trees are the LineageOS system UI image; the A11
# container starts apps directly through ART and does not run them.
ROOT_KEEP = ("etc", "fonts", "framework", "i18n", "tzdata", "system_ext",
             "app")
APP_KEEP = ("A11Home", "mapprobe", "index.txt")

A11_PROP = """\
# A11 container build properties
ro.build.version.sdk=30
ro.build.version.release=11
ro.build.version.codename=REL
ro.build.version.incremental=a11-container
ro.build.type=user
ro.build.tags=release-keys
ro.debuggable=0
ro.product.cpu.abi=armeabi-v7a
ro.product.cpu.abi2=armeabi
ro.product.board=passport
ro.product.brand=blackberry
ro.product.device=passport
ro.product.manufacturer=BlackBerry
ro.product.model=Passport
ro.product.name=passport
ro.sf.lcd_density=453
ro.zygote=zygote32
"""


def eprint(*a):
    print(*a, file=sys.stderr)


def urlsafe(digest):
    return base64.urlsafe_b64encode(digest).decode().rstrip("=")


def sha512_file(path):
    h = hashlib.sha512()
    with open(path, "rb") as f:
        for chunk in iter(lambda: f.read(1024 * 1024), b""):
            h.update(chunk)
    return h.digest()


def copy_file(src, dst, mode):
    os.makedirs(os.path.dirname(dst), exist_ok=True)
    shutil.copyfile(src, dst)
    os.chmod(dst, mode)


def is_elf(path):
    try:
        with open(path, "rb") as f:
            return f.read(4) == b"\x7fELF"
    except OSError:
        return False


def copy_container():
    os.makedirs(os.path.join(APP, "native", "sbin"), exist_ok=True)
    for name in ("blackberry-tablet.xml", "default.cfg", "autolaunch.cfg",
                 "version.txt"):
        copy_file(os.path.join(STOCK, "native", name),
                  os.path.join(APP, "native", name), 0o644)
    for sub in ("images", "sbin"):
        src = os.path.join(STOCK, "native", sub)
        for dp, dn, fn in os.walk(src):
            rel = os.path.relpath(dp, src)
            for f in fn:
                s = os.path.join(dp, f)
                d = os.path.join(APP, "native", sub,
                                 f if rel == "." else os.path.join(rel, f))
                copy_file(s, d, 0o755 if sub == "sbin" else 0o644)
    pub = os.path.join(STOCK, "public", "native")
    for f in os.listdir(pub):
        copy_file(os.path.join(pub, f),
                  os.path.join(APP, "public", "native", f), 0o644)

    # The stock launcher forks this wrapper before exec'ing init.  The A11
    # init owns core startup, so the wrapper is a successful no-op.  The
    # other stock lifecycle scripts are kept because the installer expects
    # restart-android-core.sh to exist when it marks the app executable.
    scripts = os.path.join(APP, "native", "scripts")
    os.makedirs(scripts, exist_ok=True)
    src_scripts = os.path.join(STOCK, "native", "scripts")
    for f in os.listdir(src_scripts):
        s = os.path.join(src_scripts, f)
        if os.path.isfile(s):
            copy_file(s, os.path.join(scripts, f), 0o755)
    wrapper = os.path.join(scripts, "restart-android-core-wrapper.sh")
    with open(wrapper, "w", newline="\n") as f:
        f.write("#!/bin/sh\n"
                "# A11 container: system/bin/init starts the A11 core.\n"
                "exit 0\n")
    os.chmod(wrapper, 0o755)

    # Our own init.cfg (the stock one is a 4.3 init.rc, not used by a11init).
    with open(os.path.join(APP, "native", "init.cfg"), "w",
              newline="\n") as f:
        f.write("# A11 container boot configuration.\n"
                "# The QNX-side android_launcher execs system/bin/init;\n"
                "# a11init sets up the A11 ART environment and starts the\n"
                "# display server and player.\n"
                "a11.home=system/a11\n"
                "a11.init=system/bin/init\n")


def copy_payload():
    a11 = os.path.join(APP, "native", "system", "a11")
    os.makedirs(a11, exist_ok=True)

    names = sorted(os.listdir(TOP))
    for name in names:
        if name in SKIP_TOP:
            continue
        src = os.path.join(TOP, name)
        if os.path.isfile(src):
            copy_file(src, os.path.join(a11, name),
                      0o755 if is_elf(src) or name.endswith(".sh") else 0o644)

    # Library dirs in LD_LIBRARY_PATH precedence order.  A later directory's
    # copy of the same soname is shadowed by the earlier one, so dropping it
    # is behaviour-preserving and saves ~66 MB in the BAR.
    libdirs = ["shim", "stubs", "libs", "androidlibs", "syslib", "servlibs"]
    absolute_keep = {
        "androidlibs/libandroid_runtime.so",
        "androidlibs/libhwui.so",
        "androidlibs/libsqlite.so",
    }
    seen = set()
    for name in libdirs:
        src = os.path.join(TOP, name)
        if not os.path.isdir(src):
            continue
        for dp, dn, fn in os.walk(src):
            rel = os.path.relpath(dp, src)
            for f in fn:
                rname = name + "/" + (
                    f if rel == "." else os.path.join(rel, f)).replace(
                        os.sep, "/")
                if rname not in absolute_keep and f in seen:
                    continue
                seen.add(f)
                s = os.path.join(dp, f)
                d = os.path.join(a11, name,
                                 f if rel == "." else os.path.join(rel, f))
                mode = 0o755 if (f.endswith(".so") or is_elf(s)) else 0o644
                copy_file(s, d, mode)

    # Remaining payload dirs are not on the library search path.
    for name in names:
        if name in SKIP_TOP or name in libdirs:
            continue
        src = os.path.join(TOP, name)
        if not os.path.isdir(src):
            continue
        for dp, dn, fn in os.walk(src):
            rel = os.path.relpath(dp, src)
            for f in fn:
                s = os.path.join(dp, f)
                d = os.path.join(a11, name,
                                 f if rel == "." else os.path.join(rel, f))
                mode = 0o755 if (f.endswith(".so") or is_elf(s)) else 0o644
                copy_file(s, d, mode)

    # The probe maps /proc/self/task here.
    os.makedirs(os.path.join(a11, "proc_self_task"), exist_ok=True)

    # Overlay the freshly built runtime binaries.  a11player_top is a staged
    # snapshot; the probe and compat shim are rebuilt from source.
    for name in ("a11artprobe", "a11dispd"):
        src = os.path.join(ART, "out", name)
        if os.path.exists(src):
            copy_file(src, os.path.join(a11, name), 0o755)
    copy_file(os.path.join(ART, "out", "liba11compat.so"),
              os.path.join(a11, "shim", "liba11compat.so"), 0o755)
    copy_file(os.path.join(ART, "out", "a11helper.jar"),
              os.path.join(a11, "a11helper.jar"), 0o644)

    # A11 system root subset.
    root = os.path.join(a11, "root")
    os.makedirs(root, exist_ok=True)
    kept = 0
    with tarfile.open(ROOT_TAR, "r:") as tf:
        for m in tf:
            if not m.isfile():
                continue
            rel = m.name.strip("./")
            if rel.startswith("root/"):
                rel = rel[5:]
            if not rel or rel.split("/")[0] not in ROOT_KEEP:
                continue
            if rel.startswith("app/"):
                sub = rel.split("/")[1]
                if sub not in APP_KEEP:
                    continue
            if rel.startswith("fonts/"):
                base = rel.split("/")[-1]
                if not (base.startswith("Roboto") or
                        base in ("DroidSansMono.ttf",
                                 "NotoSansSymbols-Regular-Subsetted.ttf")):
                    # Keep the initial container lean: the 72 MB of CJK and
                    # emoji fonts are not needed to bring ART up.
                    continue
            data = tf.extractfile(m).read()
            if rel == "app/index.txt":
                # A11Bridge reads the APK path from this index; point it at
                # the installed container instead of the development tree.
                built = ("com.example.mapprobe|"
                         "com.example.mapprobe.MainActivity|"
                         "/apps/sys.android.gYABgKAOw1czN6neiAT72SGO.ns/"
                         "native/system/a11/root/app/mapprobe/mapprobe.apk\n")
                data = built.encode("ascii")
            dst = os.path.join(root, *rel.split("/"))
            os.makedirs(os.path.dirname(dst), exist_ok=True)
            with open(dst, "wb") as f:
                f.write(data)
            os.chmod(dst, m.mode & 0o777 or 0o644)
            kept += 1
    eprint("root files kept:", kept)

    with open(os.path.join(root, "build.prop"), "w", newline="\n") as f:
        f.write(A11_PROP)


def build_manifest():
    rels = []
    for dp, dn, fn in os.walk(APP):
        rel = os.path.relpath(dp, APP)
        if rel.split(os.sep)[0] == "META-INF":
            continue
        for f in fn:
            full = os.path.join(dp, f)
            r = os.path.relpath(full, APP).replace(os.sep, "/")
            rels.append(r)
    rels.sort()

    blocks = [
        ["Archive-Manifest-Version: 1.5",
         "Archive-Created-By: A11 Container Builder 1.0"],
        ["Package-Type: application",
         "Package-Author: Research In Motion Limited",
         "Package-Author-Id: gYAAgNpMbwE-hW4khx0h8BidUeI",
         "Package-Name: sys.android",
         "Package-Id: gYABgKAOw1czN6neiAT72SGO-ns",
         "Package-Version: 11.0.0.0",
         "Package-Version-Id: gYACgA11Container0000000000",
         "Package-Architecture: armle-v7",
         "Package-Author-Certificate-Hash: unset",
         "Package-Issue-Date: 2026-11-15T00:00:00Z"],
        ["Application-Name: BlackBerry Runtime",
         "Application-Id: gYADgKgDs8L2w0T8Pv1uftSS7mU",
         "Application-Description: A11 Runtime",
         "Application-Version: 11.0.0.0",
         "Application-Version-Id: gYAEgA11Container0000000000",
         "Application-Requires-System: BlackBerry 10/10.3.0.0",
         "Application-Development-Mode: false"],
        ["Entry-Point-Name: BlackBerry Runtime",
         "Entry-Point-Key: e1",
         "Entry-Point: app/native/sbin/android_launcher",
         "Entry-Point-Type: Qnx/Elf",
         "Entry-Point-Icon: native/icon.png",
         "Entry-Point-Splash-Screen: {1024x600}native/splash-landscape.png:"
         "{600x1024}native/splash-portrait.png",
         "Entry-Point-Orientation: auto",
         "Entry-Point-User-Actions: access_shared,android_player",
         "Entry-Point-System-Actions: "
         "_sys_use_consumer_push,run_native,permanent,hidden,run_native"],
    ]
    # BAR v1.5 header: single CRLF between fields, a blank line between
    # field groups (this is what the installer's manifest parser expects).
    header = ("\r\n\r\n".join("\r\n".join(b) for b in blocks) +
              "\r\n\r\n").encode("ascii")

    sections = []
    for rel in rels:
        full = os.path.join(APP, *rel.split("/"))
        digest = urlsafe(sha512_file(full))
        sec = ("Archive-Asset-Name: %s\r\n"
               "Archive-Asset-SHA-512-Digest: %s\r\n" % (rel, digest))
        if is_elf(full):
            sec += "Archive-Asset-Type: qnx/elf\r\n"
        sec += "\r\n"
        sections.append(sec.encode("ascii"))

    return header, rels, sections


def write_bar(header, rels, sections):
    dirs = []
    for dp, dn, fn in os.walk(APP):
        rel = os.path.relpath(dp, APP).replace(os.sep, "/")
        if rel == "." or rel.split("/")[0] == "META-INF":
            continue
        dirs.append(rel)
    dirs.sort(key=lambda p: (p.count("/"), p))

    if os.path.exists(OUT):
        os.remove(OUT)
    with zipfile.ZipFile(OUT, "w", zipfile.ZIP_DEFLATED) as z:
        for rel in dirs:
            zi = zipfile.ZipInfo(rel + "/")
            zi.external_attr = (0o40755 << 16) | 0x10
            z.writestr(zi, b"")
        for rel in rels:
            full = os.path.join(APP, *rel.split("/"))
            mode = 0o755 if (is_elf(full) or rel.endswith(".sh")) else 0o644
            zi = zipfile.ZipInfo(rel)
            zi.date_time = (2026, 11, 15, 0, 0, 0)
            zi.external_attr = (mode & 0xFFFF) << 16
            zi.compress_type = zipfile.ZIP_DEFLATED
            z.writestr(zi, open(full, "rb").read())
        zi = zipfile.ZipInfo("META-INF/MANIFEST.MF")
        zi.date_time = (2026, 11, 15, 0, 0, 0)
        zi.external_attr = (0o644 << 16)
        zi.compress_type = zipfile.ZIP_DEFLATED
        z.writestr(zi, header + b"".join(sections))
    return len(dirs), len(rels)


def main():
    if os.path.isdir(STAGE):
        shutil.rmtree(STAGE)
    os.makedirs(APP)

    copy_container()
    copy_payload()
    copy_file(INIT, os.path.join(APP, "native", "system", "bin", "init"),
              0o755)
    for name in ("build.prop", "build.cfg"):
        with open(os.path.join(APP, "native", "system", name), "w",
                  newline="\n") as f:
            f.write(A11_PROP)

    header, rels, sections = build_manifest()
    ndirs, nfiles = write_bar(header, rels, sections)
    eprint("staged %d files, %d dirs" % (nfiles, ndirs))
    eprint("unsigned bar: %d bytes" % os.path.getsize(OUT))

    import subprocess
    py = sys.executable
    signed = os.path.join(TEMP, "sys.android.a11.container.signed.bar")
    rc = subprocess.call([py, SIGNER, "--bar", OUT, "--out", signed])
    if rc != 0:
        return rc
    eprint("signed bar:", os.path.getsize(signed), "bytes")
    return 0


if __name__ == "__main__":
    sys.exit(main())
