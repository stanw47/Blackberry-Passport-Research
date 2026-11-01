#!/usr/bin/env python3
"""Verify that the cumulative staged services.jar carries every expected patch."""
import sys
import zipfile

HERE = r'C:\Users\Stanley Williamson\Desktop\Blackberry-Passport-Research\tools\a11-player\art'
sys.path.insert(0, HERE)
import gen_servers_stub as g  # noqa: E402
import patch_services_method as p  # noqa: E402
import patch_callsite as pc  # noqa: E402
import patch_ctor_return as pr  # noqa: E402

JAR = sys.argv[1] if len(sys.argv) > 1 else HERE + r'\out\jars\services.phasefix.jar'

RET_VOID = {
    ('Lcom/android/server/StorageManagerService;', 'fstrim', '(ILandroid/os/IVoldTaskListener;)V'),
    ('Lcom/android/server/StorageManagerService;', 'runIdleMaint', '(Ljava/lang/Runnable;)V'),
    ('Lcom/android/server/StorageManagerService;', 'prepareUserStorageInternal', '(Ljava/lang/String;III)V'),
    ('Lcom/android/server/BatteryService;', 'registerHealthCallback', '()V'),
    ('Lcom/android/server/pm/PackageManagerService;', 'waitForAppDataPrepared', '()V'),
    ('Lcom/android/server/audio/AudioService;', 'onReinitVolumes', '(Ljava/lang/String;)V'),
    ('Lcom/android/server/audio/AudioService;', 'initMinStreamVolumeWithoutModifyAudioSettings', '()V'),
    ('Lcom/android/server/audio/AudioService;', 'readAndSetLowRamDevice', '()V'),
    ('Lcom/android/server/location/LocationManagerService;', 'initializeGnss', '()V'),
    ('Lcom/android/server/webkit/WebViewUpdateService;', 'prepareWebViewInSystemServer', '()V'),
    ('Lcom/android/server/WiredAccessoryManager;', 'onSystemReady', '()V'),
    ('Lcom/android/server/BatteryService;', 'processValuesLocked', '(Z)V'),
    ('Lcom/android/server/BatteryService;', 'shutdownIfNoPowerLocked', '()V'),
    ('Lcom/android/server/BatteryService;', 'shutdownIfOverTempLocked', '()V'),
    ('Lcom/android/server/voiceinteraction/VoiceInteractionManagerService;', 'onStart', '()V'),
    ('Lcom/android/server/voiceinteraction/VoiceInteractionManagerService;', 'onBootPhase', '(I)V'),
    ('Lcom/android/server/voiceinteraction/VoiceInteractionManagerService;', 'onSwitchUser', '(Landroid/content/pm/UserInfo;Landroid/content/pm/UserInfo;)V'),
    ('Lcom/android/server/voiceinteraction/VoiceInteractionManagerService;', 'onUserStarting', '(Lcom/android/server/SystemService$TargetUser;)V'),
    ('Lcom/android/server/voiceinteraction/VoiceInteractionManagerService;', 'onUserUnlocking', '(Lcom/android/server/SystemService$TargetUser;)V'),
    ('Lcom/android/server/Watchdog;', 'run', '()V'),
    ('Lcom/android/server/SystemServiceManager;', 'startServiceFromJar', '(Ljava/lang/String;Ljava/lang/String;)Lcom/android/server/SystemService;'),
    ('Lcom/android/server/PersistentDataBlockService;', 'onStart', '()V'),
    ('Lcom/android/server/PersistentDataBlockService;', 'onBootPhase', '(I)V'),
    ('Lcom/android/server/stats/pull/StatsPullAtomService;', 'onBootPhase', '(I)V'),
    ('Lcom/android/server/power/ThermalManagerService;', 'onBootPhase', '(I)V'),
    ('Lcom/android/server/display/DisplayManagerService;', 'registerWifiDisplayAdapterLocked', '()V'),
    ('Lcom/android/server/notification/NotificationManagerService;', 'registerNotificationPreferencesPullers', '()V'),
    ('Lcom/android/server/audio/AudioService;', 'scheduleLoadSoundEffects', '()V'),
    ('Lcom/android/server/GestureLauncherService;', 'onBootPhase', '(I)V'),
    ('Lcom/android/server/StorageManagerService;', 'handleSystemReady', '()V'),
    ('Lcom/android/server/notification/SnoozeHelper;', 'scheduleRepostsForPersistedNotifications', '(J)V'),
    ('Lcom/android/server/SystemServer;', 'lambda', '()V'),
    ('Lcom/android/server/policy/PermissionPolicyService;', 'grantOrUpgradeDefaultRuntimePermissionsIfNeeded', '(I)V'),
}

