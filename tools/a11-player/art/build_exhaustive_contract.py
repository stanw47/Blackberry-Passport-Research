#!/usr/bin/env python3
"""Build the exhaustive 4.3 player -> A11 player contract inventory.

Reads the actual 4.3 tar dump, the A11 lean top/root trees, and the generated
recon/player-map dependency tables.  Writes machine-readable TSVs plus complete
Markdown appendices.  Every file/link in the 4.3 package and every A11 file is
classified; the main narrative document references these tables.
"""
import csv
import os
import tarfile
from collections import Counter, defaultdict

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", "..", ".."))
# __file__ = tools/a11-player/art/build_exhaustive_contract.py
REPO = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", "..", ".."))
TEMP = os.environ.get("TEMP", r"C:\Temp")
PLAYER_TAR = os.path.join(TEMP, "opencode", "bb", "player43_combined.tar")
APPDATA_TAR = os.path.join(REPO, "recon", "passport-runtime-4.3",
                           "passport_appdata_android.tar")
VAR_TAR = os.path.join(REPO, "recon", "passport-runtime-4.3",
                       "passport_var_android.tar")
INV = os.path.join(REPO, "recon", "player-map", "inventory.tsv")
ELF_DEPS = os.path.join(REPO, "recon", "player-map", "elf-deps.tsv")
APK_PKGS = os.path.join(REPO, "recon", "player-map", "apk-packages.tsv")
A11_TOP = os.path.join(REPO, "tools", "a11-player", "art", "out",
                       "container", "top")
A11_ROOT = os.path.join(REPO, "tools", "a11-player", "art", "out",
                        "container", "root")
OUT = os.path.join(REPO, "notes", "inventory")
NS = "sys.android.gYABgKAOw1czN6neiAT72SGO.ns"
A11_INTEG_DIRS = [
    ("player_apps", os.path.join(REPO, "tools", "a11-player", "art", "out",
                                 "container", "player_apps")),
    ("inplace", os.path.join(REPO, "tools", "a11-player", "art", "out",
                             "container", "inplace")),
    ("player_legacy", os.path.join(REPO, "tools", "a11-player", "art", "out",
                                   "container", "player")),
]
ART_SCRIPTS = [
    "control_relay.sh", "a11_on_demand.sh", "a11_boot.sh", "a11_incoming.sh",
    "a11_restore_43.sh", "a11boot_start.sh", "a11_boot_hook_install.sh",
    "a11_boot_hook_uninstall.sh", "install_navigatorshell_shim.sh",
    "restore_navigatorshell.sh",
]

# --------------------------------------------------------------------------
# helpers


def norm_rel(name):
    if name.startswith(NS + "/"):
        return name[len(NS) + 1:]
    return name


def load_inventory():
    inv = {}
    with open(INV, encoding="utf-8") as f:
        for row in csv.DictReader(f, delimiter="\t"):
            p = row["path"]
            if p.startswith("_player/"):
                p = p[len("_player/"):]
            inv[p] = row
    return inv


def load_elf_deps():
    deps = {}
    with open(ELF_DEPS, encoding="utf-8") as f:
        for row in csv.DictReader(f, delimiter="\t"):
            deps[row["file"]] = row.get("needed", "")
    return deps


def load_apk_pkgs():
    pkgs = {}
    with open(APK_PKGS, encoding="utf-8") as f:
        for row in csv.DictReader(f, delimiter="\t"):
            p = row["file"]
            if p.startswith("_player/"):
                p = p[len("_player/"):]
            pkgs[norm_rel(p)] = (row.get("package", ""), row.get("version", ""))
    return pkgs


def md_escape(s):
    return (s or "").replace("|", "\\|").replace("\n", " ")


def write_tsv(path, header, rows):
    with open(path, "w", encoding="utf-8", newline="") as f:
        w = csv.writer(f, delimiter="\t")
        w.writerow(header)
        for r in rows:
            w.writerow(r)


def write_md_table(path, title, header, rows):
    with open(path, "w", encoding="utf-8") as f:
        f.write("# " + title + "\n\n")
        f.write("| " + " | ".join(header) + " |\n")
        f.write("|" + "|".join(["---"] * len(header)) + "|\n")
        for r in rows:
            f.write("| " + " | ".join(md_escape(str(x)) for x in r) + " |\n")


# --------------------------------------------------------------------------
# 4.3 classification

QNX_BOOT = {"lowmemorykiller", "android_resmgr", "epolld", "logd", "binder",
            "shrimp"}
ANDROID_CORE = {"init", "servicemanager", "app_process", "system_server",
                "installd", "keystore", "mediaserver", "drmserver",
                "surfaceflinger", "bootanimation", "adbd", "dumpstate"}
DALVIK = {"dalvikvm", "dexopt", "abcc", "dexdump"}
TELEPHONY = {"r", "rild"}
SHELLISH = {"cat", "chmod", "chown", "cmp", "gzip", "ln", "ls", "mkdir",
            "mv", "printenv", "ps", "rm", "rmdir", "sleep", "toolbox",
            "exe_shim", "linker", "linker_helper", "mksh", "sh", "getprop",
            "setprop", "start", "stop", "log", "logcat", "bugreport",
            "dumpsys", "screencap", "uiautomator", "input", "ime", "wm",
            "settings", "svc", "am", "pm", "bmgr", "bu", "content", "monkey",
            "requestsync"}
