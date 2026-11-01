#!/usr/bin/env python3
"""Report types referenced by selected services.jar methods but defined nowhere.

The staged framework.jar is a reduced build.  A class whose method signature
mentions a missing type fails verification at load time (LinkageError), which
is how MediaSessionService died on android.media.Session2Token.

This scans the method signatures of the system services that SystemServer
starts during boot and reports any type descriptor that no jar on the boot
classpath defines.
"""
import glob
import os
import re
import sys
import zipfile

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import gen_servers_stub as g  # noqa: E402

JARS = glob.glob(os.path.join(HERE, 'out', 'jars', '*.jar'))
JARS += [os.path.join(HERE, 'out', 'faketest_media2.jar')]

SERVICE_CLASSES = [
    'Lcom/android/server/RestrictionsManagerService;',
    'Lcom/android/server/media/MediaRouterService;',
    'Lcom/android/server/biometrics/BiometricService;',
    'Lcom/android/server/biometrics/AuthService;',
    'Lcom/android/server/pm/ShortcutService$Lifecycle;',
    'Lcom/android/server/pm/LauncherAppsService;',
    'Lcom/android/server/pm/CrossProfileAppsService;',
    'Lcom/android/server/people/PeopleService;',
    'Lcom/android/server/media/projection/MediaProjectionManagerService;',
    'Lcom/android/server/slice/SliceManagerService;',
    'Lcom/android/server/camera/CameraServiceProxy;',
    'Lcom/android/server/stats/pull/StatsPullAtomService;',
    'Lcom/android/server/incident/IncidentCompanionService;',
    'Lcom/android/server/MmsServiceBroker;',
    'Lcom/android/server/autofill/AutofillManagerService;',
    'Lcom/android/server/clipboard/ClipboardService;',
    'Lcom/android/server/appbinding/AppBindingService;',
    'Lcom/android/server/appbinding/AppBindingService$Lifecycle;',
    'Lcom/android/server/media/MediaSessionService;',
    'Lcom/android/server/media/MediaSessionService$SessionManagerImpl;',
    'Lcom/android/server/display/ColorDisplayService;',
    'Lcom/android/server/HardwarePropertiesManagerService;',
    'Lcom/android/server/power/ThermalManagerService;',
    'Lcom/android/server/NetworkTimeUpdateService;',
    'Lcom/android/server/emergency/EmergencyAffordanceService;',
    'Lcom/android/server/notification/NotificationManagerService;',
    'Lcom/android/server/trust/TrustManagerService;',
    'Lcom/android/server/StorageManagerService;',
    'Lcom/android/server/pm/UserManagerService;',
    'Lcom/android/server/wallpaper/WallpaperManagerService;',
    'Lcom/android/server/pm/PackageManagerService;',
    'Lcom/android/server/SystemServer;',
    'Lcom/android/server/SystemServiceManager;',
]

TYPE_RE = re.compile(r'L[^;]+;')


def class_defs(dex):
    base = dex.u32(100)
    n = dex.u32(96)
    for i in range(n):
        yield dex.type_str(dex.u32(base + 32 * i))


def method_sigs(dex, cls):
    """Yield (name, signature) for direct+virtual methods of cls."""
    defs = dex.u32(100)
    n = dex.u32(96)
    for i in range(n):
        off = defs + 32 * i
        if dex.type_str(dex.u32(off)) != cls:
            continue
        data_off = dex.u32(off + 24)
        if not data_off:
            return
        o = data_off
        sf, o = dex.uleb(o)
        inf, o = dex.uleb(o)
        dm, o = dex.uleb(o)
        vm, o = dex.uleb(o)
        for _ in range(sf + inf):
            _, o = dex.uleb(o)
            _, o = dex.uleb(o)
        for count in (dm, vm):
            mid = 0
            for _ in range(count):
                diff, o = dex.uleb(o)
                mid += diff
                _, o = dex.uleb(o)
                _, o = dex.uleb(o)
                mo = dex.u32(92) + 8 * mid
                name = dex.string(dex.u32(mo + 4))
                sig = dex.proto_sig(dex.u16(mo + 2))
                yield name, sig
        return


def main():
    defined = set()
    dexes = []
    for p in JARS:
        try:
            z = zipfile.ZipFile(p)
        except Exception:
            continue
        for n in z.namelist():
            if not n.endswith('.dex'):
                continue
            try:
                dex = g.Dex(bytearray(z.read(n)))
                defined |= set(class_defs(dex))
                dexes.append((p, n, dex))
            except Exception:
                pass
    print('defined types:', len(defined))

    reported = 0
    for p, n, dex in dexes:
        if 'services' not in os.path.basename(p).lower():
            continue
        for cls in SERVICE_CLASSES:
            try:
                sigs = list(method_sigs(dex, cls))
            except Exception:
                continue
            missing = set()
            for name, sig in sigs:
                for t in TYPE_RE.findall(sig):
                    if t not in defined:
                        missing.add(t)
            if missing:
                reported += 1
                print('====', cls, '(', os.path.basename(p), n, ')')
                for m in sorted(missing):
                    print('   MISSING', m)
    if reported == 0:
        print('no missing signature types in the scanned services')


if __name__ == '__main__':
    main()
