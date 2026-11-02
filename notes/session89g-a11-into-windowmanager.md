# Session 89g — from the kResolving CHECK into WindowManagerService

## Headline

system_server now reaches `startOtherServices` and starts WindowManagerService.
The boot no longer dies on ART, Binder, PackageManager, SettingsProvider or
the input stack; the current frontier is the display/SurfaceControl boundary
(no SurfaceFlinger).

## Blockers cleared in this session (in order)

1. **Stale heap / kResolving CHECK** (previous entry): patched
   `art::ZeroAndReleasePages` and `art::MemMap::MadviseDontNeedAndZero` in
   libartbase to zero pages, because `kMadviseZeroes` is true in this build and
   QNX treats `madvise` as a hint.
2. **Binder `ibinderForJavaObject` crash**: `libandroid_runtime.so` was above
   the 4 MB `/proc/self/mappings` buffer, so its GOT was never interposed and
   QNX's `pthread_mutex_init` overwrote `android::Mutex` in
   `JavaBBinderHolder`, clobbering `wp<JavaBBinder>`. Buffer raised to 20 MB and
   a second `interpose_pthreads()` runs after libandroid_runtime is mapped.
3. **`ZeroAndReleasePages` resolving into a stub library**: the WS1 loader's
   lazy binding is unusable for these modules (GOT[1] link map is invalid), so
   the PLT veneers `0x4fc1d0`/`0x4fbac0` are rewritten with absolute
   `movw/movt/bx` jumps to flat Thumb trampolines that call the hooks.
4. **BatteryService health HAL**: `services.jar` patched so
   `registerHealthCallback` returns instead of calling
   `RemoteException.rethrowFromSystemServer()` (`services.health2.jar`,
   dex offset `0x32a5be`, `invoke` → `return-void`).
5. **SettingsProvider**:
   - staged `SettingsProvider.apk` (runs in the `system` process);
   - created `/data/user_de/0/com.android.providers.settings/databases`;
   - registered `SQLiteConnection`/`SQLiteGlobal`/`SQLiteDebug`/`CursorWindow`
     JNI;
   - `pthread_mutexattr_*`/`pthread_condattr_*` shims (QNX's attr structs are
     bigger than bionic's 4-byte ones and were smashing the SQLite stack
     canary);
   - bionic→QNX `open()` flag translation (`O_CREAT` 0x40 vs 0x100): settings.db
     was never created before;
   - `fcntl` record locks emulated as success (single process);
   - `/data` mapped onto `$ANDROID_DATA` for all path-taking libc wrappers;
   - `statvfs` translated to the bionic struct layout plus a path mapping;
   - ashmem emulated on QNX `/dev/shmem` (CursorWindow).
6. **AMS `DevelopmentSettingsObserver`**: staged `Shell.apk`
   (`com.android.shell`).
7. **`getrandom`**: implemented from `/dev/urandom` and wired to syscall 384;
   BoringSSL aborts without it.
8. **`libandroid_servers.so`**: the real library pulls in ~230 HIDL libs and
   crashes while loading one of them.  Replaced it with a generated stub that
   registers every `com.android.server` native method (263 methods / 50
   classes) against return-type-appropriate no-ops, including
   `VibratorService.vibratorInit` and `InputManagerService.nativeInit`.
   Generator: `gen_servers_stub.py`.
9. **Graphics JNI**: a generated `stubs/libhwui.so` shadows the real library,
   so `register_android_graphics_classes` was a no-op.  The real libhwui is
   loaded as `libhwui_r.so` (soname patched) and used only for the graphics
   registration; `dlsym` interception supplies the
   `AHardwareBuffer_*`/`ANativeWindow_*`/`ASurfaceTexture_*`/`AImage*` glue.
10. **Input**: real `libinput.so` installed over the stub; `socketpair`
    `SOCK_SEQPACKET` emulated with `SOCK_STREAM`; InputChannel and
    InputEventReceiver JNI groups registered.
11. **Signal numbers**: the probe's own `sigaction(SIGBUS)` was going through
    the bionic→QNX translator (QNX SIGBUS 10 → SIGUSR1 16), so real SIGBUS
    faults terminated without a dump.  Fault handlers now use raw QNX
    `sigaction`.
12. **WMS display plumbing**:
    - `SurfaceSession.nativeCreate/nativeDestroy` stubbed (the real
      `SurfaceComposerClient` constructor resolves to a stub and returns 0,
      so `incStrong(null)` crashed);
    - `SystemSensorManager` natives stubbed (nativeCreate blocked on the absent
      sensor service and tripped the Watchdog);
    - all 88 `android.view.SurfaceControl`/`Transaction` natives are now
      generated as signature-correct stubs (`gen_jni_stubs.py` →
      `jni_extra.h`, `install_extra_jni()`), with the existing display-query
      fakes re-registered afterwards.

## Current state

`out/zy415.txt`: the 88-method SurfaceControl table was installed, but the
Watchdog still reported the main thread blocked in
`SurfaceControl.nativeCreate`.  A single 88-entry `RegisterNatives` call
appears to abort on the first signature that does not match the deployed
framework (the local `out/jars/framework.jar` is older/smaller than the
deployed one), leaving `nativeCreate` bound to the real implementation.
`gen_jni_stubs.py` now registers each method individually and logs
`JX <class> ok=N bad=M`, so one mismatch cannot block the rest.  `zy416.txt`
is the first run with per-method registration.

The zy414/zy415 block looked like:

```
Watchdog: *** WATCHDOG KILLING SYSTEM PROCESS: Blocked in handler on main thread (main)
Watchdog:     at android.view.SurfaceControl.nativeCreate(Native Method)
Watchdog:     at android.view.SurfaceControl.<init>(SurfaceControl.java:988)
Watchdog:     at android.view.SurfaceControl$Builder.build(SurfaceControl.java:657)
Watchdog:     at com.android.server.wm.DisplayContent.<init>(DisplayContent.java:996)
```

`/data/system/dropbox` was also missing; it now exists on the staged root.

## Device state

- probe + compat deployed; `libs/libandroid_servers.so` = generated stub
  (real copy: `libs/libandroid_servers.so.oldstub` is the previous 5 KB stub;
  the full real library is in `servlibs/`).
- `stubs/libinput.so` = real libinput (backup `libinput.so.oldstub`).
- `stubs/libpdfium.so` = FPDF stub (backup `libpdfium.so.old`).
- `androidlibs/libhwui_r.so` = real libhwui with soname patched to
  `libhwui_so`.
- `root/priv-app/{SettingsProvider,Shell,LineageSettingsProvider}` staged.
- `servlibs/` holds the 234-library closure (unused now, kept for future
  reference).
- `/apex` and `A11_IMAGE` unchanged.

## Next

1. Confirm `zy415` gets past `DisplayContent`/`SurfaceControl.nativeCreate`.
2. Then chase the next blocker until `PHASE_500/550/600`; `startHomeActivity`
   and SystemUI will need `SystemUI.apk` and more of the app layer.

## Diagnostic note (zy417/zy418)

`diag417.ps1` attached at 205 s and found only the zygote parent (single
`a11artprobe`), i.e. the pre-fork phase lasts longer than 205 s; the main
thread it saw was the zygote's signal wait.  Sample after the child exists:
`diag2.ps1` waits for two pids and for `StartWindowManagerService`, then
attaches to the second pid twice, 20 s apart.

The reported `SurfaceControl.nativeCreate` frame is the real C function at
`libandroid_runtime+0xa5e10` (JNI table entry at `0x116f68`).  Because
`RegisterNatives` reported `ok=88 bad=0` yet the call still entered that
function, `patch_surface_create()` now overwrites its entry with
`movw r0,#0x1000; movs r1,#0; bx lr` and logs `SCCREATE patched`.

`zy418.txt` confirms the entry patch: `SCCREATE patched at ...`, no
Watchdog kill, and the crash moves one step later to
`libandroid_runtime+0xa62cb` = `nativeSetLayer` (`+0xa6294..0xa62f8`), i.e.
`DisplayContent` got past the surface create and then hit another real
Transaction native.  This proves the Java-side `RegisterNatives` override is
not reaching the class WMS uses, so the full table patch
(`patch_sc_jni_all`, `scjni_patch.h`) is now called after
`install_extra_jni()` and patches all 88 real entries.  `zy419.txt` is the
first run with both the table patch and the full 65-APK app set staged.

The full app set (123.8 MB, `/system/priv-app` + `/system/app`) is packaged
as `out/fullapps.tar` and deployed by `stage_fullapps.ps1`, so services that
look for Bluetooth, NetworkStack, Telecom/TeleService, MediaProvider, etc. no
longer start with a missing package.

`StorageManagerService.connectVold()` tolerates a missing `vold` binder
(`"vold not found; trying again"` and retries), so no fake vold is required
yet.

The staged root originally had **no `/system/etc/permissions` at all**.
`gen_extra_etc.py` now extracts `etc/permissions`, `etc/sysconfig` and
`etc/default-permissions` (39 files, 118 KB) into `out/extra_etc.tar` with a
tree rooted at `ANDROID_ROOT`; `stage_fullapps.ps1` deploys it together with
the app set.  A11 only records privapp violations (and throws in
`PermissionManagerService.systemReady`) when
`ro.control_privapp_permissions=enforce`, which is unset here, so the missing
allowlists were not fatal — but the files are now deployed for correctness.

## zy419 result: into the long tail of startOtherServices

`zy419.txt` (700 s window) reached:

```
StartWindowManagerService
StartStorageManagerService
StartStorageStatsService
StartUiModeManager
```

with no SAFE dump, no watchdog, no `Failure starting ...`.  The process then
died from an uncaught exception on the StorageManagerService handler thread:

```
*** FATAL EXCEPTION IN SYSTEM PROCESS: StorageManagerService
java.lang.NullPointerException: Attempt to invoke interface method
    'boolean android.os.IVold.needsCheckpoint()' on a null object reference
  at StorageManagerService.needsCheckpoint(StorageManagerService.java:3191)
  at StorageManagerService.fstrim(StorageManagerService.java:2503)
  at StorageManagerService$StorageManagerServiceHandler.handleMessage(...:749)
```

`UpdatePackagesIfNeeded` triggers `Running fstrim idle maintenance`; with no
`vold` binder, the maintenance path NPEs and AndroidRuntime kills the system
process.  Patching `needsCheckpoint()` alone is not enough (it then NPEs on
`mVold.fstrim`), so `patch_services_vold.py` rewrites both maintenance entry
points to `return-void`:

- `StorageManagerService.fstrim(ILandroid/os/IVoldTaskListener;)V`
- `StorageManagerService.runIdleMaint(Ljava/lang/Runnable;)V`

Result jar: `out/jars/services.vold.jar` (checksum/signature recomputed).
Skipping fstrim/idle-GC is harmless for bring-up.  `zy420.txt` tests this and
the new app-child `nativePostForkChild` wrapper.

`zy420` failed early with SIGILL at `libart+0x38dbe0`: the wrapper called the
real `nativePostForkChild` function pointer without the Thumb bit, so it
executed Thumb code in ARM state.  Fixed by storing
`(void *)((unsigned long)p | 1UL)`; the prologue check remains.  `zy421`
tests the fix plus the vold patch.

`zy421` passed fstrim, reached `StartLockSettingsService` and
`StartTestHarnessMode`, then failed with:

```
java.lang.RuntimeException: android.os.RemoteException: no hwservicemanager
  at VendorLock.getOemLockHalService(VendorLock.java:46)
  at OemLockService.isHalPresent(OemLockService.java:57)
  at SystemServer.startOtherServices(SystemServer.java:1374)
```

`isHalPresent()` is called unguarded, so the HwBinder override that threw
`RemoteException` for every HIDL service broke boot.  It now returns null and
logs once (`HWBINDER getService -> null`), which is the normal "HAL absent"
contract for HIDL clients.  `zy422` tests this.

Note on feature flags: the image's `/system/etc/permissions` contains **no
`android.hardware.*` feature XMLs** (hardware features normally live on the
vendor/product partitions we do not have).  `platform.xml` declares no
features either, so `FEATURE_WIFI`, `FEATURE_BLUETOOTH`, etc. are false and
`StartWifi`/`StartBluetoothService` are skipped.  If those partitions/features
are ever restored, `WIFI_APEX_SERVICE_JAR_PATH`
(`/apex/com.android.wifi/javalib/service-wifi.jar`) must be staged from
`/system/apex/com.android.wifi/javalib/service-wifi.jar` as well.