BIN_ROLES = {
    # QNX bootstrap
    "lowmemorykiller": ("QNX Android bootstrap daemon",
                        "/dev/android/lowmemorykiller; fork/kill policy",
                        "no A11 file; stock QNX daemon is required",
                        "KEEP-DONOT"),
    "android_resmgr": ("QNX Android resource manager",
                       "/dev/android/{data,system,eventfd,sd,extsd}, /pps; "
                       "CPU/mem/net",
                       "no A11 file; stock QNX resmgr required",
                       "KEEP-DONOT"),
    "epolld": ("QNX epoll bridge", "/dev/android/epoll",
               "no A11 file; stock QNX daemon", "KEEP-DONOT"),
    "logd": ("QNX Android logger", "/dev/log/{main,system,events,radio}",
             "A11 libs/android logs use QNX logd; no A11 binary",
             "KEEP-DONOT"),
    "binder": ("QNX binder resource manager (protocol 7)", "/dev/binder",
               "A11 libbinder in syslib/servlibs uses stock /dev/binder; "
               "no A11 resmgr", "KEEP-DONOT"),
    "shrimp": ("QNX player debug/companion service",
               "/pps/services/android, /pps/system/navigator/control",
               "optional stock; no A11 equivalent", "KEEP-FALLBACK"),
    # Android core
    "init": ("4.3 Android init (service graph from init.cfg)",
             "reads native/init.cfg; starts servicemanager/zygote/media/..."
             " and sets properties",
             "NO A11 equivalent. Correct design keeps stock init; do not "
             "replace it with a shell script", "KEEP-CONTRACT"),
    "servicemanager": ("4.3 binder service manager",
                       "/dev/binder service registry",
                       "A11 FakeServiceManager/a11artprobe; no standalone "
                       "servicemanager", "KEEP-FALLBACK"),
    "app_process": ("4.3 zygote/app_process",
                    "binder, zygote socket, system_server launch",
                    "A11 a11artprobe (custom QNX-hosted ART); not a drop-in "
                    "for stock init", "REPLACE-A11"),
    "system_server": ("4.3 system_server",
                      "framework services, SurfaceFlinger, apps",
                      "A11 framework/system_server hosted by a11artprobe; "
                      "no A11 binary", "REPLACE-A11"),
    "installd": ("4.3 installd", "installd socket; APK/data install",
                 "A11Bridge/PM install path; no A11 installd binary; gap",
                 "KEEP-GAP"),
    "keystore": ("4.3 keystore", "/data/misc/keystore; keystore binder",
                 "A11 no keystore service; QNX/keystore gap", "KEEP-GAP"),
    "mediaserver": ("4.3 media server", "audio/camera/media HALs",
                    "A11 media/audio/camera path not shipped; QNX HAL gap",
                    "KEEP-GAP"),
    "drmserver": ("4.3 DRM server", "DRM HAL/binder",
                  "A11 no DRM equivalent; gap", "KEEP-GAP"),
    "surfaceflinger": ("4.3 SurfaceFlinger (started by system_server)",
                       "QNX Screen via libframebuffer_screen/libhwcwindow",
                       "A11 a11dispd software renderer; no HWC/gralloc; gap",
                       "KEEP-GAP"),
    "bootanimation": ("4.3 boot animation", "QNX Screen/EGL card",
                      "A11 a11dispd player/display daemon; different contract",
                      "REPLACE-A11"),
    "adbd": ("4.3 adb daemon", "adbd socket; debug",
             "not needed by A11; QNX sshd/adbd", "KEEP-FALLBACK"),
    "dumpstate": ("4.3 dumpstate", "debug/bugreport",
                  "not needed by A11", "KEEP-FALLBACK"),
}
LIB_GROUPS = {
    # QNX OS / RIM bridge — must not overwrite; stock daemons use them.
    "qnx": {
        "libbionic.so", "libbinder.so", "libutils.so", "libcutils.so",
        "liblog.so", "libsysutils.so", "libnetutils.so", "libhardware.so",
        "libhardware_legacy.so", "libui.so", "libgui.so", "libsync.so",
        "libsuspend.so", "libpowermanager.so", "libpower.so",
        "libnativehelper.so", "libjavacore.so", "libandroid_runtime.so",
        "libandroid_servers.so", "libandroidfw.so", "libinput.so",
        "libsensorservice.so", "libcameraservice.so", "libkeystore_binder.so",
        "libqnxlocationservice.so", "libhwplatform.so", "libhwcwindow.so",
        "libframebuffer_screen.so", "libgralloc_screen.so",
        "libsurfaceflinger.so", "libsurfaceflinger_ddmconnection.so",
        "libchost.so", "libchost_log.so", "libinput_client.so.1",
        "libinput_utilities.so.1", "libclipboard.so.1",
        "libtrackpad_converter.so.1", "libscreen.so.1", "libimg.so.1",
        "libnbutil.so.1", "libpps.so.1", "libslog2.so.1", "libc.so.3",
        "libm.so.2", "libcpp-ne.so.4", "libsocket.so.3",
    },
    "graphics": {
        "libEGL.so", "libGLESv1_CM.so", "libGLESv2.so", "libGLESv3.so",
        "libGLES_trace.so", "libskia.so", "libhwui.so", "libRS.so",
        "libRSCpuRef.so", "libRSDriver.so", "libRScpp.so",
        "libETC1.so", "libOpenMAXAL.so", "libOpenSLES.so",
    },
    "dalvik": {
        "libdvm.so", "libbcc.so", "libbcc.sha1.so", "libbcinfo.so",
        "libLLVM.so", "libclcore.bc", "libclcore_debug.bc",
        "libclcore_neon.bc", "libcompiler_rt.so", "libcorkscrew.so",
        "libstdc++_android.so", "libm_android.so", "libselinux.so",
    },
    "media": {
        "libmedia.so", "libmedia_jni.so", "libmediaplayerservice.so",
        "libmediaplayerservice.so", "libstagefright.so",
        "libstagefright_foundation.so", "libstagefright_omx.so",
        "libstagefright_soft_aacdec.so", "libstagefright_soft_aacenc.so",
        "libstagefright_soft_amrdec.so", "libstagefright_soft_amrnbenc.so",
        "libstagefright_soft_amrwbenc.so", "libstagefright_soft_flacenc.so",
        "libstagefright_soft_g711dec.so", "libstagefright_soft_gsmdec.so",
        "libstagefright_soft_h264dec.so", "libstagefright_soft_h264enc.so",
        "libstagefright_soft_mp3dec.so", "libstagefright_soft_mpeg4dec.so",
        "libstagefright_soft_mpeg4enc.so", "libstagefright_soft_rawdec.so",
        "libstagefright_soft_vorbisdec.so", "libstagefright_soft_vpxdec.so",
        "libstagefright_soft_vpxenc.so", "libstagefright_wfd.so",
        "libstagefright_yuv.so", "libstagefrighthw.so",
        "libaudioflinger.so", "libaudioeffect_jni.so", "libaudioutils.so",
        "libsoundpool.so", "libsonivox.so", "libspeexresampler.so",
        "libspeexresampler.so", "libwilhelm.so", "libeffects.so",
        "libvariablespeed.so", "libnbaio.so", "libmedia_jni.so",
        "libdrm1.so", "libdrm1_jni.so", "libdrmframework.so",
        "libdrmframework_jni.so", "libfwdlockengine.so",
        "libjpeg_android.so", "libexif_android.so", "libexif_jni.so",
        "libharfbuzz.so", "libharfbuzz_ng.so",
    },
    "crypto_data": {
        "libcrypto.so", "libssl.so", "libz.so", "libsqlite.so",
        "libsqlite_jni.so", "libicui18n_android.so", "libicuuc_android.so",
        "libexpat.so", "libmksh.so", "libpng.so",
    },
    "runtime": {
        "libandroid_runtime.so", "libandroid_servers.so", "libandroidfw.so",
        "libjavacore.so", "libnativehelper.so", "libbinder.so",
        "libutils.so", "libcutils.so", "liblog.so", "libsysutils.so",
        "libnetutils.so", "libinput.so", "libsensorservice.so",
        "libcameraservice.so", "libkeystore_binder.so",
    },
}
HAL_MAP = {
    "audio.primary.default.so": "libasound.so.2, libaudio_manager.so.1",
    "audio_policy.default.so": "libaudio_manager.so.1",
    "bluetooth.default.so": "libbtapi.so.1, libforensics.so.1, libpps.so.1",
    "camera.default.so": "libcamapi.so.1, libcsm.so.1, libpps.so.1, "
                         "libhwplatform.so",
    "gps.default.so": "liblocation_manager.so.1, libpps.so.1",
    "gralloc.Adreno.so": "libscreen.so.1, libgralloc_screen.so, "
                         "libframebuffer_screen.so, libhwplatform.so, "
                         "libimg.so.1",
    "gralloc.SGX.so": "libscreen.so.1, libgralloc_screen.so, "
                      "libframebuffer_screen.so, libhwplatform.so, "
                      "libimg.so.1",
    "gralloc.default.so": "libscreen.so.1, libgralloc_screen.so, "
                          "libframebuffer_screen.so, libhwplatform.so, "
                          "libimg.so.1",
    "hwcomposer.default.so": "libhwcwindow.so, libframebuffer_screen.so, "
                             "libEGL.so",
    "keystore.default.so": "libkeystore_binder.so, libcrypto.so",
    "local_time.default.so": "none (pure)",
    "power.default.so": "none (pure)",
    "sensors.default.so": "libpps.so.1",
}
A11_APP_MAP = {
    "com.android.providers.settings": "A11 SettingsProvider (priv-app, required)",
    "com.android.settings": "A11 lean set has no Settings app; A11Home/"
                            "SettingsProvider only (gap/optional)",
    "com.android.packageinstaller": "A11 PackageInstaller (priv-app, required)",
    "com.android.shell": "A11 Shell (priv-app, required)",
    "com.android.providers.media": "A11 MediaProviderLegacy (priv-app, partial)",
    "com.android.externalstorage": "A11 ExternalStorageProvider (priv-app)",
    "com.android.certinstaller": "A11 CertInstaller (app)",
    "com.android.keychain": "A11 KeyChain (app)",
    "android.ext.shared": "A11 ExtShared (app)",
    "com.android.permissioncontroller": "A11 PermissionController (priv-app, "
                                        "required)",
    "com.android.systemui": "A11 lean set has no SystemUI; stock shell/card is "
                            "the UI; A11Home/Shell only",
    "com.android.providers.contacts": "not needed by A11; stock fallback",
    "com.android.providers.calendar": "not needed by A11; stock fallback",
    "com.android.providers.telephony": "not needed by A11; QNX telephony",
    "com.android.providers.downloads": "not needed by A11; stock fallback",
    "com.android.browser": "not needed by A11; stock fallback",
    "com.android.bluetooth": "not needed by A11; QNX Bluetooth",
    "com.android.nfc": "not needed by A11; QNX NFC",
    "com.android.phone": "not needed by A11; QNX telephony",
    "com.android.camera2": "not needed by A11; QNX camera gap",
    "com.android.gallery3d": "not needed by A11; stock fallback",
    "com.android.email": "not needed by A11; stock fallback",
    "com.google.android.gsf": "not needed by A11; stock fallback",
    "com.android.vending": "not needed by A11; stock fallback",
}
FRAMEWORK_MAP = {
    "framework.jar": ("A11 top/framework.jar", "REPLACE-A11"),
    "services.jar": ("A11 top/services.jar", "REPLACE-A11"),
    "ext.jar": ("A11 top/ext.jar", "REPLACE-A11"),
    "telephony-common.jar": ("A11 top/telephony-common.jar", "REPLACE-A11"),
    "voip-common.jar": ("A11 top/voip-common.jar", "REPLACE-A11"),
    "mms-common.jar": ("A11 top/ims-common.jar (different package)", "REPLACE-A11"),
    "android.policy.jar": ("A11 framework.jar (merged)", "REPLACE-A11"),
    "apache-xml.jar": ("A11 apexroot apache-xml.jar", "REPLACE-A11"),
    "bouncycastle.jar": ("A11 apexroot bouncycastle.jar", "REPLACE-A11"),
    "core.jar": ("A11 apexroot core-oj/core-libart", "REPLACE-A11"),
    "core-junit.jar": ("A11 android.test.*/apex core-junit", "REPLACE-A11"),
    "framework-res.apk": ("A11 root/framework/framework-res.apk", "REPLACE-A11"),
    "OSMgmaps.jar": ("not needed by A11; Amazon maps stock", "KEEP-FALLBACK"),
}
OER = "4.3 Dalvik odex; not needed by A11/ART; keep stock fallback; drop at Gate 5"

