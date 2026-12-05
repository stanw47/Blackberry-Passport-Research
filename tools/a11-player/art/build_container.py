#!/usr/bin/env python3
"""Build the lean A11 runtime core for the BB10 player replacement.

Outputs:
  out/container/root        selected A11 /system tree
  out/container/top         A11 runtime libs/jars/tools
  out/container/root_min.tar
  out/container/top_min.tar
  out/container/PROFILE.txt
"""
import os
import shutil
import tarfile

HERE = os.path.dirname(os.path.abspath(__file__))
OUT = os.path.join(HERE, "out")
CONT = os.path.join(OUT, "container")
ROOT_TAR = os.path.join(OUT, "root_backup.tar")
TOP_SRC = os.path.join(OUT, "a11player_top")
ROOT_FULL = os.path.join(CONT, "root_full")
ROOT_MIN = os.path.join(CONT, "root")
TOP_MIN = os.path.join(CONT, "top")
STUB_EXT = os.path.join(CONT, "stub_extservices", "ExtServices.apk")

KEEP_APP = [
    "A11Home", "MapProbe", "CertInstaller", "KeyChain", "ExtShared",
]
KEEP_PRIV = [
    "PermissionController", "SettingsProvider", "MediaProviderLegacy",
    "ExternalStorageProvider", "PackageInstaller", "Shell",
    "NetworkPermissionConfig", "LineageSettingsProvider",
]


def copytree(src, dst):
    if os.path.isdir(src):
        shutil.copytree(src, dst, dirs_exist_ok=True)
    elif os.path.isfile(src):
        os.makedirs(os.path.dirname(dst), exist_ok=True)
        shutil.copy2(src, dst)


def extract_root():
    marker = os.path.join(ROOT_FULL, "root", "framework", "framework-res.apk")
    if os.path.exists(marker):
        return
    if os.path.exists(ROOT_FULL):
        shutil.rmtree(ROOT_FULL)
    os.makedirs(ROOT_FULL, exist_ok=True)
    with tarfile.open(ROOT_TAR, "r:") as t:
        t.extractall(ROOT_FULL)
    print("extracted", ROOT_TAR)


def build_root():
    if os.path.exists(ROOT_MIN):
        shutil.rmtree(ROOT_MIN)
    os.makedirs(ROOT_MIN)
    src = os.path.join(ROOT_FULL, "root")
    # config/read-only payload
    for rel in ("etc", "i18n", "tzdata", "system_ext", "fonts"):
        copytree(os.path.join(src, rel), os.path.join(ROOT_MIN, rel))
    for rel in ("framework/framework-res.apk",
                "framework/org.lineageos.platform-res.apk"):
        copytree(os.path.join(src, rel), os.path.join(ROOT_MIN, rel))
    # selected applications
    for name in KEEP_APP:
        copytree(os.path.join(src, "app", name),
                 os.path.join(ROOT_MIN, "app", name))
    for name in KEEP_PRIV:
        copytree(os.path.join(src, "priv-app", name),
                 os.path.join(ROOT_MIN, "priv-app", name))
    # ExtServices must be the manifest-only stub, not the 3 MB real APK.
    ext_dir = os.path.join(ROOT_MIN, "priv-app", "ExtServices")
    if os.path.exists(ext_dir):
        shutil.rmtree(ext_dir)
    os.makedirs(ext_dir)
    shutil.copy2(STUB_EXT, os.path.join(ext_dir, "ExtServices.apk"))
    # data: keep settings/permissions but force a fresh package scan
    data_src = os.path.join(src, "data")
    if os.path.isdir(data_src):
        shutil.copytree(data_src, os.path.join(ROOT_MIN, "data"),
                        dirs_exist_ok=True)
    data = os.path.join(ROOT_MIN, "data")
    for rel in ("system/package_cache", "data", "system/install_sessions"):
        p = os.path.join(data, rel)
        if os.path.exists(p):
            shutil.rmtree(p)
    for rel in ("system/packages.xml", "system/packages.list",
                "system/packages-backup.xml",
                "system/users/0/package-restrictions.xml"):
        p = os.path.join(data, rel)
        if os.path.exists(p):
            os.remove(p)
    # keep the data dirs PM expects
    for rel in ("app", "system", "misc_de/0/apexdata/com.android.permission"):
        os.makedirs(os.path.join(data, rel), exist_ok=True)
    print("built lean root", ROOT_MIN)