`zy422` then died at AMS start because the **Watchdog thread** hit:

```
*** FATAL EXCEPTION IN SYSTEM PROCESS: watchdog
java.lang.NullPointerException: Attempt to invoke interface method
  'java.util.ArrayList android.hidl.manager.V1_0.IServiceManager.debugDump()'
  on a null object reference
  at com.android.server.Watchdog.getInterestingHalPids(Watchdog.java:520)
```

`getInterestingHalPids()` catches `RemoteException` but not a null HIDL
manager.  The HwBinder override therefore now throws `RemoteException` only
for interface names containing `android.hidl.manager` (Watchdog's path) and
returns null for every other HAL (so `OemLockService.isHalPresent()` and
similar stay non-fatal).  `zy423` tests this.

## Zygote / app spawning status (next milestone after system_server)

`setup_zygote_socket()` creates and listens on
`/accounts/devuser/a11art/zygote.sock` and `usap_pool.sock`.  The probe then
calls the real `ZygoteInit.main("app_process", "--abi-list=...",
"--enable-lazy-preload", "start-system-server")`; the log shows
`Zygote: Accepting command socket connections`, i.e. the **Java
`ZygoteServer` select loop is running and does accept app-spawn requests**.
The system_server fork itself goes through our `nativeForkSystemServer`
override (`zyg_fork_system_server`).

That means the remaining app-child problem is not the socket protocol: real
app forks use `Zygote.nativeForkAndSpecialize`, and QNX restores clean
file-backed code pages in the child, so the child needs the probe's in-memory
patches re-applied (TLS, PLT veneers, GOT interpositions).  The system_server
child does this in `zyg_child_post_fork`; app children do not.

Implemented (not yet exercised): the probe resolves the real
`ZygoteHooks.nativePostForkChild` in libart (`0x38dbdc`, prologue-checked),
registers `zyg_postforkchild` under the same JNI name, and the wrapper
re-applies `reapply_code_patches("app")` when `g_patches_applied` is 0 before
calling the real native.  The system_server child sets that flag in
`zyg_child_post_fork`, so its path is a pass-through.  A real spawn
(Bluetooth/SystemUI after boot) will exercise the app path.

This is why a visible launcher/SystemUI is a separate milestone from
`startOtherServices`: the services can start without app processes, but any
`bindService`/`startService` into an app needs a working child.



Home activity: `RootWindowContainer.startHomeOnDisplay` returns a boolean and
logs when nothing resolves; callers ignore the result, so a missing launcher
does not abort boot.

## Fallback for the SurfaceControl binding

`gen_sc_jni_patch.py` scans `libandroid_runtime` for the 88 real
`JNINativeMethod` entries of `android.view.SurfaceControl` and emits
`scjni_patch.h`, a table of function VAs plus a `patch_sc_jni_all()` that
overwrites each entry with a return-type-appropriate stub (all 88 are Thumb
in this build).  Use it if `DisplayContent` proceeds past `nativeCreate` but
blocks/crashes in the follow-up calls (`Transaction.setLayer`,
`setLayerStack`, `show`, `apply`), which would mean the Java-side
`RegisterNatives` override is not reaching the class WMS uses.

## Image completeness (UI is not in system.img)

Enumerating `system.img` shows 41 priv-app and 24 app packages, but **no
SystemUI, Settings, Launcher/Trebuchet**, and `/system_ext/*` and
`/product/*` are empty.  On Android 11 those packages normally live in the
`system_ext` and `product` dynamic partitions, which this image does not
contain.  Consequences:

- `startSystemUi()` will keep logging `SysUI package not found!`; it is
  wrapped in a try/catch in `startOtherServices`, so it should not abort the
  boot.
- `startHomeActivity` has no HOME activity to launch; expect a warning or a
  tolerated failure rather than a UI.
- A visible home screen therefore needs either the missing `system_ext`/
  `product` images or small synthetic `com.android.systemui` and launcher
  APKs (compile against the SDK, sign, stage).  That is a separate milestone
  from "system_server completes startOtherServices".

## zy424-zy426: netd/NSD blocking and a dex-verifier trap

`zy424` completed `startCoreServices` and the early `startOtherServices`, then
the Watchdog killed the main thread in `NetworkManagementService.create()` ->
`connectNativeNetdService()` -> `NetdService.get()`, which waits forever for
the absent netd binder.

`zy425` patched `connectNativeNetdService()` to return early and moved the
blocker to `NsdService.create()` -> `NativeCallbackReceiver.awaitConnection()`
(also waiting on netd).

While reading the `zy426` log, a more important bug surfaced:

```
java.lang.VerifyError: Verifier rejected class com.android.server.StorageManagerService:
  void ...fstrim(...): 'try' block starts inside an instruction (5)
  void ...runIdleMaint(...): wide register index out of range (6+1 >= 5)
...
BOOT FAILURE starting NetworkManagement Service
  ... connectNativeNetdService(): register index out of range (5 >= 5)
```

The old `patch_services_method.py` wrote a 2-byte `return-void` over the first
code unit of a method.  When the original first instruction was 2-3 code
units (e.g. `const-string`, `invoke-*`), the leftover units were decoded as
bogus instructions; every later instruction/try-block boundary shifted and
ART rejected the **whole class**.  Consequences: `StorageManagerService` never
started, so `context.getSystemService(StorageManager.class)` was null, and
`DeviceStorageMonitorService.check()` NPE'd on a handler thread (fatal, zy426).
`NetworkManagementService` was likewise rejected, cascading into
Connectivity/NetworkStats/NetworkPolicy/IpSec "BOOT FAILURE" messages.

Fix: `patch_services_method.py` now computes the original first instruction's
length with a Dalvik instruction-size table and pads the return stub with
`nop`s to exactly that length (`write_stub`), preserving instruction and
try-block boundaries.  For the 1-unit case it writes
`const/4 v0,#0` + a single-unit return over two units.  `services.verify.jar`
was rebuilt **from stock services.jar** with seven verifier-safe patches:

- `StorageManagerService.fstrim` -> return-void
- `StorageManagerService.runIdleMaint` -> return-void
- `StorageManagerService.prepareUserStorageInternal` -> return-void
- `BatteryService.registerHealthCallback` -> return-void
- `NetworkManagementService.connectNativeNetdService` -> return-void
- `NsdService.create` -> return-null
- `PackageManagerService.waitForAppDataPrepared` -> return-void

Each dex checksum/signature was recomputed and verified locally.

Also fixed: `FakeDisplay.info().density` was `320f`, but
`SurfaceControl.DisplayInfo.density` is a *scale*
(`LocalDisplayAdapter` does `densityDpi = density * 160`), so the framework
computed 51200 dpi and a 2 dp wide display.  It is now `2.0f` (320 dpi,
1280x720 -> 640x360 dp).  `out/faketest.jar` was rebuilt with javac + d8
containing only the eight intended classes.

`zy427` tests the verifier-safe jar, the netd/NSD early returns, and the
corrected display metrics.

## zy427: verifier fix works; AudioService MediaMetrics fatal; fake netd

With `services.verify.jar`, `StorageManagerService` and
`NetworkManagementService` really start (no more class rejection), so the
`DeviceStorageMonitorService` null-StorageManager fatal is gone.  `zy427`
reached `StartAudioService`; the only remaining service failures were
non-fatal and caught:

- `LockSettingsService`: `SQLiteCantOpenDatabaseException` opening
  `/data/system/recoverablekeystore.db` (file absent; caught by SystemServer).
- `ConnectivityService`: `NullPointerException: missing IDnsResolver`
  (caught; `connectivity` stays null).

Then `AudioService`'s `AudioSystemThread` called
`MediaMetrics.Item.record()` -> `native_submit_bytebuffer`, which has no JNI
implementation in this bring-up:

```
*** FATAL EXCEPTION IN SYSTEM PROCESS: AudioService
java.lang.UnsatisfiedLinkError: No implementation found for int
  android.media.MediaMetrics.native_submit_bytebuffer(java.nio.ByteBuffer, int)
  at android.media.MediaMetrics.native_submit_bytebuffer(Native Method)
  at com.android.server.audio.AudioService$AudioHandler.handleMessage(...)
```

Fix: the zygote registration block now binds
`android/media/MediaMetrics.native_submit_bytebuffer(Ljava/nio/ByteBuffer;I)I`
to a no-op returning 0.

Fake netd/dnsresolver: `NetdService.getInstance()` is literally
`ServiceManager.getService("netd")` + `INetd.Stub.asInterface`, so
`FakeServiceManager` now registers zero-reply `netd` and `dnsresolver`
binders next to `installd`.  `services.fakenetd.jar` leaves
`connectNativeNetdService` unpatched so `NetworkManagementService` gets a
fake `INetd` (its firewall/quota methods then return defaults instead of
NPE'ing), and `ConnectivityService` gets both `netd` and `dnsresolver`.
`zy428` tests this.

## LockSettingsService DB

`LockSettingsService` startup failed with `SQLiteCantOpenDatabaseException`:
`RecoverableKeyStoreManager`'s `CleanupManager.verifyKnownUsers()` ->
`RecoverableKeyStoreDb.getUserSerialNumbers()` opens
`/data/system/recoverablekeystore.db` through
`SQLiteOpenHelper.getReadableDatabase()`, which opens read-only and cannot
create a missing file.  Left unfixed, this also breaks `TrustManagerService`
at boot phase 500 (it registers a strong-auth tracker through
LockSettings).

`make_keystore_db.py` creates a valid DB with the exact
`RecoverableKeyStoreDbHelper` v6 schema (`keys`, `user_metadata`,
`recovery_service_metadata`, `root_of_trust`, `PRAGMA user_version=6`);
it is deployed to `root/data/system/recoverablekeystore.db`.

## zy428: AudioService onReinitVolumes; LockSettings bypass

`zy428` (MediaMetrics stub + fake netd/dnsresolver + pre-created DB) got past
the MediaMetrics `UnsatisfiedLinkError`, but AudioService then died on its
handler thread:

```
*** FATAL EXCEPTION IN SYSTEM PROCESS: AudioService
java.lang.NullPointerException: Attempt to read from field
  'int com.android.server.audio.AudioService$VolumeStreamState.mIndexMin'
  on a null object reference
  at AudioService.onReinitVolumes(AudioService.java:1188)
```

`AudioSystem.initStreamVolume` failed for stream 10 (no audio policy), so
`mStreamStates[streamType]` is null; `onReinitVolumes` dereferences it while
retrying.  Patch `AudioService.onReinitVolumes(String)` -> return-void.

The pre-created `recoverablekeystore.db` still could not be opened
read-only (`SQLiteCantOpenDatabaseException: Unknown reason`, native code 14
- the WAL/shm read path does not survive the QNX shim).  Cleaner bypass for
this bring-up: `LockSettingsService$Injector.getRecoverableKeyStoreManager(
android.security.KeyStore)` -> return-null.  The constructor stores it
without a null check, and only binder entry points (recoverable-keystore API)
dereference it, so boot is unaffected.

`services.audiofix.jar` = fake-netd + LockSettings bypass + AudioService
reinit no-op (all verifier-safe).  `zy429` tests it.

## zy429: AudioService low-RAM native hang

`zy429` passed LockSettings (5.9 s) and Connectivity, then the Watchdog killed
the main thread at StartAudioService:

```
Watchdog: at android.os.Process.getTotalMemory(Native Method)
Watchdog: at com.android.server.am.ProcessList.getMemoryInfo(ProcessList.java:1582)
Watchdog: at com.android.server.am.ActivityManagerService.getMemoryInfo(...)
Watchdog: at com.android.server.audio.AudioService.readAndSetLowRamDevice(AudioService.java:7693)
Watchdog: at com.android.server.audio.AudioService.<init>(AudioService.java:853)
Watchdog: at com.android.server.SystemServiceManager.startService(...:150)
Watchdog: at com.android.server.SystemServer.startOtherServices(SystemServer.java:1647)
```

The bionic `android_os_Process_getTotalMemory` native blocks under QNX; the
probe registers `getTotalMemory`/`getFreeMemory` overrides, but libandroid_runtime
re-binds them during runtime init, so the real JNI still ran.  Fix:
`AudioService.readAndSetLowRamDevice()` -> return-void
(`services.audiofix3.jar`), which avoids the `AMS.getMemoryInfo` binder call in
the AudioService constructor.  `services.audiofix4.jar` additionally no-ops
`LocationManagerService.initializeGnss()` as phase-600 insurance.  `zy430`
tests audiofix3.

## zy430: DockObserver UEventObserver abort

`zy430` (audiofix3) passed AudioService's constructor (the
`readAndSetLowRamDevice` no-op worked) and SoundTriggerMiddleware, then froze
at StartDockObserver:

```
This kernel does not have dock station support
PTHREADCREATE ... tid=51
A11-ABORT caller=7828309d
ABORTHOOK caller=78733c8c tls=11be4ef0 self=1
```

`DockObserver`'s constructor calls
`mObserver.startObserving(DOCK_UEVENT_MATCH)` (`android.os.UEventObserver`);
the uevent thread aborts on QNX (kobject uevent/netlink not supported).
`patch_callsite.py` nops the 3-unit `invoke-virtual` in
`DockObserver.<init>` (same instruction size, so verifier boundaries are
preserved).  `services.dockfix.jar` = audiofix5 (all prior patches plus the
GNSS and WebView no-ops) + that call-site nop.

`WiredAccessoryManager`'s `WiredAccessoryObserver.init()` has the same
`startObserving` call; `services.wirefix2.jar` no-ops
`WiredAccessoryManager.onSystemReady()` so neither the switch nor the extcon
observer initializes.  `zy431` tests dockfix; wirefix2 is the follow-up.

## zy432: BatteryService null mHealthInfo

`zy432` (wirefix2) cleared Connectivity, Nsd, NotificationManager,
DeviceMonitor, LocationManager, AudioService, SoundTriggerMiddleware,
DockObserver and WiredAccessoryManager (the UEventObserver fixes worked), then
died at StartJobScheduler:

```
************ Failure starting system services
java.lang.RuntimeException: Failed to create service
    com.android.server.job.JobSchedulerService: service constructor threw an exception
...
Caused by: java.lang.NullPointerException: Attempt to read from field
  'int android.hardware.health.V1_0.HealthInfo.batteryStatus' on a null object reference
  at com.android.server.BatteryService.isPoweredLocked(BatteryService.java:378)
  at com.android.server.BatteryService$LocalService.isPowered(...)
  at com.android.server.job.controllers.BatteryController$ChargingTracker.startTracking(...)
  at com.android.server.job.controllers.BatteryController.<init>(...)
  at com.android.server.job.JobSchedulerService.<init>(...)
```

Skipping health HAL init (`registerHealthCallback` -> return-void) leaves
`mHealthInfo` null.  `services.batteryfix.jar` (from audiofix6) patches these
to safe defaults, verifier-safe:

- `BatteryService.isPoweredLocked` -> false
- `shouldSendBatteryLowLocked` -> false
- `shouldShutdownLocked` -> false
- `shutdownIfNoPowerLocked` -> void
- `shutdownIfOverTempLocked` -> void
- `processValuesLocked` -> void
- `BatteryService$LocalService.getBatteryLevel` -> 0
- `getBatteryChargeCounter` -> 0
- `getBatteryFullCharge` -> 0

`zy433` tests it.

## zy433: VoiceInteractionManagerService hang

`zy433` (batteryfix) passed JobScheduler and TrustManager, then the Watchdog
killed the main thread at StartVoiceRecognitionManager, inside
`com.android.server.voiceinteraction.VoiceInteractionManagerService`'s
constructor.  The constructor creates a `DatabaseHelper` (another QNX SQLite
open that blocks like the recoverable-keystore one) before it ever reaches
the binder publish.

Fix: `patch_ctor_return.py` rewrites the constructor to `return-void`
immediately after the `SystemService.<init>(Context)` super call (the next
instruction is replaced by return-void+nop, preserving its size), and
`onStart`/`onBootPhase`/`onSwitchUser`/`onUserStarting`/`onUserUnlocking`
are no-ops; `isSupported`/`isUserSupported` return false.  The service is
non-essential for the boot phases.  `services.voicefix.jar` =
services.batteryfix.jar + those patches.  `zy434` tests it.

## zy434: GraphicsStatsService missing JNI

`zy434` (voicefix) passed JobScheduler, TrustManager, and
VoiceInteractionManagerService (the constructor/lifecycle bypass worked), then
died at AddGraphicsStatsService:

```
java.lang.UnsatisfiedLinkError: No implementation found for int
  android.graphics.GraphicsStatsService.nGetAshmemSize()
  at android.graphics.GraphicsStatsService.<init>(GraphicsStatsService.java:90)
  at com.android.server.SystemServer.startOtherServices(SystemServer.java:1868)
```

The probe now registers stubs for the graphics-stats natives in the zygote
block:

- `nGetAshmemSize` -> 4096
- `nCreateDump` -> 0
- `nAddToDump` (both overloads) -> no-op
- `nFinishDump` / `nFinishDumpInMemory` -> no-op
- `nSaveBuffer` -> no-op
- `nativeInit` / `nativeDestructor` -> no-op

`zy435` tests it.

## zy435: GC crash in the flat-stub page (child re-apply bug)

`zy435` (GraphicsStats stubs) crashed during the PMS scan, right after
`PackageManagerTiming: GC`:

```
0000000b pc=786b8130 lr=12b8295b ip=786b8101
SEGVTID tid=1 addr=a4
SAFE sig=11 pc=786b8130 ... lr=libart.so+001a395b
STK libart+1af839  (ConcurrentCopying::BindBitmaps)
STK libart+1a395b  (CardTable::ClearCardRange)
```

`CardTable::ClearCardRange` legitimately calls `ZeroAndReleasePages(start,len)`,
whose libart PLT veneer (`0x4fc1d0`) is patched to our stub at `0x786b8100`.
The stub page had been remapped by `install_artbase_zero_hooks()` during the
child's `reapply_code_patches()`: `map_near_libart()` uses `MAP_FIXED` at
`libartbase+0x600000`, and because the anonymous page was already inherited
from the zygote (and QNX fork preserves runtime code patches, as the
`ZRP: unexpected f1e2` / `MDNZ: unexpected f1e3` lines prove), the remap
zeroed the entry stubs at `+0x00`/`+0x40` that the still-patched libartbase
entry branches jump to, then only rewrote `+0x100`/`+0x140`.

Fix in `a11artprobe.c`:
- `install_artbase_zero_hooks()` now detects that the libartbase entry is
  already patched and **reuses the inherited stub page** instead of remapping
  it, refreshing all four flat stubs in place (`ZBASE: reused inherited stub
  page`).
- `ensure_flat_stubs()` re-verifies the four 24-byte stubs (first word
  `0x500fe92d` + hook literal) at every ZRP/MDNZ hook call and rewrites any
  that were clobbered (`STUBFIX: rewrote flat stub`).

`zy436` tests this.

## zy436-zy439: watchdog budget, missing MediaStore, missing statsd apex

`zy436` (voicefix) passed the GC/stub-page fix and the whole service tail up to
`StartDreamManager`, then the Watchdog killed the process:

```
Watchdog: main annotated stack trace:
    at DreamManagerService.onStart(DreamManagerService.java:138)
    at SystemServiceManager.startService(SystemServiceManager.java:178)
    at SystemServer.startOtherServices(SystemServer.java:1864)
*** WATCHDOG KILLING SYSTEM PROCESS: Blocked in handler on main thread (main)
```

The main thread was not deadlocked — it was simply executing the long service
tail (DreamManagerService's `publishBinderService` triggered ~3 s of
`IDreamManager$Stub.onTransact` verification).  On QNX `startOtherServices`
can take tens of minutes, far beyond the Watchdog's 60 s budget, so the kill is
unavoidable without changing the Watchdog.  `services.watchdogfix.jar` patches
`com.android.server.Watchdog.run()V` to return immediately (the monitor thread
exits; our SAFE dumps and the runner's wait window remain the safety net).

`zy437` then hit a flaky wild jump during the PMS scan:
`SAFE sig=11 pc=78aba068 ... addr=54`, pc outside every module (the gap
between `liba11compat.so @78a84000` and `libc.so @78c91000`) with `lr` in
`libandroid_runtime`.  The process hung in the SAFE handler.  This is a
non-deterministic native/JNI path, because zy436 passed the same region; it
was retried.

`zy438` (watchdogfix) exposed a real missing framework class:
`DiskStatsService.<init>` -> `DiskStatsLoggingService.schedule` ->
`JobScheduler.scheduleAsPackage` -> `JobStatus.<clinit>`:

```
java.lang.NoClassDefFoundError: Failed resolution of:
    Landroid/provider/MediaStore$Images$Media;
Caused by: java.lang.ClassNotFoundException: android.provider.MediaStore$Images$Media
```

The staged framework.jar is a reduced build and defines no
`android.provider.MediaStore` at all (sibling provider classes are present),
while jobscheduler's `JobStatus` references
`MediaStore.Images.Media.EXTERNAL_CONTENT_URI` and
`MediaStore.Video.Media.EXTERNAL_CONTENT_URI`.  `MediaStore.java` is a
minimal boot-classpath shim (compiled into `faketest.jar`) implementing every
MediaStore field/method referenced by framework.jar/services.jar
(`Images/Video/Audio.Media.EXTERNAL_CONTENT_URI`, `getContentUri`,
`Files.getContentUri`, `Images.Thumbnails.getKindSize`,
`MediaStore.getVolumeName`, `MediaStore.scanFile`, `MediaColumns`).  This is
needed before phase 550, where
`StorageManagerService.handleSystemReady()` schedules the fstrim idler job on
a handler thread (an uncaught `NoClassDefFoundError` there would kill
system_server).

Finally, `StartStatsCompanion` is unconditional in SystemServer but
`/apex/com.android.os.statsd` is not staged and
`com.android.server.stats.StatsCompanion$Lifecycle` is not in services.jar, so
`SystemServiceManager.startServiceFromJar` would throw a fatal
ClassNotFoundException.  `services.statsfix.jar` patches
`SystemServiceManager.startServiceFromJar(String,String)` to return null (the
WiFi apex services are feature-gated off, and their `startServiceFromJar`
calls ignore the return value).

`zy439` tests watchdogfix + statsfix + faketest_media.

## zy439: MediaSessionService and missing android.media.Session2Token

`zy439` cleared the whole service tail up to MediaSessionService (DiskStats,
DreamManager, GraphicsStats, JobScheduler, TrustManager, VoiceInteraction all
passed), then died fatally:

```
java.lang.RuntimeException: Failed to create service
    com.android.server.media.MediaSessionService: service constructor threw an exception
Caused by: java.lang.LinkageError: While checking class
    MediaSessionService$SessionManagerImpl method
    void ...notifySession2Created(android.media.Session2Token)
    signature against superclass android.media.session.ISessionManager$Stub:
    Failed to resolve arg 0 type android.media.Session2Token
Caused by: java.lang.ClassNotFoundException: android.media.Session2Token
```

Another reduced-framework-jar gap: `android.media.Session2Token` is absent,
but `framework.jar`'s `ISessionManager$Stub` and services.jar's
`MediaSessionService$SessionManagerImpl` (which overrides it) both name it.
`Session2Token.java` is a minimal Parcelable boot-classpath shim with the
members referenced from boot/APIs (`CREATOR`, `getType`, `getUid`,
`getPackageName`, `getServiceName`, `getSessionId`, `writeToParcel`), compiled
into `faketest.jar`.

A systematic scan (`scan_missing_types.py`) of the method signatures of every
service started during boot found no other missing types, so this should be
the last of the "missing framework type breaks class verification" class of
failures for the boot services.

`services.phasefix.jar` also patches `PersistentDataBlockService.onStart/
onBootPhase` (avoids the 10 s latch timeout) and
`StatsPullAtomService.onBootPhase` (skips the background statsd pullers).

`zy440` tests facsimile2 + phasefix.

## zy440: phase 500 reached; NotificationManager statsd puller NPE

`zy440` (MediaStore + Session2Token + phasefix) is the furthest run: it cleared
the whole service tail including DiskStatsService (MediaStore shim),
DreamManager, GraphicsStats, MediaSessionService (Session2Token shim),
JobScheduler, TrustManager, ShortcutService, LauncherApps, CrossProfileApps,
People, MediaProjection, Slice, CameraServiceProxy, StatsCompanion (skipped via
`startServiceFromJar`), StatsPullAtom, Mms, Clipboard, then executed phases 480
and 500:

```
SystemServiceManager: Starting phase 480
SystemServiceManager: Starting phase 500
```

It died inside phase 500 on NotificationManagerService:

```
RuntimeException: Failed to boot service
  com.android.server.notification.NotificationManagerService:
  onBootPhase threw an exception during phase 500
Caused by: NullPointerException: Attempt to invoke interface method
  'void android.os.IStatsManagerService.registerPullAtomCallback(...)'
  on a null object reference
  at android.app.StatsManager.setPullAtomCallback(StatsManager.java:510)
  at NotificationManagerService.registerNotificationPreferencesPullers(...:2306)
  at NotificationManagerService.onBootPhase(...:2450)
```

statsd is absent, so `IStatsManagerService` is null.
`services.phasefix3.jar` patches
`NotificationManagerService.registerNotificationPreferencesPullers()V` to
return-void (precise: only the statsd pullers are skipped).

Also non-fatal: `LockSettingsService.systemReady()` fails in
`migrateOldData()` because `/data/system/locksettings.db` does not exist and
the read-only open returns SQLite code 14 (same QNX SQLite read-only issue as
recoverablekeystore).  `services.phasefix4.jar` additionally no-ops
`LockSettingsService.migrateOldData()V` so the rest of `systemReady()`
(gatekeeper, weaver, device-provisioned observer, prefetch) runs.

`zy441` tests phasefix3.

## zy441/zy442: intermittent IBJ wild-jump; phasefix4

`zy441` (phasefix3) hit the same intermittent SAFE signature as zy437 during
the PMS scan:

```
SAFE sig=11 pc=78712068 lr=789cc8c1 (.../libandroid_runtime.so+000ba8c1)
```

The LR is the return address of the libandroid_runtime PLT call whose GOT
slot is `android::ibinderForJavaObject` (relocation at 0x11c8cc:
`_ZN7android20ibinderForJavaObjectEP7_JNIEnvP8_jobject`).  That is exactly
the function the probe's diagnostic IBJ trampoline hooks.  The hook is
logging-only (it replays the original prologue at entry+4), but it performs
several JNI calls (GetObjectClass/GetFieldID/GetLongField/DeleteLocalRef)
on every Parcel.writeStrongBinder and even dumps /proc/self/as memory on the
first hit.  Since it cannot fix anything and the crash is intermittent
(zy436/zy438/zy439/zy440 passed the same point), the `install_ibinder_probe()`
call is now disabled; the pthread interposition immediately above it stays.

`services.phasefix4.jar` additionally no-ops `LockSettingsService.migrateOldData()`
so the rest of `LockSettingsService.systemReady()` (gatekeeper, weaver,
device-provisioned observer, prefetch) runs despite the QNX SQLite read-only
open failure for `/data/system/locksettings.db`.

A `services.pmsfix4.jar` contingency (phasefix4 + `PackageManagerService.systemReady`
-> void) is built in case the uncaught PMS systemReady call fails.

`zy442` tests IBJ-disabled + phasefix4.

## zy443: phase 500 passes; PMS systemReady bad_alloc in permission restore

`zy443` (IBJ disabled + phasefix4) is the best run yet.  It passed the whole
service tail, phases 480 and 500 (189 `OnBootPhase_500` handlers), started
PermissionPolicyService, and entered the uncaught
`PackageManagerService.systemReady()`:

```
PackageManager: Permission ownership changed. Updating all permissions.
...
CXATHROW obj=... type=St9bad_alloc
terminating with uncaught exception of type St9bad_alloc: std::bad_alloc
std::__libcpp_tls_set failure in __cxa_get_globals()
```

The message is from `PermissionManagerService.updatePermissions()`: because the
permission source package changed, it takes the `UPDATE_PERMISSIONS_ALL` path
and calls `restorePermissionState()` for every package, which exhausts native
memory (libc++ `new` -> `std::bad_alloc`, and the C++ exception then fails in
`__cxa_get_globals()` under our TLS shim).

Fix: `services.phasefix7.jar` patches the implementation entry
`PermissionManagerService$PermissionManagerServiceInternalImpl.updateAllPermissions(
String,boolean)` to return-void.  That skips only the boot-time all-package
permission restore; per-package permission updates used on install/update stay
intact.  This also removes the need for the `LockSettingsStorage.readKeyValue`
patch in most paths, but phasefix6 keeps it.

Also confirmed: the fake display now reports `sw360dp w640dp h288dp 320dpi`
(the density-scale fix), and the WindowManager "BOOT FAILURE making Window
Manager Service ready" is non-fatal (wrapped).

`zy444` tests phasefix7.  `services.pmsfix7.jar` (phasefix7 +
`PackageManagerService.systemReady` -> void) is the contingency if the
permission patch is not enough.

`zy444` (phasefix7) confirmed that: it reached `MakePackageManagerServiceReady`
again but the remaining PMS `systemReady` work still ended in repeated
`std::bad_alloc` after ~5 minutes of CPU-bound work (no new PackageManager
logs between the marker and the abort; the main thread was RUNNING).
`services.pmsfix7.jar` therefore skips `PackageManagerService.systemReady()`
entirely; `zy445` tests it.  The trade-off is that boot-time installer,
storage-policy, user/app reconcile and module-info setup are skipped; if a
later phase depends on them we will see the specific failure and can
reintroduce the individual steps.

## zy445: phase 520 reached; WiFi display adapter fatal

`zy445` (pmsfix7 + MediaStore/Session2Token) went further than any run: it
completed phase 500 (all handlers), then **phase 520** (244 OnBootPhase
lines), with the fake display reporting `sw360dp w640dp h288dp 320dpi`.
It died on the `android.display` thread:

```
*** FATAL EXCEPTION IN SYSTEM PROCESS: android.display
java.lang.RuntimeException: WiFi display was requested, but there is no
    WiFi Direct feature
  at com.android.server.display.WifiDisplayAdapter.<init>(WifiDisplayAdapter.java:101)
  at com.android.server.display.DisplayManagerService.registerWifiDisplayAdapterLocked(
      DisplayManagerService.java:919)
  at ...registerAdditionalDisplayAdapters(DisplayManagerService.java:905)
```

Despite the `config_enableWifiDisplay` resource check, the feature flag path
still constructs `WifiDisplayAdapter`, which requires WiFi Direct.
`services.dispfix1.jar` patches
`DisplayManagerService.registerWifiDisplayAdapterLocked()V` to return-void
(WiFi display adapter is non-essential for boot).  `zy446` tests it.

## zy446: phase 550 reached; ThermalManagerService null IThermal

`zy446` (dispfix1) is the furthest run so far: it completed phase 500, the
PMS `systemReady` skip, DisplayManager systemReady, **phase 520** and then
entered **phase 550** via `ActivityManagerService.systemReady()`'s callback
alone.  It died in the phase-550 handler:

```
RuntimeException: Failed to boot service com.android.server.power.ThermalManagerService:
  onBootPhase threw an exception during phase 550
Caused by: NullPointerException: Attempt to invoke interface method
  'boolean android.hardware.thermal.V2_0.IThermal.linkToDeath(...)'
  on a null object reference
  at ThermalManagerService$ThermalHal20Wrapper.connectToHal(ThermalManagerService.java:1049)
  at ThermalManagerService.onActivityManagerReady(ThermalManagerService.java:142)
  at ThermalManagerService.onBootPhase(...)
```

The HIDL thermal service is absent and `connectToHal()` does not null-check.
`services.thermfix1.jar` patches `ThermalManagerService.onBootPhase(I)V` to
return-void (thermal monitoring is non-essential for boot).  `zy447` tests it.

## zy447: phase 550 passes Thermal; SoundPool load kills SfxWorker

`zy447` (thermfix1) is the first run to execute the phase-550 handlers past
`ThermalManagerService`.  It cleared the entire phase-550 loop through
`CrossProfileAppsService`, including AudioService, SoundTrigger, DockObserver,
AdbService, Twilight, ColorDisplay, JobScheduler, TrustManager, RoleManager,
VoiceInteraction, GestureLauncher, SensorNotification, EmergencyAffordance,
DreamManager, BlobStore, Restrictions, MediaSession, Biometric, Auth,
ShortcutService and LauncherApps.  The process was then killed by an uncaught
exception on the audio sound-effects worker thread:

```
*** FATAL EXCEPTION IN SYSTEM PROCESS: AS.SfxWorker
java.lang.UnsatisfiedLinkError: Library cannot be found
  at java.lang.System.loadLibrary(System.java:1664)
  at android.media.SoundPool.<clinit>(SoundPool.java:109)
  at android.media.SoundPool$Builder.build(SoundPool.java:603)
  at com.android.server.audio.SoundEffectsHelper.onLoadSoundEffects(SoundEffectsHelper.java:178)
  ...
  at com.android.server.audio.SoundEffectsHelper$SfxWorker.run(SoundEffectsHelper.java:424)
```

The staged image has no `libsoundpool`-backing library, so
`AudioService.onSystemReady()` -> `scheduleLoadSoundEffects()` posts
`MSG_LOAD_SOUND_EFFECTS`, and the worker's `SoundPool` static initializer
throws `UnsatisfiedLinkError`, which kills system_server.  A thread-level
uncaught exception is fatal even though the main thread is healthy.

`services.audiofix2.jar` patches, on top of the thermfix1 chain:
- `AudioService.scheduleLoadSoundEffects()V` -> return-void (no boot-time post)
- `AudioService.loadSoundEffects()Z` -> return false (any later caller)

It also carries three pre-emptive no-ops for non-essential handlers that were
next in the phase-550/600 sequence:
- `StorageManagerService.handleSystemReady()V` -> void (fstrim/zram settings
  observers on the storage handler thread; user storage prep is separate)
- `SnoozeHelper.scheduleRepostsForPersistedNotifications(J)V` -> void
- `GestureLauncherService.onBootPhase(I)V` -> void

`zy448` tests audiofix2.

## zy448/zy449: /dev/socket/zygote was never actually redirected

`zy447`'s log explained the `SecondaryZygotePreload` failure that would have
become fatal at phase 600 (the `WebViewFactoryPreparation` future is awaited on
the main thread just before phase 600):

```
SystemServer: SecondaryZygotePreload
CONNECTANY fd=73 fam=0 path=/dev/socket/zygote
android.os.ZygoteStartFailedEx: Error connecting to zygote
Caused by: java.io.IOException: No such file or directory
  at android.net.LocalSocketImpl.connectLocal(Native Method)
```

`fam=0` is the clue: Android's libcore builds a *Linux-layout* `sockaddr_un`
(2-byte `AF_UNIX` at offset 0) and passes it to `connect()`, but our compat is
compiled against QNX headers, whose `struct sockaddr_un` has a `sun_len` byte
first and the family at offset 1.  `un->sun_family` therefore read 0, the
`!= AF_UNIX` check rejected the address, and `/dev/socket/zygote` went to the
real (nonexistent) QNX path.  The `/dev/socket/` redirect added earlier was
dead code.

Fixes in `a11compat.c`:
- accept `AF_UNIX` from either layout (byte 0 == 1 or `sun_family == 1`);
- only redirect `/dev/socket/<name>` when the staged socket actually exists
  (leaves QNX's own devfs sockets alone);
- fill `sun_len` on the translated QNX sockaddr used for `connect`/`bind`.

`services.zygfix1.jar` additionally no-ops
`SystemServer.lambda$startOtherServices$1()V`, the SecondaryZygotePreload
runnable, so a preload failure can never propagate through
`ConcurrentUtils.waitForFutureNoInterrupt(webviewPrep, ...)` at phase 600
(WebView itself is not present).

`zy449` tests the new compat + zygfix1.

## zy449/zy450: preload lambda skipped; PermissionController grant deferred

`zy449` (zygfix1) booted with no `SecondaryZygotePreload` connect attempt at
all — the no-op lambda returns before `ZygoteProcess.preloadDefault`, so the
phase-600 `webviewPrep` wait cannot fail.  (This also means zy449 did not
exercise the new `/dev/socket/zygote` redirect; app spawning will.)

The next likely blocker is `PermissionPolicyService.grantOrUpgradeDefaultRuntimePermissionsIfNeeded(int)`,
reached via `SystemServiceManager.startUser()` after phase 600:
`isPermissionUpgradeNeeded()` defaults to true (`RuntimePermissionPersistence`
returns true until a matching permission-controller fingerprint is persisted),
so the service binds `com.android.permissioncontroller` and blocks the main
thread on `future.get()` until the app responds.  Cross-process binder is not
available in this bring-up (system_server runs on the local fake service
manager), so the bind can never complete.  `services.ppskip1.jar` patches
`grantOrUpgradeDefaultRuntimePermissionsIfNeeded(int)` to return-void; the rest
of `onStartUser()` (mark started, synchronize permission/appop state,
onInitialized callback) still runs.  Default runtime permissions for user apps
are deferred until the app/binder pipeline exists.

`zy450` tests ppskip1.

## zy450: phase 550 reached; QNX thread limit breaks SyncManager

`zy450` (ppskip1 + the fixed sockaddr redirect) passed phase 500/520 and entered
phase 550, then died during the phase-550 loop:

```
java.lang.OutOfMemoryError: pthread_create (1040KB stack) failed:
    Resource temporarily unavailable
  at java.lang.Thread.nativeCreate(Thread.java)
  at java.lang.Thread.start(Thread.java:887)
  at com.android.server.content.SyncManager.<init>(SyncManager.java:618)
  at com.android.server.content.ContentService.getSyncManager(ContentService.java:197)
  at com.android.server.content.ContentService.onBootPhase(ContentService.java:322)
  at com.android.server.content.ContentService$Lifecycle.onBootPhase(...)
  at com.android.server.SystemServiceManager.startBootPhase(SystemServiceManager.java:208)
```

The ART heap was not exhausted (no Java OOM); QNX refused to create one more
1 MB-stack thread.  QNX has a per-process thread limit (`RLIMIT_NTHR`,
`sys/resource.h`), separate from `ulimit -a`'s process limit, and system_server
had accumulated ~100 service threads by phase 550.

Fixes:
- `services.contentfix1.jar` patches `ContentService.onBootPhase(I)V` to
  return-void, so the SyncManager thread is not created during the boot phase
  (it is created lazily if content sync is ever used).
- `a11artprobe` now calls `raise_process_limits()` at startup, raising
  `RLIMIT_NTHR`, `RLIMIT_NPROC` and `RLIMIT_NOFILE` soft limits to their hard
  limits before any Android code can start threads.
- `/data/system/dropbox` and `/data/system/sync` are created on the staged
  root so the near-constant WTF/DropBox churn no longer fails to open its
  directory.

`zy452` tests the new probe + contentfix1.

## zy452: phase 550 passes; phase 600 dies on ActivityRecognitionHardware JNI

`zy452` (RLIMIT_NTHR raised + contentfix1) is the first run to complete phase
550 (all handlers, including PermissionPolicyService, NotificationManager and
StorageManagerService) and then enter phase 600.  It also passed SystemUI
start (SystemUI absent; caught), network-management/network-policy/IPsec/
network-stats/connectivity `systemReady()` calls, and `waitForAppDataPrepared`
(our no-op).  It died in the phase-600 loop at LocationManagerService:

```
java.lang.UnsatisfiedLinkError: No implementation found for void
    android.hardware.location.ActivityRecognitionHardware.nativeClassInit()
  at android.hardware.location.ActivityRecognitionHardware.<clinit>
  at com.android.server.location.HardwareActivityRecognitionProxy.<init>
  at com.android.server.location.HardwareActivityRecognitionProxy.createAndRegister
  at com.android.server.location.LocationManagerService.initializeProvidersLocked(LocationManagerService.java:582)
  at com.android.server.location.LocationManagerService.onSystemThirdPartyAppsCanStart(LocationManagerService.java:382)
  at com.android.server.location.LocationManagerService$Lifecycle.onBootPhase(LocationManagerService.java:167)
  at com.android.server.SystemServiceManager.startBootPhase(SystemServiceManager.java:208)
```

This is an `Error`, not an `Exception`, so `SystemServiceManager`'s per-service
try/catch does not contain it and the whole system_server exits.  The missing
JNI is in the ActivityRecognition native library, which this image does not
ship.  Location providers are not needed to finish boot.

`services.locfix1.jar` patches
`LocationManagerService.onSystemThirdPartyAppsCanStart()V` to return-void
(skipping `initializeProvidersLocked()`; `initializeGnss()` was already a
no-op).  `zy453` tests it.

## zy453: phase 600 passes LocationManager; TrustManager KeyStore NPE

`zy453` (locfix1) completed phase 550 and reached phase 600.  It passed the
LocationManager handler (the previous blocker) and most of the phase-600 loop,
then died at TrustManagerService:

```
RuntimeException: Failed to boot service com.android.server.trust.TrustManagerService:
  onBootPhase threw an exception during phase 600
Caused by: NullPointerException: Attempt to invoke interface method
  'int android.security.keystore.IKeystoreService.onKeyguardVisibilityChanged(boolean, int)'
  on a null object reference
  at android.security.KeyStore.onUserLockedStateChanged(KeyStore.java:1073)
  at com.android.server.trust.TrustManagerService.setDeviceLockedForUser(TrustManagerService.java:699)
  at com.android.server.trust.TrustManagerService.refreshDeviceLockedForUser(TrustManagerService.java:686)
  at com.android.server.trust.TrustManagerService.onBootPhase(TrustManagerService.java:217)
```

The keystore binder service is not present, so `KeyStore.mKeyStoreService` is
null.  Trust-agent boot state is not needed to finish boot; trust agents and
keyguard cannot function in this bring-up anyway.

`services.trustfix1.jar` patches `TrustManagerService.onBootPhase(I)V` to
return-void (it skips the phase-500 package-monitor/strong-auth registration,
the phase-600 agent refresh, and the phase-1000 factory-agent setup).  The
binder service and its per-user methods remain available for later app use,
so a caller that reaches `refreshDeviceLockedForUser` outside the boot phase
could still hit the null keystore; that is a separate, later concern.

`zy454` tests trustfix1.

## zy454: phase 600 TrustManager fixed; BlobStore statsd puller NPE

`zy454` (trustfix1) passed the phase-600 TrustManager handler and continued
through the phase-600 loop.  It then died in BlobStoreManagerService:

```
RuntimeException: Failed to boot service com.android.server.blob.BlobStoreManagerService:
  onBootPhase threw an exception during phase 600
Caused by: NullPointerException: Attempt to invoke interface method
  'void android.os.IStatsManagerService.registerPullAtomCallback(int, long, long, int[], android.os.IPullAtomCallback)'
  on a null object reference
  at android.app.StatsManager.setPullAtomCallback(StatsManager.java:510)
  at com.android.server.blob.BlobStoreManagerService.registerBlobStorePuller(BlobStoreManagerService.java:1865)
  at com.android.server.blob.BlobStoreManagerService.onBootPhase(BlobStoreManagerService.java:223)
```

Same missing-statsd issue as NotificationManagerService earlier:
`registerBlobStorePuller` calls `StatsManager` with no statsd service.
`services.blobfix1.jar` patches `BlobStoreManagerService.registerBlobStorePuller()V`
to return-void; the rest of BlobStore's boot phases run.

`zy455` tests blobfix1.

## zy455: phase 600 completes; zygote redirect works; RoleManagerSp app spawn asserts

`zy455` (blobfix1) is the first run to complete all of phase 600 and enter the
post-phase-600 callback.  Key results:

- `CONNECTMAP /accounts/devuser/a11art/zygote.sock rc=0 errno=0` — the
  Linux-layout `sockaddr_un` fix works, and Android's zygote client now
  reaches the staged listening socket.
- Tethering start failed ("Could not resolve the networking module") but was
  caught by the existing try/catch; NetworkStack start also fails without
  killing the process.
- AMS proceeded to `Calling onStartUser 0` and dispatched `ssm.onStartUser`
  for ~68 services, through RoleManagerService.
- The log then ends with
  `A11-ASSERT OpenGLRenderer: src == nullptr && gDefaultTypeface == nullptr`,
  and the system_server child is gone while the zygote parent remains (the
  staged socket still accepts connections).  The assert handler exits the
  calling process (134); the last dispatch was RoleManagerService.onStartUser,
  which calls `maybeGrantDefaultRolesSync()` and waits up to 30 s on a future
  that needs the PermissionController app (app spawn / Typeface), so this is
  almost certainly an app-child/role-controller path rather than a missing
  system service.

To get boot past user start without spawning apps (and without blocking on
the role-controller future), `services.userfix1.jar` patches:
- `RoleManagerService.onStartUser(I)V` -> void (default-role grants deferred;
  the role service itself remains available),
- `ActivityManagerService.startPersistentApps(I)V` -> void,
- `ActivityTaskManagerService$LocalService.showSystemReadyErrorDialogsIfNeeded()V`
  -> void.

`zy456` tests userfix1.

## zy456: GC stub page clobbered by our own near-page allocator

`zy456` (userfix1) died during the PMS GC with the same signature as zy435:

```
SAFE sig=11 pc=7870f168 ... lr=libart.so+001a395b
  (CardTable::ClearCardRange -> ZeroAndReleasePages)
ZRP installed entry=7812cda0 stub=7870f000
PLTFIX vaddr=4fc1d0 target=7870f101
```

The stub page started at `7870f000`, and the faulting PC `7870f168` was inside
that page but past our 0x18-byte ZRP/MDNZ stubs.  Root cause: `map_near_libart()`
only checked the `/proc/self/maps` snapshot taken *before* any near pages were
allocated, and QNX anonymous `MAP_FIXED` pages are not necessarily listed in
that snapshot.  Every installer (`install_setupclass_probe`,
`install_artbase_zero_hooks`, sentinel/fault patches, ...) therefore picked the
same `base+0x600000` and `MAP_FIXED`ed a fresh page over the ZRP/MDNZ stubs.

Fix in `a11artprobe.c`:
- a static `g_near_pages[]` registry records every page `map_near_libart()`
  allocates; candidates overlapping a recorded page are skipped (the registry
  is inherited across fork, so children also leave the parent's stub page
  alone);
- `ensure_flat_stubs()` runs once at the end of `reapply_code_patches()` so any
  still-clobbered stub is rewritten after all installers finish.

`zy457` tests the fixed probe with userfix1.

## zy457: GC-stub fix holds; user-start ConnectivityService keystore NPE

`zy457` (near-page registry + userfix1) cleared the PMS GC that killed zy456,
completed phases 550 and 600, reached `startHomeOnAllDisplays`, and dispatched
`Calling onStartUser 0`.  It then died on the connectivity service thread:

```
*** FATAL EXCEPTION IN SYSTEM PROCESS: ConnectivityServiceThread
java.lang.RuntimeException: Error receiving broadcast
  Intent { act=android.intent.action.USER_STARTED ... }
  in com.android.server.ConnectivityService$5
Caused by: java.lang.NullPointerException: Attempt to invoke interface method
  'int android.security.keystore.IKeystoreService.exist(java.lang.String, int)'
  on a null object reference
  at android.security.KeyStore.contains(KeyStore.java:292)
  at android.security.KeyStore.contains(KeyStore.java:300)
  at com.android.server.net.LockdownVpnTracker.isEnabled(LockdownVpnTracker.java:85)
  at com.android.server.ConnectivityService.onUserStart(ConnectivityService.java:5311)
  at com.android.server.ConnectivityService$5.onReceive(ConnectivityService.java:5431)
```

The keystore service is absent.  Lockdown VPN is not used in this bring-up.
`services.connectfix1.jar` patches `LockdownVpnTracker.isEnabled()Z` to return
false, so the USER_STARTED receiver no longer touches the keystore.  The rest
of `ConnectivityService.onUserStart` (creating the per-user Vpn object) runs.

`zy458` tests connectfix1.

## zy458: user start reached; app-side Typeface assert takes system_server down

`zy458` (connectfix1) cleared the ConnectivityService keystore NPE and reached
the end of AMS startup:

```
SystemServerTiming: startPersistentApps
SystemServerTiming: startHomeOnAllDisplays
No home screen found for Intent { act=MAIN cat=[HOME] flg=0x100 }
Calling onStartUser 0
```

An app process was still started (a manifest receiver / NetworkStack bind even
with `startPersistentApps` skipped), and it hit the hwui fallback assert:

```
A11-ASSERT OpenGLRenderer: src == nullptr && gDefaultTypeface == nullptr
```

Our compat's `__android_log_assert` interposer called `_exit(134)` in the
asserting process; the app crash report then came back through the fake binder
to AMS, whose crash handler killed system_server (the "Sending signal. PID:
... SIG: 9" line seen in zy457).  With the app-spawn machinery not yet
functional, an app-side assert must not be able to take system_server down.

Fixes:
- `a11compat.c` now logs the asserting `pid` and treats the
  `OpenGLRenderer`/`gDefaultTypeface` assert as a soft warning (returns
  instead of `_exit(134)`); all other asserts remain fatal.
- `services.crashfix1.jar` patches
  `ActivityManagerService.handleApplicationCrashInner(String, ProcessRecord,
  String, ApplicationErrorReport$CrashInfo)V` to return-void, so a crash
  report arriving through the fake binder cannot kill the system process.

`zy459` tests crashfix1 + the soft assert.

## zy459: phase 600/user start reached; lazy SyncManager thread still OOMs

`zy459` (crashfix1 + soft OpenGLRenderer assert) reached phase 600 and
`Calling onStartUser 0`, then system_server died on the main thread:

```
java.lang.OutOfMemoryError: pthread_create (1040KB stack) failed:
    Resource temporarily unavailable
  at java.lang.Thread.nativeCreate(Thread.java)
  at com.android.server.content.SyncManager.<init>(SyncManager.java:618)
  at com.android.server.content.ContentService.getSyncManager(ContentService.java:197)
  at com.android.server.content.ContentService.notifyChange(ContentService.java:469)
  at android.content.ContentResolver.notifyChange(ContentResolver.java:2828)
  at com.android.providers.settings.SettingsProvider$SettingsRegistry$MyHandler.handleMessage(SettingsProvider.java:3538)
```

Skipping `ContentService.onBootPhase` only deferred SyncManager: SettingsProvider
notifications later call `ContentService.notifyChange`, which lazily creates
SyncManager and its thread on the main thread.  That extra thread still hits
the QNX thread limit (the process is ~60 threads at this point), and the OOM
then takes the system down (the libhwui SIGSEGV in the same log is secondary).

`services.syncfix1.jar` patches
`ContentService.getSyncManager()Lcom/android/server/content/SyncManager;` to
return null.  `notifyChange` and the other boot-relevant callers null-check it
(the method already had a SQLite-failure path that returned null); content-sync
functionality is deferred.

`zy460` tests syncfix1.

## zy460: user start reached; Minikin SIGBUS because the staged root had no fonts

`zy460` (syncfix1) cleared the lazy-SyncManager OOM and reached phase 600,
`Calling onStartUser 0`, `startPersistentApps`, `startHomeOnAllDisplays`
(no home screen), then a process hit the soft hwui assert and SIGBUSed in
`MinikinUtils::doLayout`:

```
A11-ASSERT OpenGLRenderer: src == nullptr && gDefaultTypeface == nullptr
 | pid=135139476 (soft)
Process 135139476 (a11artprobe) terminated SIGBUS code=1 fltno=5
 ip=.../libhwui_r.so@MinikinUtils::doLayout...+0x57
```

The Android root (`/accounts/devuser/a11art/root`, mounted as `/system`) had
**no `fonts/` directory and no `etc/fonts.xml`**, so `Typeface` had no default
font and hwui dereferenced the null fallback.  The A11 image does contain
them:

```
system/fonts/*.ttf   (257 files, ~77 MB)
system/etc/fonts.xml
```

I extracted those from `F:\a11\system.img` with 7-Zip and staged them into
`/accounts/devuser/a11art/root/fonts` + `root/etc/fonts.xml` (59 MB zip,
forward-slash entries).  `Roboto-Regular.ttf` and `fonts.xml` verified present
on the device.  `zy461` tests boot with fonts staged.

## zy461/zy462: fonts alone do not initialize the hwui default Typeface

`zy461` (fonts staged + syncfix1) still hit the same user-start failure:

```
A11-ASSERT OpenGLRenderer: src == nullptr && gDefaultTypeface == nullptr
SAFE sig=11 pc=.../libhwui_r.so+0011c938
  lr=.../libhwui_r.so+0011c8cf  (MinikinUtils::doLayout)
```

The 257 fonts and `fonts.xml` are present in the Android root; the crash is not
a missing-file error but a lazily-uninitialized hwui default.  Nothing in
system_server had created a `Typeface` before the first text layout, so
`gDefaultTypeface` was still null and hwui's assert path SIGSEGVs.

`a11artprobe` now calls `force_typeface_init(env)` in both forked-child paths
(`zyg_postforkchild` for app children, `zyg_child_post_fork` for the
system_server child).  It performs:

```
FindClass("android/graphics/Typeface")
GetStaticFieldID(..., "DEFAULT", "Landroid/graphics/Typeface;")
GetStaticObjectField(...)
```

which forces the Java Typeface class and its native default to initialize
before any service lays out text; exceptions are logged and cleared.

`zy462` tests it.

## zy462: Typeface init was attempted before graphics JNI registration

`zy462` logged the forced Typeface initialization too early:

```
No implementation found for long android.graphics.Typeface.nativeGetReleaseFunc()
Landroid/graphics/Typeface; failed initialization:
  java.lang.UnsatisfiedLinkError: No implementation found for ...
  at android.graphics.Typeface.<clinit>(Typeface.java:78)
TYPEFACE: no DEFAULT field
```

The call was in `zyg_postforkchild`, which runs inside
`ZygoteHooks.nativePostForkChild` **before** the CHILDREG block registers
`register_android_graphics_classes`.  `Typeface.<clinit>` therefore threw, and
the class stayed erroneous, so the later call could not recover.

Fix: remove the early call; keep the single `force_typeface_init(env)` at the
end of `zyg_child_post_fork`, after the CHILDREG loop has registered the
graphics JNI entry points.  `zy463` tests it.

## zy463: Typeface init hangs in FreeType's setjmp/longjmp

`zy463` no longer had the early-Typeface error, but the system_server fork hung
after the CHILDREG block, before any SystemServer timing log:

```
WS1UNIMPL lr=7964df38 /accounts/devuser/a11art/androidlibs/libft2.so+6af38
```

`libft2.so` (FreeType) imports `setjmp@LIBC` and `longjmp@LIBC` for its error
unwinding (GOT slots 0x8bfbc/0x8bdf4).  The WS1 libc shim has no implementation
for either, so the resolver lands on the unimplemented-symbol spin stub and
font loading never returns.

`a11compat.c` now implements `a11_setjmp`/`a11_longjmp` in ARM assembly:
they save r4-r11, SP and LR in the caller's (bionic-sized) jmp_buf and restore
them on longjmp (libft2 is softfp, so no VFP state is needed).
`a11artprobe`'s `patch_ws1_slots` now binds the `setjmp`, `longjmp`,
`sigsetjmp` and `siglongjmp` slots to those implementations.

`zy464` tests it.

## zy464: Typeface fixed; QNX data/address-space exhaustion at user start

`zy464` (setjmp/longjmp + post-registration Typeface init) verified the fix:

```
TYPEFACE: DEFAULT -> 1
```

It completed phase 600 and reached `Calling onStartUser 0`, `startPersistentApps`
and `startHomeOnAllDisplays` (no home).  It then hit QNX resource exhaustion:

```
PTHREADCREATE rc=11
java.lang.OutOfMemoryError: pthread_create (1040KB stack) failed:
  Resource temporarily unavailable
  at ... SharedPreferencesImpl.startLoadFromDisk
  at ... ConnectivityModuleConnector.startModuleService
...
java.lang.OutOfMemoryError ... NetworkTimeUpdateService.systemRunning
*** FATAL EXCEPTION IN SYSTEM PROCESS: PowerManagerService
Caused by: android.database.CursorWindowAllocationException:
  Could not allocate CursorWindow ... of size 2097152 due to error -2
  at ... LineageSettingsProvider.lookupSingleValue
  at ... PowerManagerService.updateSettingsLocked
```

The Java heap is already small (`A11_EXTRA=-Xint;-Xmx64m`), so this is the QNX
per-process data/address-space limit, not Java heap.  `raise_process_limits()`
previously raised only NTHR/NPROC/NOFILE; it now also raises
`RLIMIT_DATA`, `RLIMIT_AS` and `RLIMIT_FREEMEM` to their hard limits in the
probe before any Android threads/mappings are created.

`zy465` tests it.

## zy465: thread OOM fixed; PowerManager CursorWindow fatal

`zy465` (raised DATA/AS/FREEMEM limits) cleared the `pthread_create` OOMs and
again reached phase 600, `Calling onStartUser 0`, `startPersistentApps` and
`startHomeOnAllDisplays` (no home).  It then died on the PowerManager service
thread:

```
*** FATAL EXCEPTION IN SYSTEM PROCESS: PowerManagerService
RuntimeException: Error receiving broadcast Intent { act=USER_SWITCHED } in
  PowerManagerService$UserSwitchedReceiver
Caused by: CursorWindowAllocationException: Could not allocate CursorWindow
  '.../org.lineageos.lineagesettings/databases/lineagesettings.db' of size
  2097152 due to error -2
  at ... LineageSettingsProvider.lookupSingleValue
  at ... PowerManagerService.updateSettingsLocked(PowerManagerService.java:1372)
  at ... PowerManagerService$UserSwitchedReceiver.onReceive
```

The 2 MB CursorWindow mmap still fails under QNX even with the raised limits,
and PowerManager's settings refresh is not needed to finish boot.
`services.powerfix1.jar` patches
`PowerManagerService.updateSettingsLocked()V` to return-void; the receiver then
proceeds to `updatePowerStateLocked` with defaults.

`zy466` tests powerfix1.

## zy466: phase 600 + user start; native bad_alloc/terminate stall

`zy466` (powerfix1) cleared the PowerManager CursorWindow fatal and completed
phase 600, `Calling onStartUser 0`, `startPersistentApps` and
`startHomeOnAllDisplays` (no home).  The log then stalled after a native

```
CXATHROW ... type=St9bad_alloc
terminating with uncaught exception of type St9bad_alloc: std::bad_alloc
```

and the system_server process remained alive but unresponsive.  Two problems
were addressed:

- `a11_abort` called `abort()` from inside the interposed `abort`, which can
  recurse/spin instead of terminating.  `a11_abort`, and the `__cxa_throw`/
  `__cxa_rethrow`/`__cxa_pure_virtual` fallbacks now `_exit(134)` directly.
- every Android thread requested a 1 MB stack; with ~60 service threads this
  is a large part of the QNX 32-bit data/address space (also implicated in the
  2 MB CursorWindow mmap failures).  `a11_pthread_attr_setstacksize` now caps
  stacks at 512 KB.

`zy467` tests both changes.

## zy468: 512 KB stacks fix the bad_alloc/TLS stall; user start survives

`zy468` (the create path now honoring `A11_THREAD_STACK = 512 KB`) is the first
run to reach and *stay past* user start:

- phases 500/520/550/600 all completed;
- `CONNECTMAP /accounts/devuser/a11art/zygote.sock rc=0`;
- `Calling onStartUser 0` dispatched through the service list;
- `startPersistentApps` and `startHomeOnAllDisplays` ran (`No home screen
  found`, expected without Launcher/SystemUI);
- no `std::bad_alloc`/`std::__libcpp_tls_set` stall on the system_server
  thread, no `A11-ABORT`, no SIGSEGV/SIGBUS, and the system_server child
  (`pidin ar`: two `a11artprobe` processes) remained alive.

The recurring `std::bad_alloc` / "terminating" lines later in the log come from
*app children* (Tethering/NetworkStack bindings, shared stderr), not from
system_server: the app-child boot.art pipeline still fails, while system_server
keeps running.

The remaining boot milestone is phase 1000 (`PHASE_BOOT_COMPLETED`).  On a
normal device it is reached from `ActivityManagerService.finishBooting()` after
home launches and reports idle.  With no home activity, `finishBooting()` is
never called and also refuses to proceed until `mBootAnimationComplete` is set
by `WindowManagerService.performEnableScreen()`.

`a11artprobe` now starts a `BOOTWATCH` helper thread in the system_server
child.  It waits for RuntimeInit's system-server class loader, resolves
`LocalServices.getService(ActivityManagerInternal.class)`, polls
`isBooting()`, then calls `IActivityManager.bootAnimationComplete()` followed
by `ActivityManagerInternal.finishBooting()` to drive phase 1000 without a UI.

`zy469` tests the boot watcher.

## zy469/zy470: watcher works; finishBooting blocks on the zygote socket

`zy469` crashed immediately after starting the watcher thread:

```
BOOTWATCH: thread started
SAFE sig=11 pc=12b83712 tls=00000000 ... libart.so+0029b712
  lr=a11artprobe+00006f4b
```

The watcher used a raw QNX `pthread_create`, so the new thread had no bionic
TLS block (`tls=0`) and ART's `AttachCurrentThread` crashed.  Fixed by creating
the watcher through `a11_pthread_create` (which installs the TLS block in
`a11_thread_entry`).

`zy470` then booted to user start and the watcher fired:

```
BOOTWATCH: booting -> finish
BOOTWATCH: bootAnimationComplete ok
ActivityManagerTiming: FinishBooting
```

but phase 1000 never started.  `finishBooting()` first calls
`ZYGOTE_PROCESS.bootCompleted()`, which writes `--boot-completed` to the
zygote and blocks reading the reply int.  The zygote server is single-threaded
and was busy with the Tethering app-spawn request, so the reply never arrives.

Fix: after `bootAnimationComplete()`, dispatch the phase directly instead of
calling `finishBooting()`:

```
SystemServiceManager ssm =
    LocalServices.getService(SystemServiceManager.class)   (registered in SystemServer)
int phase = ssm.mCurrentPhase
if (phase < 1000)
    ssm.startBootPhase(new TimingsTraceAndSlog("ActivityManagerTiming", 64), 1000)
SystemProperties.set("sys.boot_completed", "1")
SystemProperties.set("dev.bootcomplete", "1")
```

The watcher resolves the services classes through the system-server class
loader (installed by RuntimeInit) and logs the observed `mCurrentPhase`.

`zy471` tests the direct phase-1000 dispatch.  SystemUI and TrebuchetQuickStep
(APK + odex/vdex from the same A11 image, plus their permission XMLs) have
also been staged into `root/system_ext/` and `root/etc/permissions`, so the
next boot can resolve a home activity.

## zy471: PHASE_BOOT_COMPLETED reached; BatteryService handler/Looper fatal

`zy471` (direct `SystemServiceManager.startBootPhase(1000)` dispatch) reached
user start and then actually started the final phase:

```
BOOTWATCH: booting -> finish
BOOTWATCH: bootAnimationComplete ok
BOOTWATCH: current phase 600
SystemServiceManager: Starting phase 1000
OnBootPhase_1000_com.android.server.security.FileIntegrityService
OnBootPhase_1000_... (all services in order)
OnBootPhase_1000_com.android.server.BatteryService
BOOTWATCH: phase 1000 threw
```

`SystemServiceManager` aborted the loop because the watcher thread is not a
Looper thread:

```
java.lang.RuntimeException: Failed to boot service
  com.android.server.BatteryService: onBootPhase threw an exception during
  phase 1000
Caused by: java.lang.RuntimeException: Can't create handler inside thread
  Thread[Thread-1,5,main] that has not called Looper.prepare()
  at android.os.Handler.<init>
  at org.lineageos.internal.notification.LineageBatteryLights.<init>(...)
  at com.android.server.BatteryService.onBootPhase(BatteryService.java:304)
```

Fix: the watcher thread now calls `Looper.prepare()` before dispatching phase
1000, so `Handler` creation is legal; after setting the boot-complete
properties it calls `Looper.loop()` so messages posted to those handlers are
serviced.  `zy472` tests it.

## zy472: phase 1000 runs through SensorNotification; native RefBase crash

`zy472` (Looper.prepare on the watcher thread) is the first run to dispatch
phase 1000 past `BatteryService`.  The handler loop ran, in order, through:

```
FileIntegrityService, Installer, DeviceIdentifiersPolicyService,
UriGrantsManagerService, ActivityTaskManagerService, ActivityManagerService,
DataLoaderManagerService, PowerManagerService, ThermalManagerService,
RecoverySystemService, LightsService, DisplayManagerService,
UserManagerService, OverlayManagerService, SensorPrivacyService,
SystemConfigService, BatteryService, ...
StorageManagerService, UiModeManagerService, LockSettingsService,
TestHarnessModeService, DeviceIdleController, DevicePolicyManagerService,
TextServicesManagerService, TextClassificationManagerService,
NetworkScoreService, NotificationManagerService, DeviceStorageMonitorService,
LocationManagerService, TimeDetectorService, TimeZoneDetectorService,
SearchManagerService, WallpaperManagerService, AudioService,
SoundTriggerMiddlewareService, DockObserver, AdbService, TwilightService,
ColorDisplayService, JobSchedulerService, SoundTriggerService,
TrustManagerService, RoleManagerService, VoiceInteractionManagerService,
GestureLauncherService, SensorNotificationService
```

then the process hit a genuine native fault:

```
ADDRDESC r9=21ff01d0 unmapped
SAFE sig=11 pc=7843198a ... libutils.so+0000b98a
  lr=78a45591 libandroid_runtime.so+000a4591
PCDL .../libutils.so+b98a      (android::RefBase::incStrong)
```

Nearby log lines show `SensorNotificationService.onBootPhase(1000)` and
`ZenModeHelper: evaluateZenMode`; the `incStrong` fault is consistent with a
fake sensor-event-queue / display RefBase object.  SensorNotification is
non-essential (dynamic sensor broadcasts), so
`services.sensorfix1.jar` patches
`SensorNotificationService.onBootPhase(I)V` to return-void, removing both its
phase-600 sensor listener registration and its phase-1000 location request.

`zy473` tests sensorfix1.

## zy473: PHASE_BOOT_COMPLETED completes

`zy473` (sensorfix1) is the first run to complete the Android 11 boot:

```
BOOTWATCH: current phase 600
SystemServiceManager: Starting phase 1000
OnBootPhase_1000_... (89 services, in order)
OnBootPhase_1000_com.android.server.policy.PermissionPolicyService
TotalBootTime took to complete: 347415ms
SystemServerInitThreadPool: Shutdown requested
SystemServerInitThreadPool: Shutdown successful
BOOTWATCH: startBootPhase(1000) called
BOOTWATCH: boot properties set
BOOTWATCH: looper loop
```

Every phase-1000 handler ran to the end of the service list, the init
thread-pool was shut down, and `sys.boot_completed` / `dev.bootcomplete`
were set.  This is the full `PHASE_BOOT_COMPLETED` milestone.

Shortly afterwards a background thread (ZenModeHelper / condition-provider
activity) hit a genuine native fault:

```
ConditionProviders.CCP: onConnected
ConditionProviders.SCP: onConnected
DisplayEventReceiver: ... display event receiver has already been disposed.
SEGVTID tid=20 addr=1004
SAFE sig=11 pc=.../libutils.so+0000b986 (RefBase::incStrong)
  lr=.../libandroid_runtime.so+000a4591
  r0=00001000
```

`r0 == 0x1000` is the fake `jlong` returned by the probe's fabricated
SurfaceControl JNI (`jni_extra.h: j_long()`), so a Java surface object built
from a faked handle was passed to a non-faked native method which then called
`RefBase::incStrong(0x1000)`.  The boot itself is complete; this is a
post-boot stability issue in the fake-Surface path.

## zy474/zy475: fake SurfaceControl handle caused the post-boot incStrong crash

`zy474` (ZenModeHelper.evaluateZenMode + updateRingerModeAffectedStreams
patched out) still reached phase 1000 and crashed at the same place, so the
AudioManager/zen path was not the cause:

```
SAFE sig=11 pc=.../libutils.so+0000b986 (RefBase::incStrong)
  lr=.../libandroid_runtime.so+000a4591
  r0=00001000  r6=00001000  (SEGVTID tid=20 addr=1004)
```

`0x1000` is exactly the fake `jlong` returned by `jni_extra.h`'s `j_long()`
for the fabricated SurfaceControl JNI (`nativeCreate`,
`nativeCreateTransaction`, `nativeGetHandle`, ...).  Java wrapped it in a
Surface/SurfaceControl and later passed it to a *real* libandroid_runtime
native method, which treated it as an `android::RefBase*` and called
`incStrong(0x1000)`.

`j_long()` now returns 0, so the Java-side `isValid()` / null checks reject
the fake object instead of handing a bogus pointer to native code.
`zy475` tests it.

## zy475/zy476: the 0x1000 came from zyg_dummy_long, not j_long

`zy475` (with `j_long()` returning 0) still reached phase 1000 and crashed at
the same `RefBase::incStrong(0x1000)`.  Grepping the probe showed a second
source of the token:

```c
static long long zyg_dummy_long(void *env, void *cls) { return 0x1000; }
```

It fakes `SystemSensorManager.nativeCreate()` and
`ColorSpace$Rgb.nativeCreate()`.  Both values are wrapped by Java into native
objects; a later real JNI path interpreted 0x1000 as a `RefBase*` and called
`incStrong(0x1000)`.

`zyg_dummy_long()` now returns 0, matching `j_long()`.  `zy476` tests it.

## zy477: RefBase GOT guards in libandroid_runtime

`zy476` still completed phase 1000 and then crashed at
`RefBase::incStrong(0x1000)` even with both fake `jlong` sources zeroed, so the
0x1000 was reaching the native path from yet another Java-side token.  Rather
than chase every fake handle, the probe now guards the crash site itself:

- `libandroid_runtime`'s GOT slots for
  `_ZNK7android7RefBase9incStrongEPKv` (base + 0x11bd38) and
  `_ZNK7android7RefBase9decStrongEPKv` (base + 0x11b9ec) are rewritten to C
  hooks in the probe;
- the hooks ignore pointers below 0x10000 (the fake-token range) and forward
  real pointers to the resolved libutils implementations.

The guards are installed in `reapply_code_patches()` after `load_maps()`, so
system_server and app children both get them.  The GOT offsets are from the
staged `libandroid_runtime.so` (verified with `readelf -r`); the hook target
comes from `dlsym(libutils, ...)`, not a lazy PLT slot.

`zy477` tests the guards.

## zy477/478: guard the RefBase mRefs pointer too

`zy477` (GOT guards installed) completed phase 1000 again and then faulted one
instruction deeper inside `incStrong`:

```
SAFE sig=11 pc=.../libutils.so+0000b98a (ldrex r2,[r1])
SEGVTID tid=20 addr=4
```

The GOT hook had forwarded a `self` pointer that was above 0x10000, but the
object's `mRefs` word (`[self+4]`) was 0, so the real `incStrong` dereferenced
address 4.  The hooks now validate `mRefs` as well:

```
if (self < 0x10000) return;
refs = *(unsigned long *)(self + 4);
if (refs < 0x10000) return;
real_incstrong(self, id);
```

Same check for `decStrong`.  `zy478` tests it.

## zy480: g_maps names are unusable; AndroidRuntime::mJavaVM was null

`zy480` (watcher-only, g_maps-based installer) reached phase 600 and user start,
then the watcher logged:

```
REFGUARD: no runtime base
```

so the guards were never installed: `load_maps()`'s comma-splitting does not
produce a name containing `libandroid_runtime.so` on QNX's
`/proc/self/mappings`.  The old `dladdr()`-based base was correct all along.

Immediately afterwards the **main thread** (tid=1) crashed at
`libandroid_runtime+0x69328` with `r0=0`, inside
`android::AndroidRuntime::getJNIEnv()`, called from the
`JNIAudioPortCallback` destructor (`lr=+0xcd3ab`).  r0 is
`AndroidRuntime::mJavaVM`, which stays null because the probe calls
`JNI_CreateJavaVM` directly instead of `AndroidRuntime::start()`.  The
destructor calls `getJNIEnv()` to delete global refs and dereferences the null
`JavaVM*`.

Fixes:

- `install_refbase_got_guards()` uses `dladdr()` on
  `register_android_view_Surface` for the load bias again (g_maps only for
  range checks), and now patches **both** the GOT slots and the PLT veneers
  (`base+0x109510` for incStrong, `base+0x1087e0` for decStrong) with an
  absolute `ldr pc, [pc, #-4]` jump.  Patching the veneer is immune to lazy
  GOT binding and to any later GOT rewrite.
- the guards log the first eight rejected pointers as
  `REFREJECT <what> self=... ra=<module>+<off> pid=...`, which identifies the
  caller that still passes a fake token (they also range-check `self` and
  `mRefs` against `g_maps`/anon ranges before dereferencing).
- `set_androidruntime_javavm()` publishes the `JNI_CreateJavaVM` result into
  `android::AndroidRuntime::mJavaVM`
  (`_ZN7android14AndroidRuntime7mJavaVME`) so library code using
  `getJNIEnv()` works.

`zy481` tests all three.

## zy481: getJNIEnv/mJavaVM fixed; REFREJECT exposed broken g_maps; thread OOM

`zy481` validated two of the three fixes:

```
ARVM: mJavaVM set
BOOTWATCH: bootAnimationComplete ok
REFGUARD: incStrong+decStrong PLT/GOT guarded
```

The `AndroidRuntime::getJNIEnv()` null-VM crash is gone.  The PLT/GOT guard is
installed at watcher time (right after `bounceAnimationComplete` and again
before `startBootPhase(1000)`).

But the first guarded calls were all real RefBases and were rejected:

```
REFREJECT inc-unmapped self=b71ac88 id=bd8baa4 ra=789ddbf3 ?+0
REFREJECT dec-unmapped self=c01c1bc ...
```

`load_maps()` only keeps mappings with a non-empty object name, and QNX's
`/proc/self/mappings` gives anonymous mappings an empty last field, so the
ART heap/stack ranges are missing from `g_maps` and `sc_range_known()` rejects
perfectly valid RefBases.  (The signal handler's `ADDRDESC` output has the
same blind spot.)  The guards now only reject `self`/`mRefs` below 16 MB —
the fabricated token range is 0x1000..0x10004, while the observed real heap
objects start around 0xb700000 (191 MB) and native heap around 0x1f80000
(33 MB).  This avoids unbalanced inc/dec refcounts while still catching the
fake tokens.

`zy481` then died at phase 600 with:

```
Throwing OutOfMemoryError "pthread_create (1040KB stack) failed:
  Resource temporarily unavailable"
Zygote: System zygote died with exception
```

`a11_pthread_create()` was still honoring bionic's 1040 KB stack request
(`ssize = b->stack_size`), so ~60-100 Java threads consumed more than the QNX
32-bit address space allows.  It now caps every self-allocated stack at
512 KB (a smaller explicit bionic request is respected), and
`run_zygote.sh` advertises the same size with `-Xss512k`.

## app spawn: the real Zygote fork natives were never registered

`nativeForkAndSpecialize` (and `nativeForkUsap` /
`nativeSpecializeAppProcess`) are registered by
`register_com_android_internal_os_Zygote`, which the probe never called: its
manual `RegisterNatives` table only supplies QNX-safe stubs for 15 methods and
does not include the fork entry points.  Every AMS process-spawn request
therefore stopped in the zygote server with an `UnsatisfiedLinkError` that
only reached (fake) logcat — no child, no `APPCHILD`, and the request stalled.

The zygote path now calls the real
`_ZN7android39register_com_android_internal_os_ZygoteEP7_JNIEnv` first, then
applies the existing table; the table leaves `nativeForkAndSpecialize` &
friends untouched and overrides `nativeForkSystemServer` with
`zyg_fork_system_server`.

`zy482` tests the stack cap, the relaxed guards, and the real app-fork
natives.

## SystemUI/Trebuchet: system_ext is a literal partition, not the staged root

PMS logs its scan targets:

```
Directories scanned as system partitions:
  [/accounts/devuser/a11art/root:0, /vendor:524288, /odm:4194304,
   /oem:262144, /product:1048576, /system_ext:2097152, ...]
No files in app dir /system_ext/priv-app
```

Only `/system` is redirected to the staged `ANDROID_ROOT`; `/system_ext` (and
`/product`, `/vendor`, ...) are scanned at the literal QNX paths, which do not
exist.  The SystemUI/TrebuchetQuickStep APKs staged under
`root/system_ext/priv-app` were therefore never installed, and
`startHomeOnAllDisplays` kept logging `No home screen found for Intent {
act=android.intent.action.MAIN cat=[android.intent.category.HOME] }`.

Fix: move both APK directories under `root/priv-app/` (the mapped system
partition) with their `oat/` trees; the permission XMLs already live in
`root/etc/permissions`.  `zy483` will scan them.

## zy482/483: thread EAGAIN is not a global 64-thread limit

`zy482` (with the 512 KB cap and `-Xss512k`) reached user start and then the
main thread died on a `DropBoxManagerService` boot-completed thread:

```
PTHREADCREATE rc=11 tid=0
Throwing OutOfMemoryError "pthread_create (1552KB stack) failed:
  Resource temporarily unavailable"
Zygote: System zygote died with exception
```

The watcher had just printed `BOOTWATCH: booting -> finish` but no `REFGUARD`,
because `install_refbase_got_guards()` still called `load_maps()`; parsing
QNX's per-page `/proc/self/mappings` is O(n^2) and can take minutes, so the
watcher was stuck while the main thread exhausted threads.  The guard
installer no longer calls `load_maps()` (the guards use pointer thresholds
only).

To separate a global QNX thread limit from a system_server address-space
problem, the probe gained two diagnostics:

- `tlimit`: raises limits, then creates threads with `attr=0` (512 KB).
- `tlimitjni`: does the same after the full `JNI_CreateJavaVM` boot-classpath
  setup, i.e. with the same ART mappings as the zygote.

Results on the device:

```
tlimit:     TLIMIT created=400
tlimitjni:  TLIMITJNI created=300 (after JNI_CreateJavaVM)
```

So QNX happily creates 300-400 512 KB threads in these processes and
`RLIMIT_NTHR` is not the limit.  `a11_pthread_create()` now logs the bionic
attr (`base/bsize/guard/ss`) and, on failure,
`PTHREADFAIL mapped=<KB> lines=<n>` (sum of `mi_pgsize` from
`/proc/self/mappings`), so `zy483` will show whether system_server is hitting
an address-space ceiling or receiving an unusable bionic stack attribute.

## zy484: PHASE_BOOT_COMPLETED with the ColorFade guard; system_server survives

`zy484` ran with `services.colorfix1.jar`, i.e.
`ColorFade.prepare(Context,int)Z` patched to `return false`.  The
screen-off path no longer reaches `EGL14.eglGetDisplay()`
(`ColorFade.createEglContext`), which previously threw an uncaught
`UnsatisfiedLinkError` on the PowerManagerService handler and killed
system_server.

The boot completed and stayed up:

```
SystemServiceManager: Starting phase 1000
OnBootPhase_1000_... (88 handlers, through PermissionPolicyService)
TotalBootTime took to complete: 367504ms
Shutdown successful
BOOTWATCH: looper loop
```

`REFGUARD: incStrong+decStrong PLT/GOT guarded`, no `SAFE sig`/`SEGVTID`, and
`pidin ar` still shows both `a11artprobe` processes (zygote + system_server).
The RefBase fake-token path is now neutralised without killing boot.

Remaining blockers:

- `startHomeOnAllDisplays` still logs `No home screen found` although
  `com.android.launcher3` appears in `packages.list` (uid 10039) and
  `PMS` resolves its APK under `root/priv-app/TrebuchetQuickStep`.
- app children still die with C++ `std::bad_alloc`
  (`operator new(unsigned int)` at `libc++.so+0x36321`) followed by
  `std::__libcpp_tls_set failure in __cxa_get_globals()`.  No
  `APPCHILD: code patches reapplied` line appears, so the child is dying
  before our `nativePostForkChild` hook (or the spawn goes through the
  USAP/specialize path that never calls it).

To identify the home-resolution failure, `PkgDiag.java` was added to
`faketest.jar`.  It reflectively calls
`AppGlobals.getPackageManager().getPackageInfo("com.android.launcher3", 0, 0)`
and `queryIntentActivities(ACTION_MAIN/CATEGORY_HOME, ...)` and prints the
package/activity state; the boot watcher calls it right after
`bootAnimationComplete()`.  `zy485` tests it.

## zy487: first fully stable PHASE_BOOT_COMPLETED

`zy487` is the first run that completes the boot and *stays up* without a
native or Java fatal:

- phases 500/550/600/1000 complete (88 phase-1000 handlers);
- `TotalBootTime took to complete: 358917ms`;
- `Shutdown successful`;
- `REFGUARD: incStrong+decStrong PLT/GOT guarded`, no SAFE sig / SEGVTID;
- `pidin ar` still lists both the zygote parent (156872936) and system_server
  (156897404) after boot.

Two fixes made this stable:

- **CursorWindow mmap**: `a11_ashmem_create_region()` used to `unlink()` the
  `/dev/shmem` object right after `ftruncate()`.  QNX resolves the shmem
  object by name at `mmap()` time, so an unlinked object makes the 2 MB
  CursorWindow mapping fail (`CursorWindowAllocationException ... error -2`).
  The shmem object is now kept; the USER_SWITCHED broadcast no longer throws.
- **PhoneWindowManager receiver**: `PhoneWindowManager$13.onReceive()` is
  patched to return void, so a settings-provider exception in the
  USER_SWITCHED receiver can no longer abort the main thread.

Remaining:

- `No home screen found` still.
- `CXATHROW bad_alloc ... pid=156897404` is now pid-tagged and shows the C++
  `std::bad_alloc` is thrown **inside system_server**, not in a forked app
  child (`operator new` at libc++.so+0x36321).  The `std::__libcpp_tls_set`
  failure observed earlier belongs to the same path.  No app fork has reached
  `APPCHILD enter` with `patched=0` yet.
- `PkgDiag2` (LocalServices/PackageManagerInternal via the system-server
  class loader) is now called after phase 1000 + boot properties, so it cannot
  stall the boot; `zy488` tests it.

## zy490-493: clean package DB, launcher parsed, HOME resolver still empty

After the device was restarted, `/apex` was restored and the stale package DB
was rebuilt from scratch (`packages.xml`/`packages.list` deleted, backups kept
as `*.a11bak`).  The clean scan removed every `isOrphaned="true"` flag, gave
`com.android.launcher3` a fresh uid (10022) and dexopted it
(`PackageDexOptimizer: Running dexopt ... pkg=com.android.launcher3`).

`PkgDiag2` (LocalServices → `PackageManagerInternal`, no binder) then showed
the package *is* parsed with all its activities:

```
PKGDIAG2 pkg=Package{2f013ea com.android.launcher3}
PKGDIAG2 activities=[... RecentsActivity, ... QuickstepLauncher,
                      ... SettingsActivity, ...]
PKGDIAG2 setting=PackageSetting{... com.android.launcher3/10022}
PKGDIAG2 ps.readUserState=android.content.pm.PackageUserState@...
PKGDIAG2 homeCount=0
PKGDIAG2 homeAllCount=0
PKGDIAG2 homeComponent=null list=[]
```

So the package/activity parse is fine, but the **intent resolver has no HOME
filter** for it (even with `MATCH_ALL`).  The next diagnostic is to print the
`PackageUserState` fields (installed/enabled/stopped) and the activity's
intent-filter list, to distinguish user-state filtering from parser filter
loss.

`zy493` also carried `services.colorfix3.jar`:
`TelecomLoaderService.onStart()`/`onBootPhase()` are patched to void.  Without
that, TelecomService creation in system_server died with

```
Unable to instantiate application android.app.Application:
  NullPointerException: ... Resources.getAssets() on a null object reference
```

from `LoadedApk.getResources()`.  With the Telecom loader skipped, `zy493`
completed phase 1000 (88 handlers, `TotalBootTime 335634ms`) and stayed alive.

The system_server `std::bad_alloc` (`operator new`, libc++.so+0x36321,
pid=system_server) still occurs during phase 600 and can leave the main thread
spinning; that is the next native-side stability target.

Device access was then lost again (sshd refused connections; `Connect.jar`
reported the development password as incorrect), so the next run is blocked on
device credentials/Development Mode.



