LEGACY_NDK = {
    "libandroid.so", "libandroidloader.so", "libandroid_ndk.so",
    "libsystem_server.so", "libdl.so", "libpthread.so", "liblogwrap.so",
    "libsocket_android.so", "libctest.so", "libcommon_time_client.so",
}
LEGACY_JNI = {
    "libbluetooth_jni.so", "libnfc_ndef.so", "libril.so", "librs_jni.so",
    "librtp_jni.so", "libsmartdl.so", "libSR_AudioIn.so",
    "libspeech_jni.so", "libttscompat.so", "libttspico.so", "libemoji.so",
    "libwebrtc_audio_preprocessing.so", "libvorbisidec.so",
}
LEGACY_BROWSER = {"libchromium_net.so", "libwebcore.so"}
LEGACY_GRAPHICS_JNI = {
    "libfilterfw.so", "libfilterpack_imageproc.so",
    "libjni_filtershow_filters.so", "libjni_mosaic.so",
    "libjni_eglfence.so", "libjni_BlackBerryIME.so", "libjnigraphics.so",
    "libFFTEm.so", "libpixelflinger.so",
}
LEGACY_VIDEO = {
    "libvideoeditorplayer.so", "libvideoeditor_core.so",
    "libvideoeditor_jni.so", "libvideoeditor_osal.so",
    "libvideoeditor_videofilters.so",
}


