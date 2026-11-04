#!/usr/bin/env python3
"""Layered classification of the stock Android 4.3 runtime audit."""
import os
import re

HERE = os.path.dirname(os.path.abspath(__file__))
PRIV = os.path.normpath(os.path.join(
    HERE, "..", "..", "..", "notes", "private", "runtime-audit"))
INV = os.path.join(PRIV, "stock43_inventory.txt")
CLOS = os.path.join(PRIV, "stock43_roots_closure.txt")


def load_inventory():
    rows = {}
    for line in open(INV, encoding="utf-8"):
        if line.startswith("rel|"):
            continue
        p = line.rstrip("\n").split("|")
        if len(p) < 7:
            continue
        rel, size, kind, link, typ, soname, needed = p[:7]
        rows[rel] = {"rel": rel, "size": int(size or 0), "kind": kind,
                     "link": link, "type": typ, "soname": soname,
                     "needed": [x for x in needed.split(",") if x]}
    return rows


def load_closures():
    out = {}
    cur = None
    for line in open(CLOS, encoding="utf-8"):
        s = line.strip()
        if s.startswith("[") and "closure=" in s:
            cur = s[1:s.index("]")]
            out[cur] = []
        elif cur and s:
            out[cur].append(s)
    return out


def has(needed, *names):
    return any(n in needed for n in names)


QNX_HOST = {"libc.so.3", "libm.so.2", "libcpp-ne.so.4", "libslog2.so.1",
            "libsocket.so.3", "libpps.so.1", "libscreen.so.1",
            "libnbutil.so.1", "libchost_log.so", "libforensics.so.1",
            "libmmrndclient.so.1", "libaudio_manager.so.1"}
QNX_SEAM_NAMES = {"bin/android_resmgr", "bin/init", "bin/exe_shim",
                  "bin/linker_helper", "lib/libandroidloader.so",
                  "lib/libhwcwindow.so", "lib/libpowermanager.so"}
QNX_SERVICE_NAMES = {"bin/servicemanager", "bin/binder", "bin/installd",
                     "bin/keystore", "bin/logcat", "bin/logd",
                     "bin/drmserver", "bin/mediaserver", "bin/lowmemorykiller",
                     "bin/epolld", "bin/shrimp"}
RUNTIME_NAMES = {"bin/app_process", "bin/dalvikvm", "bin/dexopt",
                 "bin/bootanimation", "bin/abcc", "bin/dexopt",
                 "lib/libdvm.so", "lib/libandroid_runtime.so",
                 "lib/libandroidfw.so", "lib/libbinder.so", "lib/libutils.so",
                 "lib/libcutils.so", "lib/liblog.so", "lib/libui.so",
                 "lib/libgui.so", "lib/libskia.so", "lib/libEGL.so",
                 "lib/libGLESv1_CM.so", "lib/libGLESv2.so",
                 "lib/libGLES_trace.so", "lib/libETC1.so", "lib/libRS.so",
                 "lib/libRScpp.so", "lib/libLLVM.so", "lib/libmedia.so",
                 "lib/libstagefright.so", "lib/libstagefright_foundation.so",
                 "lib/libsqlite.so", "lib/libssl.so", "lib/libcrypto.so",
                 "lib/libicuuc_android.so", "lib/libicui18n_android.so",
                 "lib/libexpat.so.2", "lib/libz.so", "lib/libnativehelper.so",
                 "lib/libhardware.so", "lib/libkeystore_binder.so",
                 "lib/libcamera_client.so", "lib/libcamera_metadata.so",
                 "lib/libaudioutils.so", "lib/libaudioflinger.so",
                 "lib/libandroid.so", "lib/libjnigraphics.so",
                 "lib/libsqlite3.so", "lib/libdrmframework.so"}
BRIDGE_NAMES = {"lib/libbionic.so", "lib/libm_android.so"}