RET_ZERO = {
    ('Lcom/android/server/BatteryService;', 'isPoweredLocked', '(I)Z'),
    ('Lcom/android/server/BatteryService;', 'shouldSendBatteryLowLocked', '()Z'),
    ('Lcom/android/server/BatteryService;', 'shouldShutdownLocked', '()Z'),
    ('Lcom/android/server/BatteryService$LocalService;', 'getBatteryLevel', '()I'),
    ('Lcom/android/server/BatteryService$LocalService;', 'getBatteryChargeCounter', '()I'),
    ('Lcom/android/server/BatteryService$LocalService;', 'getBatteryFullCharge', '()I'),
    ('Lcom/android/server/voiceinteraction/VoiceInteractionManagerService;', 'isSupported', '(Landroid/content/pm/UserInfo;)Z'),
    ('Lcom/android/server/voiceinteraction/VoiceInteractionManagerService;', 'isUserSupported', '(Lcom/android/server/SystemService$TargetUser;)Z'),
}

RET_NULL = {
    ('Lcom/android/server/NsdService;', 'create', '(Landroid/content/Context;)Lcom/android/server/NsdService;'),
    ('Lcom/android/server/locksettings/LockSettingsService$Injector;', 'getRecoverableKeyStoreManager', '(Landroid/security/KeyStore;)Lcom/android/server/locksettings/recoverablekeystore/RecoverableKeyStoreManager;'),
}


def first_units(d, code):
    ins = code + 16
    return d[ins:ins + 8].hex()


def main():
    z = zipfile.ZipFile(JAR)
    dexes = [(n, g.Dex(bytearray(z.read(n))), z.read(n))
             for n in z.namelist() if n.endswith('.dex')]
    missing = []
    for group, expect in (('void', '0e00'), ('zero', '1200'), ('null', '1200')):
        table = {'void': RET_VOID, 'zero': RET_ZERO, 'null': RET_NULL}[group]
        for cls, name, sig in table:
            found = None
            for n, dex, d in dexes:
                try:
                    code = p.find_method(dex, cls, name, sig)
                except Exception:
                    code = None
                if code:
                    found = (n, first_units(d, code))
                    break
            if not found:
                missing.append((cls, name, sig, 'METHOD NOT FOUND'))
            elif not found[1].startswith(expect):
                missing.append((cls, name, sig, 'BYTES ' + found[1]))
    # call-site nop in DockObserver.<init>
    dock = None
    for n, dex, d in dexes:
        try:
            code = pc.find_code(dex, 'Lcom/android/server/DockObserver;', '<init>',
                                '(Landroid/content/Context;)V')
        except Exception:
            code = None
        if code:
            ins = code + 16
            dock = d[ins + 2 * 70:ins + 2 * 70 + 6].hex()
            break
    if dock is None:
        missing.append(('DockObserver', '<init>', '', 'METHOD NOT FOUND'))
    elif dock != '000000000000':
        missing.append(('DockObserver', '<init>', '', 'CALLSITE ' + dock))
    # VoiceInteraction ctor early return
    vi = None
    for n, dex, d in dexes:
        try:
            code = pr.find_code(dex, 'Lcom/android/server/voiceinteraction/VoiceInteractionManagerService;',
                                '<init>', '(Landroid/content/Context;)V')
        except Exception:
            code = None
        if code:
            vi = d[code + 16:code + 16 + 12].hex()
            break
    if vi is None:
        missing.append(('VoiceInteractionManagerService', '<init>', '', 'METHOD NOT FOUND'))
    elif '0e00' not in vi:
        missing.append(('VoiceInteractionManagerService', '<init>', '', 'CTOR ' + vi))

    print('patches verified:', len(RET_VOID) + len(RET_ZERO) + len(RET_NULL) + 2)
    if missing:
        print('MISSING/UNEXPECTED:')
        for m in missing:
            print(' ', m)
    else:
        print('all expected patches present')


if __name__ == '__main__':
    main()