def class43_bin(name):
    if name in BIN_ROLES:
        return BIN_ROLES[name]
    if name in DALVIK:
        return ("4.3 Dalvik/compiler tool",
                "Dalvik/BCC; no A11 ART role",
                "not needed by A11 (ART); stock fallback", "KEEP-FALLBACK")
    if name in TELEPHONY:
        return ("4.3 telephony/RIL", "QNX radio/PPS",
                "not needed by A11; QNX telephony", "KEEP-FALLBACK")
    if name in SHELLISH:
        return ("4.3 shell/toolbox utility", "QNX shell/syscall",
                "not needed by A11; QNX shell", "KEEP-FALLBACK")
    return ("4.3 Android shell/tool", "Android/QNX",
            "not needed by A11; stock fallback", "KEEP-FALLBACK")


def class43_lib(name, sub, needed):
    base = os.path.basename(name)
    if sub == "hw":
        qnx = HAL_MAP.get(base, "unknown QNX/HAL service")
        return ("4.3 HAL module", qnx,
                "A11 has no equivalent HAL for this device path; stubs only/"
                "gap", "KEEP-GAP")
    if sub in ("drm", "soundfx"):
        return ("4.3 %s effect/DRM library" % sub,
                "QNX/Android binder/media", "A11 not shipped; gap/optional",
                "KEEP-GAP")
    if sub == "ssl/engines":
        return ("4.3 OpenSSL engine", "libcrypto/libssl",
                "A11 uses Conscrypt/BoringSSL; not needed", "KEEP-FALLBACK")
    if sub == "egl":
        return ("4.3 EGL config/library", "QNX Screen/EGL",
                "A11 a11dispd/EGL/GLES path; partial", "KEEP-GAP")
    if base in LIB_GROUPS["qnx"]:
        role = "QNX/RIM Android bridge library"
        qnx = "QNX libc/libbinder/libscreen/PPS; daemons depend on this ABI"
        if base in ("libbionic.so", "libbinder.so", "libutils.so",
                    "libcutils.so", "liblog.so", "libandroid_runtime.so",
                    "libandroid_servers.so", "libandroidfw.so",
                    "libjavacore.so", "libnativehelper.so"):
            cp = "A11 shim/syslib/androidlibs counterpart; keep 4.3 copy for " \
                 "stock daemons"
            disp = "KEEP-DONOT"
        elif base in ("libhwcwindow.so", "libframebuffer_screen.so",
                      "libgralloc_screen.so", "libsurfaceflinger.so",
                      "libsurfaceflinger_ddmconnection.so", "libhwplatform.so",
                      "libinput.so", "libsensorservice.so",
                      "libcameraservice.so"):
            cp = "A11 a11dispd/software render/input or missing HAL; gap"
            disp = "KEEP-GAP"
        else:
            cp = "A11 QNX OS dependency; not shipped by A11"
            disp = "KEEP-DONOT"
        return (role, qnx, cp, disp)
    if base in LIB_GROUPS["graphics"]:
        return ("4.3 graphics/UI library", "QNX Screen/EGL/GLES, libhwcwindow",
                "A11 androidlibs/stubs + a11dispd software; HWC/gralloc gap",
                "KEEP-GAP")
    if base in LIB_GROUPS["dalvik"]:
        return ("4.3 Dalvik/BCC/LLVM library", "Dalvik interpreter/JIT",
                "not needed by A11 ART; stock fallback", "KEEP-FALLBACK")
    if base in LIB_GROUPS["media"] or base.startswith("libstagefright") or \
            base.startswith("libaudio") or base.startswith("libmedia") or \
            base.startswith("libdrm") or base.startswith("libcamera"):
        return ("4.3 media/audio/camera library", "QNX audio/camera/PPS HALs",
                "A11 media/audio/camera not shipped/partial; gap",
                "KEEP-GAP")
    if base in LIB_GROUPS["crypto_data"]:
        return ("4.3 crypto/data library", "BoringSSL/SQLite/ICU",
                "A11 libs/Conscrypt/sqlite/androidlibs; replace for A11",
                "REPLACE-A11")
    if base in LIB_GROUPS["runtime"]:
        return ("4.3 Android runtime/JNI library", "binder/QNX bridge",
                "A11 androidlibs/libs; replace for A11; keep stock copy",
                "REPLACE-A11")
    if base in LEGACY_NDK:
        return ("4.3 Android NDK/runtime/support library",
                "QNX bionic/ldqnx; pthread/socket",
                "A11 androidlibs/libs/shim counterparts (modern ABI); not 1:1",
                "REPLACE-A11")
    if base in LEGACY_JNI:
        return ("4.3 JNI/media/telephony/BT/NFC/TTS library",
                "QNX audio/BT/NFC/telephony/PPS; 4.3 JNI ABI",
                "A11 not shipped; QNX HAL/app path gap", "KEEP-GAP")
    if base in LEGACY_BROWSER:
        return ("4.3 browser engine library", "Android WebKit/Chromium",
                "not needed by A11; stock fallback", "KEEP-FALLBACK")
    if base in LEGACY_GRAPHICS_JNI:
        return ("4.3 graphics/IME JNI library", "QNX Screen/EGL/IME",
                "A11 androidlibs/stubs; no 4.3 JNI; gap/fallback", "KEEP-GAP")
    if base in LEGACY_VIDEO:
        return ("4.3 video editor library", "Android media",
                "not needed by A11; stock fallback", "KEEP-FALLBACK")
    if base == "libdefcontainer_jni.so":
        return ("4.3 default-container/package-installer JNI",
                "Android PM/installd",
                "A11 PackageInstaller/PM path; no 4.3 JNI; gap",
                "KEEP-GAP")
    if base == "libkeystore.so":
        return ("4.3 OpenSSL keystore engine", "keystore binder/crypto",
                "A11 Conscrypt/keystore path; not needed as 4.3 engine",
                "KEEP-FALLBACK")
    return ("4.3 shared library", "QNX/Android (see needed libs)",
            "A11 counterpart not shipped; audit gap", "KEEP-GAP")


def class43_framework(name, base):
    if base.endswith(".odex"):
        return ("4.3 Dalvik odex", "Dalvik/ART cache", OER,
                "KEEP-FALLBACK")
    if base in FRAMEWORK_MAP:
        cp, disp = FRAMEWORK_MAP[base]
        return ("4.3 framework jar/resource", "QNX/Android framework",
                cp, disp)
    if base.endswith(".jar"):
        return ("4.3 framework/app command jar", "Android framework",
                "not needed by A11; A11 uses its own jars/Bridge",
                "KEEP-FALLBACK")
    return ("4.3 framework resource", "Android resources",
            "A11 root/framework resources; replace/partial", "REPLACE-A11")