def main():
    rows = load_inventory()
    closures = load_closures()
    union = set()
    for root, libs in closures.items():
        union.update(libs)
    # Union entries are bare names (bin/... or lib...); map to inventory rel.
    union_rel = set()
    for name in union:
        if name in rows:
            union_rel.add(name)
        elif "/" not in name:
            rel = "lib/" + name
            if rel in rows:
                union_rel.add(rel)
    layers = {"qnx_player_seam": [], "qnx_service_android": [],
              "android43_runtime": [], "android43_bridge": [],
              "framework": [], "tools": [], "data": [],
              "qnx_host_external": sorted(QNX_HOST)}
    for rel, e in rows.items():
        if e["kind"] != "elf":
            if rel.startswith("framework/"):
                layers["framework"].append(rel)
            elif rel.startswith(("etc/", "usr/", "fonts/", "xbin/",
                                 "build.cfg")):
                layers["data"].append(rel)
            else:
                layers["tools"].append(rel)
            continue
        if rel in QNX_SEAM_NAMES:
            layers["qnx_player_seam"].append(rel)
        elif rel in QNX_SERVICE_NAMES:
            layers["qnx_service_android"].append(rel)
        elif rel in BRIDGE_NAMES:
            layers["android43_bridge"].append(rel)
        elif rel in RUNTIME_NAMES:
            layers["android43_runtime"].append(rel)
        elif rel.startswith("bin/") or rel.startswith("xbin/"):
            if has(e["needed"], "libdvm.so", "libandroid_runtime.so",
                   "libandroidfw.so", "libbinder.so"):
                layers["android43_runtime"].append(rel)
            else:
                layers["tools"].append(rel)
        elif rel.startswith("lib/"):
            if rel in union_rel:
                layers["android43_runtime"].append(rel)
            else:
                layers["android43_runtime"].append(rel)
        else:
            layers["data"].append(rel)
    # Correct the seam: init is QNX player init; add libpps/libscreen-needing
    # binaries that are not Android services.
    for rel, e in rows.items():
        if e["kind"] != "elf":
            continue
        if rel in layers["android43_runtime"] and has(
                e["needed"], "libpps.so.1", "libscreen.so.1"):
            if rel.startswith("lib/"):
                # A runtime lib that also talks PPS is QNX-integrated; keep
                # it in the runtime layer but flag it.
                pass
    # Core union = all root closure entries + framework jars + data.
    core = set(union_rel)
    for rel in layers["framework"]:
        if rel.endswith((".jar", ".odex", ".apk")):
            core.add(rel)
    # Write layers
    with open(os.path.join(PRIV, "stock43_layers.txt"), "w",
              encoding="utf-8") as f:
        for name in ("qnx_player_seam", "qnx_service_android",
                     "android43_runtime", "android43_bridge",
                     "qnx_host_external", "framework", "tools", "data"):
            f.write("[%s] count=%d\n" % (name, len(layers[name])))
            for rel in sorted(layers[name]):
                e = rows.get(rel)
                if e:
                    f.write("  %s size=%d needed=%s\n" % (
                        rel, e["size"], ",".join(e["needed"])))
                else:
                    f.write("  %s (external)\n" % rel)
            f.write("\n")
    with open(os.path.join(PRIV, "stock43_core_union.txt"), "w",
              encoding="utf-8") as f:
        f.write("core_union=%d\n" % len(core))
        for rel in sorted(core):
            e = rows[rel]
            f.write("%s|%d|%s\n" % (rel, e["size"], ",".join(e["needed"])))
    # Unused system/lib ELF (not in any root closure and not a host bridge)
    used = set(union_rel)
    unused = []
    for rel, e in rows.items():
        if rel.startswith("lib/") and e["kind"] == "elf" and rel not in used:
            unused.append((rel, e["size"], e["needed"]))
    with open(os.path.join(PRIV, "stock43_unused_libs.txt"), "w",
              encoding="utf-8") as f:
        f.write("system/lib ELF not in root closure: %d\n" % len(unused))
        for rel, size, needed in sorted(unused):
            f.write("%s|%d|%s\n" % (rel, size, ",".join(needed)))
    # Summary append
    with open(os.path.join(PRIV, "stock43_summary.txt"), "a",
              encoding="utf-8") as f:
        f.write("\n=== LAYERED CLASSIFICATION ===\n")
        for name in ("qnx_player_seam", "qnx_service_android",
                     "android43_runtime", "android43_bridge",
                     "framework", "tools", "data"):
            f.write("%s=%d\n" % (name, len(layers[name])))
        f.write("qnx_host_external=%d\n" % len(layers["qnx_host_external"]))
        f.write("root_closure_union=%d\n" % len(union_rel))
        f.write("core_union=%d\n" % len(core))
        f.write("system_lib_elf=%d unused_system_lib_elf=%d\n" % (
            sum(1 for e in rows.values()
                if e["kind"] == "elf" and e["rel"].startswith("lib/")),
            len(unused)))
    print("layers: seam=%d service=%d runtime=%d bridge=%d framework=%d "
          "tools=%d data=%d" % (
              len(layers["qnx_player_seam"]),
              len(layers["qnx_service_android"]),
              len(layers["android43_runtime"]),
              len(layers["android43_bridge"]),
              len(layers["framework"]), len(layers["tools"]),
              len(layers["data"])))
    print("union=%d unused_libs=%d" % (len(union_rel), len(unused)))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