def build_top():
    if os.path.exists(TOP_MIN):
        shutil.rmtree(TOP_MIN)
    shutil.copytree(TOP_SRC, TOP_MIN)
    overrides = {
        "faketest.jar": os.path.join(OUT, "faketest_bridge.jar"),
        "a11dispd": os.path.join(OUT, "a11dispd"),
        "a11artprobe": os.path.join(OUT, "a11artprobe"),
        "shim/liba11compat.so": os.path.join(OUT, "liba11compat.so"),
        "libs/libandroid_servers.so":
            os.path.join(OUT, "libandroid_servers_stub.so"),
        "stubs/libandroid_servers.so":
            os.path.join(OUT, "libandroid_servers_stub.so"),
    }
    for rel, src in overrides.items():
        dst = os.path.join(TOP_MIN, rel)
        os.makedirs(os.path.dirname(dst), exist_ok=True)
        shutil.copy2(src, dst)
    pdf = os.path.join(OUT, "libpdfium_stub.so")
    if os.path.exists(pdf):
        shutil.copy2(pdf, os.path.join(TOP_MIN, "stubs", "libpdfium.so"))
    print("built lean top", TOP_MIN)


def make_tars():
    root_tar = os.path.join(CONT, "root_min.tar")
    top_tar = os.path.join(CONT, "top_min.tar")
    for p in (root_tar, top_tar):
        if os.path.exists(p):
            os.remove(p)
    with tarfile.open(root_tar, "w") as t:
        t.add(ROOT_MIN, arcname="root")
    with tarfile.open(top_tar, "w") as t:
        for name in sorted(os.listdir(TOP_MIN)):
            t.add(os.path.join(TOP_MIN, name), arcname=name)
    print("wrote", root_tar, os.path.getsize(root_tar))
    print("wrote", top_tar, os.path.getsize(top_tar))
    return root_tar, top_tar


def profile():
    lines = ["A11 lean container profile", ""]
    lines.append("root packages:")
    for group in ("app", "priv-app"):
        base = os.path.join(ROOT_MIN, group)
        for name in sorted(os.listdir(base)):
            p = os.path.join(base, name, name + ".apk")
            sz = os.path.getsize(p) if os.path.exists(p) else 0
            lines.append("  %s/%s  %d" % (group, name, sz))
    lines.append("")
    for rel in ("faketest.jar", "a11dispd", "a11artprobe",
                "shim/liba11compat.so", "libs/libandroid_servers.so"):
        p = os.path.join(TOP_MIN, rel)
        lines.append("top/%s  %d" % (rel, os.path.getsize(p)))
    lines.append("")
    root_size = sum(os.path.getsize(os.path.join(r, f))
                    for r, _, fs in os.walk(ROOT_MIN) for f in fs)
    top_size = sum(os.path.getsize(os.path.join(r, f))
                   for r, _, fs in os.walk(TOP_MIN) for f in fs)
    lines.append("root bytes: %d" % root_size)
    lines.append("top bytes: %d" % top_size)
    lines.append("total bytes: %d" % (root_size + top_size))
    text = "\n".join(lines) + "\n"
    with open(os.path.join(CONT, "PROFILE.txt"), "w") as f:
        f.write(text)
    print(text)


def main():
    os.makedirs(CONT, exist_ok=True)
    if not os.path.exists(STUB_EXT):
        raise SystemExit("missing stub: " + STUB_EXT)
    extract_root()
    build_root()
    build_top()
    make_tars()
    profile()
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