def class43_app(rel, base, pkg):
    if base.endswith(".odex"):
        return ("4.3 app odex", "Dalvik", OER, "KEEP-FALLBACK")
    if pkg:
        cp = A11_APP_MAP.get(pkg)
        if cp:
            disp = "REPLACE-A11" if "required" in cp or "A11 " in cp else \
                   "KEEP-FALLBACK"
            return ("4.3 system app (" + pkg + ")", "Android/QNX player",
                    cp, disp)
        return ("4.3 system app (" + pkg + ")", "Android/QNX player",
                "A11 lean set does not include this app; stock fallback; "
                "drop at Gate 5", "KEEP-FALLBACK")
    return ("4.3 app data/file", "Android/QNX", "not needed by A11",
            "KEEP-FALLBACK")


def class43_etc(rel, base):
    if "/security/cacerts/" in "/" + rel:
        return ("4.3 system CA certificate", "TLS/OTA trust",
                "A11 root lacks etc/security/cacerts in the lean tree; "
                "TLS trust gap; copy CA store or use Conscrypt roots",
                "KEEP-GAP")
    if rel.endswith("security/mac_permissions.xml") or base == "otacerts.zip":
        return ("4.3 Android security policy/OTA cert", "SELinux/OTA",
                "A11 has no SELinux (QNX authman); not needed for app launch; "
                "OTA trust may need certs", "KEEP-FALLBACK")
    if rel.startswith("permissions/"):
        return ("4.3 hardware/permission XML", "Android permission database",
                "A11 root/etc/permissions has its own set; 4.3 XML not used",
                "KEEP-FALLBACK")
    if base in ("system_fonts.xml", "fallback_fonts.xml", "fonts.xml"):
        return ("4.3 font config", "Android font manager",
                "A11 root/etc/fonts.xml; replace/partial", "REPLACE-A11")
    if base in ("audio_effects.conf", "media_codecs.xml", "media_profiles.xml",
                "event-log-tags", "mkshrc", "hosts", "apns-conf.xml"):
        return ("4.3 system config", "Android media/network/telephony",
                "A11/QNX config differs; not needed or partial", "KEEP-FALLBACK")
    if rel.startswith("ppp/"):
        return ("4.3 PPP config", "Android VPN/network",
                "not needed by A11; QNX networking", "KEEP-FALLBACK")
    return ("4.3 system config", "Android/QNX", "not needed/partial by A11",
            "KEEP-FALLBACK")


def class43(rel, kind, size, needed, pkg):
    parts = rel.split("/")
    base = parts[-1]
    if rel.startswith("META-INF/"):
        return ("BB10 BAR manifest/signature (" + base + ")",
                "installer/Apk2Bar asset list + trust",
                "A11 needs its own BAR/META-INF if packaged as a new player; "
                "current parallel runtime is not a BAR", "KEEP-CONTRACT")
    if rel.startswith("public/") or rel in (
            "native/icon.png", "native/splash-landscape.png",
            "native/splash-portrait.png") or rel.startswith("native/images/"):
        return ("BB10 package/store asset (" + base + ")",
                "navigator/appassets/installer",
                "stock shell card uses stock icon/splash; A11 BAR would need "
                "its own; not runtime", "KEEP-FALLBACK")
    if rel in ("native/autolaunch.cfg", "native/default.cfg",
               "native/version.txt", "native/blackberry-tablet.xml"):
        return ("BB10 package descriptor/config (" + base + ")",
                "launcher/appassets; perimeter/autolaunch",
                "A11 BAR/namespace needs its own descriptor; stock player "
                "keeps this one", "KEEP-CONTRACT")
    if rel == "native/init.cfg":
        return ("4.3 init service graph (710 lines)",
                "init reads it; servicemanager/zygote/media/installd/keystore; "
                "SurfaceFlinger started by system_server",
                "NO A11 init.cfg. Correct design keeps stock init/4.3 core; "
                "A11 must not replace it", "KEEP-CONTRACT")
    if rel == "native/sbin/android_launcher":
        return ("QNX player namespace launcher",
                "uid/gid 800, /data,/system symlinks, env, forks wrapper, "
                "exec /system/bin/init",
                "NO A11 equivalent. Keep stock; A11 runs behind the shell "
                "card/on-demand; do not replace", "KEEP-DONOT")
    if rel == "native/sbin/adbd":
        return ("4.3 adbd", "adbd socket/debug",
                "not needed by A11; QNX sshd/adbd", "KEEP-FALLBACK")
    if rel.startswith("native/scripts/"):
        role = "Factory player lifecycle script (" + base + ")"
        if base in ("restart-android-core.sh", "start-android-core.sh",
                    "restart-android-core-wrapper.sh", "kill-android-core.sh",
                    "launch-android.sh", "launch-app.sh"):
            return (role, "PPS launcher/control; QNX daemons; root chain",
                    "A11 integration must use relay/on-demand and keep this "
                    "stock; do not replace the init chain", "KEEP-CONTRACT")
        return (role, "diagnostics/cleanup/ps",
                "not needed by A11; stock fallback", "KEEP-FALLBACK")
    if rel in ("native/system/build.cfg", "native/system/build.prop"):
        return ("4.3 build identity/properties", "API 18/BOOTCLASSPATH",
                "A11 uses A11Bridge/API 30 env; do not use 4.3 SDK 18 for A11",
                "KEEP-CONTRACT")
    if len(parts) >= 4 and parts[:3] == ["native", "system", "bin"]:
        role, qnx, cp, disp = class43_bin(base)
        note = ("needed: " + needed) if needed else ""
        return (role, qnx, cp, disp) if not note else (role, qnx, cp, disp)
    if len(parts) >= 4 and parts[:3] == ["native", "system", "lib"]:
        sub = parts[3] if len(parts) > 4 else ""
        role, qnx, cp, disp = class43_lib(base, sub, needed)
        return (role, qnx, cp, disp)
    if len(parts) >= 4 and parts[:3] == ["native", "system", "app"]:
        role, qnx, cp, disp = class43_app(rel, base, pkg)
        return (role, qnx, cp, disp)
    if len(parts) >= 4 and parts[:3] == ["native", "system", "framework"]:
        return class43_framework(base, base)
    if len(parts) >= 4 and parts[:3] == ["native", "system", "etc"]:
        sub = "/".join(parts[3:])
        return class43_etc(sub, base)
    if len(parts) >= 4 and parts[:3] == ["native", "system", "fonts"]:
        return ("4.3 font", "Android font manager",
                "A11 root/fonts has its own 255 fonts; 4.3 font not needed by "
                "A11; stock fallback", "KEEP-FALLBACK")
    if len(parts) >= 4 and parts[:3] == ["native", "system", "media"]:
        return ("4.3 media/audio resource", "Android media audio",
                "A11 has no bootanimation/ringtones; not needed by A11",
                "KEEP-FALLBACK")
    if len(parts) >= 4 and parts[:3] == ["native", "system", "usr"]:
        sub = "/".join(parts[3:])
        if sub.startswith("icu/"):
            return ("4.3 ICU data", "ICU/i18n",
                    "A11 root/i18n/etc/icu; replace/partial", "REPLACE-A11")
        if sub.startswith("share/zoneinfo"):
            return ("4.3 timezone data", "tzdata",
                    "A11 root/tzdata; replace/partial", "REPLACE-A11")
        if sub.startswith(("keylayout/", "keychars/", "idc/")):
            return ("4.3 input keymap", "Android input/QNX Screen",
                    "A11 root has no usr/keylayout; a11dispd/QNX input handles "
                    "touch; keyboard/remote gap", "KEEP-GAP")
        return ("4.3 usr data", "Android/QNX", "not needed/partial by A11",
                "KEEP-FALLBACK")
    if rel == "native/system/xbin/btool":
        return ("AutoRoot v4 btool script", "pathtrust/__root/notify/addons",
                "KEEP STOCK; A11 must not replace; root chain", "ROOT-KEEP")
    if rel == "native/system/xbin/dexdump":
        return ("4.3 Dalvik dexdump", "Dalvik",
                "not needed by A11; A11 uses ART/Bridge", "KEEP-FALLBACK")
    if rel.startswith("native/system/native/lib/"):
        return ("QNX OS bridge library (" + base + ")",
                "QNX libc/libdl/libm/libstdc++/libstlport/libthread_db",
                "A11 must use the same OS libs; not shipped in A11", "KEEP-DONOT")
    if rel.startswith("native/system/tts/"):
        return ("4.3 TTS data", "Android TTS",
                "not needed by A11; stock fallback", "KEEP-FALLBACK")
    if rel.startswith("native/system/"):
        return ("4.3 system file", "Android/QNX",
                "not needed/partial by A11; stock fallback", "KEEP-FALLBACK")
    return ("4.3 player file", "Android/QNX",
            "not needed/partial by A11; stock fallback", "KEEP-FALLBACK")


# --------------------------------------------------------------------------
# A11 classification


def class_a11(rel, base, isdir=False):
    if isdir:
        return ("A11 directory", "QNX/Android", "layout", "A11-LAYOUT", "")
    if rel.startswith("a11artprobe"):
        return ("A11 runtime host (ART zygote/system_server)",
                "QNX ldqnx/libc, liba11compat, /dev/binder",
                "4.3 app_process/zygote/system_server; not a stock-init "
                "drop-in", "A11-CORE", "")
    if rel.startswith("a11dispd"):
        return ("A11 display/input/player daemon",
                "QNX Screen/input; shell card group; PPS control",
                "4.3 bootanimation/SurfaceFlinger/HWC/input; must join the "
                "shell group", "A11-CORE", "display/input gap")
    if rel.startswith("a11shell"):
        return ("A11 alternative shell/navigator shim",
                "QNX Screen/input; navigatorshell replacement",
                "4.3 navigatorshell; not used with stock shell; child overlay "
                "failed", "A11-LEGACY", "do not use for stock-shell path")
    if rel in ("run_zygote.sh", "a11_boot.sh", "a11_incoming.sh",
               "a11_restore_43.sh", "a11boot_start.sh"):
        return ("A11 integration script (" + base + ")",
                "A11 env/zygote/relay/staging",
                "4.3 restart/start/launch scripts; A11 parallel/on-demand",
                "A11-INTEG", "")
    if base.endswith(".jar") or rel == "libart.so":
        return ("A11 runtime jar/library (" + base + ")",
                "ART/framework; binder/QNX for libart",
                "4.3 framework.jar/services.jar/ext/etc; libdvm/ART",
                "A11-CORE", "")
    if rel.startswith("shim/"):
        return ("A11 QNX/bionic compat shim (" + base + ")",
                "QNX libc/libbinder/libscreen; mmap/exec boundary",
                "4.3 libbionic.so + QNX native libs; A11-specific",
                "A11-CORE", "pathtrust/mmap boundary")
    if rel.startswith("libs/"):
        return ("A11 ART/runtime library (" + base + ")",
                "QNX loader/libc; ART",
                "4.3 libdvm/libbcc/ART; A11-specific", "A11-CORE", "")
    if rel.startswith("androidlibs/"):
        return ("A11 Android framework/system library (" + base + ")",
                "Android/QNX binder/HALs",
                "4.3 system/lib counterpart; A11-specific", "A11-CORE", "")
    if rel.startswith("syslib/"):
        return ("A11 system bridge library (" + base + ")",
                "QNX binder/utils/cutils/log",
                "4.3 libbinder/libutils/libcutils/liblog; do not overwrite "
                "stock 4.3 daemon libs", "A11-CORE", "QNX daemon ABI conflict")
    if rel.startswith("servlibs/"):
        return ("A11 system_server/service library (" + base + ")",
                "Android/QNX HAL/binder",
                "4.3 system/lib services; A11-specific", "A11-CORE", "")
    if rel.startswith("stubs/"):
        return ("A11 HAL/EGL/GLES/media stub (" + base + ")",
                "QNX HAL/screen/audio/camera",
                "4.3 HAL modules; stubs only, not device implementations",
                "A11-GAP", "hardware behavior gap")
    if rel.startswith("apexroot/"):
        return ("A11 APEX core/ART payload (" + base + ")",
                "ART/core jars/oat/vdex",
                "4.3 core.jar/framework/ART; A11-specific", "A11-CORE", "")
    if rel.startswith("perm/"):
        return ("A11 permission jar (" + base + ")",
                "framework permissions",
                "4.3 etc/permissions + framework permission DB; A11-specific",
                "A11-CORE", "")
    if rel.startswith("proc_self_task"):
        return ("A11 proc/self task helper", "proc filesystem",
                "A11-specific; optional", "A11-OPT", "")
    if rel.startswith("root/app/A11Home/A11Home.apk.old"):
        return ("A11 Home APK backup (.old)", "Android app/PM",
                "legacy copy; not needed", "A11-LEGACY", "delete/ignore")
    if rel.startswith("root/app/MapProbe/"):
        return ("A11 MapProbe test app", "Android app/PM",
                "4.3/test app; A11 dev harness only", "A11-OPT",
                "test asset, not user app")
    if rel.startswith("root/app/"):
        return ("A11 system app (" + base + ")",
                "Android app/PM; QNX player data",
                "4.3 system app; A11 lean app set", "A11-CORE", "")
    if rel.startswith("root/priv-app/"):
        return ("A11 privileged app (" + base + ")",
                "Android PM/permissions; QNX player data",
                "4.3 priv-app/system app; A11 required", "A11-CORE", "")
    if rel.startswith("root/framework/"):
        return ("A11 framework/resource (" + base + ")",
                "Android resources/framework",
                "4.3 framework-res.apk/org.lineageos; replace", "A11-CORE", "")
    if rel.startswith("root/etc/"):
        return ("A11 system config (" + base + ")",
                "Android permissions/sysconfig; QNX",
                "4.3 etc; A11-specific; CA store absent", "A11-CORE", "")
    if rel.startswith("root/fonts/"):
        return ("A11 font (" + base + ")",
                "Android font manager",
                "4.3 fonts; A11-specific", "A11-CORE", "")
    if rel.startswith("root/i18n/"):
        return ("A11 ICU/i18n data (" + base + ")",
                "Android ICU", "4.3 usr/icu; A11-specific", "A11-CORE", "")
    if rel.startswith("root/tzdata/"):
        return ("A11 timezone data (" + base + ")",
                "Android tzdata", "4.3 usr/share/zoneinfo; A11-specific",
                "A11-CORE", "")
    if rel.startswith("root/system_ext/"):
        return ("A11 system_ext (" + base + ")",
                "Android system extension", "4.3 system_ext absent; A11-specific",
                "A11-CORE", "")
    if rel.startswith("root/data/"):
        if any(x in base for x in (".a11bak", ".bak", ".bak2", ".old",
                                   ".new")):
            return ("A11 data backup (" + base + ")", "Android data/PM",
                    "stale backup; not needed", "A11-LEGACY",
                    "delete/ignore")
        return ("A11 data seed (" + base + ")",
                "Android data/PM", "4.3 appdata; A11 /data seed",
                "A11-OPT", "seed only; PM writes /data/a11")
    if rel.startswith("root/app/A11Home"):
        return ("A11 Home/harness app", "Android AMS/Home; QNX player",
                "4.3 Home/Launcher; A11-specific", "A11-CORE", "")
    return ("A11 file", "Android/QNX", "4.3 counterpart/config unknown",
            "A11-OPT", "")


# --------------------------------------------------------------------------
# build rows


def build():
    os.makedirs(OUT, exist_ok=True)
    inv = load_inventory()
    deps = load_elf_deps()
    pkgs = load_apk_pkgs()

    rows43 = []
    dirs43 = []
    with tarfile.open(PLAYER_TAR, "r:") as t:
        for m in t.getmembers():
            rel = norm_rel(m.name)
            if m.isdir():
                dirs43.append((rel, "dir", "", m.mode, "", "directory",
                               "layout", "4.3 container layout", "A11 layout",
                               "KEEP-CONTRACT", ""))
                continue
            kind = "symlink" if m.issym() else ("hardlink" if m.islnk() else "file")
            invrow = inv.get(NS + "/" + rel, {})
            ikind = invrow.get("kind", "other")
            sha = invrow.get("sha256", "")
            needed = deps.get(rel, "")
            pkg = pkgs.get(rel, ("", ""))[0]
            role, qnx, cp, disp = class43(rel, kind, m.size, needed, pkg)
            note = ""
            if needed:
                note += "needed: " + needed
            if pkg:
                note += ("; package=" + pkg)
            if m.issym():
                note += "; symlink->" + m.linkname
            if m.islnk():
                note += "; hardlink->" + m.linkname
            rows43.append((rel, kind, m.size, oct(m.mode), ikind, sha,
                           role, qnx, cp, disp, note))
    # appdata
    rowsApp = []
    with tarfile.open(APPDATA_TAR, "r:") as t:
        for m in t.getmembers():
            if m.isdir():
                continue
            kind = "symlink" if m.issym() else "file"
            rel = m.name
            if kind == "symlink":
                role = "4.3 player appdata symlink"
                qnx = "shared/appdata layout"
                cp = "A11 /data/a11 seed; not a runtime asset"
                disp = "DATA"
                note = "-> " + m.linkname
            else:
                role = "4.3 player appdata data file"
                qnx = "Android data/PM/keystore/browser/media"
                cp = "A11 /data/a11 seed; PM writes its own data"
                disp = "DATA"
                note = ""
            rowsApp.append((rel, kind, m.size, oct(m.mode), role, qnx, cp,
                            disp, note))
    # var/root
    rowsVar = []
    with tarfile.open(VAR_TAR, "r:") as t:
        for m in t.getmembers():
            if m.isdir():
                continue
            rowsVar.append((m.name,
                            "symlink" if m.issym() else "file",
                            m.size, oct(m.mode),
                            "AutoRoot v4 getroot rcfs payload",
                            "btool/pathtrust/root; QNX image mount",
                            "KEEP STOCK; root chain; do not replace",
                            "ROOT-KEEP",
                            ("-> " + m.linkname) if m.issym() else ""))
    # A11
    rowsA11 = []
    for base, label in ((A11_TOP, "top"), (A11_ROOT, "root")):
        for b, ds, fs in os.walk(base):
            for f in sorted(fs):
                p = os.path.join(b, f)
                rel = os.path.relpath(p, base).replace("\\", "/")
                sz = os.path.getsize(p)
                ext = os.path.splitext(f)[1].lower()
                if ext == ".apk":
                    kind = "apk"
                elif ext == ".jar":
                    kind = "jar"
                elif ext == ".so" or ext == ".orig":
                    kind = "so"
                elif ext in (".art", ".oat", ".vdex"):
                    kind = ext[1:]
                elif ext == ".sh":
                    kind = "script"
                else:
                    kind = "file"
                key = rel if label == "top" else "root/" + rel
                role, qnx, cp, disp, note = class_a11(key, f)
                rowsA11.append((label + "/" + rel, kind, sz, role, qnx, cp,
                                disp, note))
    # integration scripts
    rowsInt = []
    for label, d in A11_INTEG_DIRS:
        if not os.path.isdir(d):
            continue
        for f in sorted(os.listdir(d)):
            p = os.path.join(d, f)
            if not os.path.isfile(p) or not f.endswith(".sh"):
                continue
            role = "A11 integration script (" + label + "/" + f + ")"
            if f in ("a11_player_start.sh", "install_player_hook.sh",
                     "uninstall_player_hook.sh"):
                cp = "in-place player wrapper experiment; do not use final"
                disp = "A11-LEGACY"
            elif f in ("a11_registrar.sh", "a11_sync_cards.sh"):
                cp = "stock installer/Apk2Bar + card staging; A11-INTEG"
                disp = "A11-INTEG"
            elif f in ("run_zygote.sh",):
                cp = "A11 env/zygote; devuser/on-demand; A11-CORE"
                disp = "A11-CORE"
            elif f.startswith("mark_") or "pathtrust" in f or \
                    f.startswith("install_pathtrust"):
                cp = "pathtrust marks for modified player binaries; only for " \
                     "in-place experiment"
                disp = "A11-SUPPORT"
            elif f.startswith(("finish_", "rewrite_", "restore_",
                               "fix_", "map_", "add_")):
                cp = "in-place mapping/recovery experiment; not final"
                disp = "A11-LEGACY"
            else:
                cp = "A11 validation/deployment helper"
                disp = "A11-SUPPORT"
            rowsInt.append((label + "/" + f, os.path.getsize(p),
                            role, cp, disp))
    for f in ART_SCRIPTS:
        p = os.path.join(REPO, "tools", "a11-player", "art", f)
        if not os.path.isfile(p):
            continue
        role = "A11 root/relay script (" + f + ")"
        if f in ("control_relay.sh", "a11_on_demand.sh"):
            cp = "correct parallel/on-demand architecture; root relay -> " \
                 "devuser A11"
            disp = "A11-CORE"
        elif f == "a11_boot.sh":
            cp = "devuser headless boot; validation only"
            disp = "A11-OPT"
        elif f == "a11boot_start.sh":
            cp = "AutoRoot /var/addons addon; optional/legacy; not final " \
                 "stock-card path"
            disp = "A11-OPT"
        else:
            cp = "validation/restore helper"
            disp = "A11-SUPPORT"
        rowsInt.append(("art/" + f, os.path.getsize(p), role, cp, disp))

    # TSVs
    h43 = ["path", "type", "bytes", "mode", "kind", "sha256", "role",
           "qnx_hw", "a11_counterpart", "disposition", "notes"]
    write_tsv(os.path.join(OUT, "4.3-player-package.tsv"), h43, rows43)
    write_tsv(os.path.join(OUT, "4.3-player-appdata.tsv"),
              ["path", "type", "bytes", "mode", "role", "qnx_hw",
               "a11_counterpart", "disposition", "notes"], rowsApp)
    write_tsv(os.path.join(OUT, "4.3-player-var.tsv"),
              ["path", "type", "bytes", "mode", "role", "qnx_hw",
               "a11_counterpart", "disposition", "notes"], rowsVar)
    write_tsv(os.path.join(OUT, "a11-player.tsv"),
              ["path", "kind", "bytes", "role", "qnx_hw",
               "4.3_counterpart", "disposition", "notes"], rowsA11)
    write_tsv(os.path.join(OUT, "a11-integration.tsv"),
              ["script", "bytes", "role", "mapping", "disposition"], rowsInt)
    write_tsv(os.path.join(OUT, "4.3-player-directories.tsv"),
              ["path", "type", "mode"],
              [(r[0], r[1], r[3]) for r in dirs43])

    # Markdown appendices
    write_md_table(os.path.join(REPO, "notes",
                                "a11-player-appendix-4.3-package.md"),
                   "Appendix A — complete 4.3 player package inventory",
                   ["Path", "Type", "Bytes", "Kind", "Role", "QNX/HW",
                    "A11 counterpart", "Disposition", "Notes"],
                   [(r[0], r[1], r[2], r[4], r[6], r[7], r[8], r[9], r[10])
                    for r in rows43])
    write_md_table(os.path.join(REPO, "notes",
                                "a11-player-appendix-4.3-appdata.md"),
                   "Appendix B — 4.3 player appdata inventory",
                   ["Path", "Type", "Bytes", "Role", "QNX/HW",
                    "A11 counterpart", "Disposition", "Notes"],
                   [(r[0], r[1], r[2], r[4], r[5], r[6], r[7], r[8])
                    for r in rowsApp])
    write_md_table(os.path.join(REPO, "notes",
                                "a11-player-appendix-4.3-var.md"),
                   "Appendix C — AutoRoot/var payload inventory",
                   ["Path", "Type", "Bytes", "Role", "QNX/HW",
                    "A11 counterpart", "Disposition", "Notes"],
                   [(r[0], r[1], r[2], r[4], r[5], r[6], r[7], r[8])
                    for r in rowsVar])
    write_md_table(os.path.join(REPO, "notes",
                                "a11-player-appendix-a11.md"),
                   "Appendix D — complete A11 player inventory",
                   ["Path", "Kind", "Bytes", "Role", "QNX/HW",
                    "4.3 counterpart", "Disposition", "Notes"],
                   rowsA11)
    write_md_table(os.path.join(REPO, "notes",
                                "a11-player-appendix-integration.md"),
                   "Appendix E — A11 integration/deployment scripts",
                   ["Script", "Bytes", "Role", "Mapping", "Disposition"],
                   rowsInt)

    # summary
    print("4.3 package rows", len(rows43), "dirs", len(dirs43))
    print("4.3 appdata rows", len(rowsApp))
    print("4.3 var rows", len(rowsVar))
    print("A11 rows", len(rowsA11))
    print("integration rows", len(rowsInt))
    print("4.3 kinds", Counter(r[4] for r in rows43).most_common())
    print("4.3 dispositions", Counter(r[9] for r in rows43).most_common())
    print("A11 dispositions", Counter(r[6] for r in rowsA11).most_common())
    print("A11 kinds", Counter(r[1] for r in rowsA11).most_common())
    print("4.3 role groups", Counter(r[6].split(" (")[0] for r in rows43).most_common(25))
    return 0


if __name__ == "__main__":
    raise SystemExit(build())
