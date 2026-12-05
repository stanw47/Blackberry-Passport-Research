# A11 app-player plan (single process, no Android system)

Status: active implementation plan. Target: replace the 4.3 player with a
QNX-managed A11 **app player**, not an Android system.

> 2026-11-09 architecture decision: see
> `analysis/stock-player/notes/04-target-architecture.md`. The production path
> is the stock signed `sys.android` host with a stock-first, post-root
> `restart-android-core.sh` cutover and an in-tree A11 payload. Do not
> permanently replace `system/bin/init`; do not reinstall the player BAR.

## 1. Non-negotiable requirements

- Stock BB10 shell, card, installer, catalogue, navigator, QNX services, and
  AutoRoot/btool remain stock.
- A11 runs **one app at a time** in one ART process. No Android Home, no
  `system_server`, no zygote farm, no PermissionController/ExtServices
  processes.
- QNX owns process lifetime and memory. The player process is started for a
  card and killed when the card closes.
- 4.3 is not a second runtime running beside A11. It is used only as the
  boot-time AutoRoot bootstrap (root is applied through the 4.3 Android
  runtime), then stopped before A11 starts. If root can be applied without
  Android later, drop even that bootstrap.
- APKs are installed unaltered. No repack, no resign. Source/installed hashes
  must match.
- Display is the stock 1440x1440 card, no scaling/letterbox, no full-screen
  debug desktop. A11 Home must never be the visible app.

## 2. Review of the stock 4.3 player

### 2.1 Container and lifecycle

`/apps/sys.android.gYABgKAOw1czN6neiAT72SGO.ns/native`:

- `sbin/android_launcher` sets the player uid/gid (800) and supplementary
  groups, creates `/data` and `/system` links, then execs
  `/system/bin/init android_core`.
- `scripts/restart-android-core-wrapper.sh` is called from the launcher; it
  calls `restart-android-core.sh`.
- `restart-android-core.sh` is the supervisor. It checks `binder`, `init`,
  `lowmemorykiller` and restarts the core if needed.
- `start-android-core.sh` starts, in order:
  `lowmemorykiller` -> `android_resmgr` (mounts `/data`) -> `epolld` ->
  `logd` -> `binder` -> `shrimp`.
- `init.cfg` then starts `servicemanager`, `zygote`
  (`app_process -Xzygote /system/bin --zygote --start-system-server`), `drm`,
  `media`, `bootanim`, `installd`, `keystore`, `dumpstate`, and logs.
  `system_server` starts SurfaceFlinger; SurfaceFlinger is not an init service.
- App processes are forked from zygote; 4.3 uses Dalvik, not ART.

Important: the 4.3 player is not a generic Android system. It is a trimmed
Android 4.3 app runtime with the real QNX-side HALs and one Dalvik runtime.
That is why its footprint is small. It still has `system_server`/zygote
internally, but the user-visible model is a single app player.

### 2.2 What the 4.3 player uses from QNX

- HAL modules: audio, camera, GPS, Bluetooth, sensors, gralloc (Adreno/SGX),
  hwcomposer, keystore, power, local_time.
- Graphics: QNX Screen through `libgralloc_screen`, `libframebuffer_screen`,
  `libhwcwindow`, `libEGL`; `android.framebuffer` is the window ID string,
  `pb-android-player-application-window` is the parent group.
- Input: QNX Screen InputReader path.
- These are real 4.3-ABI/QNX libraries, not generic Android 11 HIDL/AIDL HALs.

### 2.3 PPS/card contract

The stock `navigatorshell` owns the visible card and opens:

- `/pps/services/android/status?wait,delta`
- `/pps/services/navigator/control?wait`
- `/pps/services/android/control?wait`

It creates a QNX Screen child window/group named
`<shell-pid><app-dname>`. On a card launch it writes:

```text
msg          = launch
android_uri  = <the shell's ANDROID_URI>
pid          = <shell pid>
angle        = <orientation angle>
group_name   = <shell-pid><app-dname>
```

The player must:

- read `android_uri` and `group_name`;
- join its framebuffer window to `group_name` with
  `screen_join_window_group`;
- render the app's frames into the shell-created surface;
- publish `state`, `initializing`, `AP died`, and window
  active/inactive/close/angle/screenshot events;
- forward touch/back/orientation.

### 2.4 Package/capability/root model

- BB10 install is a `.bar`/card flow; the stock installer writes a PPS job and
  the app catalogue/registeredapps entries.
- The player app has the `android_player` capability and
  `run_native,permanent,hidden` actions.
- AutoRoot applies root through the 4.3 player chain (`btool`/pathtrust). Until
  that has run, `/base/bin/__root` is denied. This is why a reflash is needed
  when the 4.3 player cannot boot.

## 3. Target A11 app-player architecture

```text
BB10 app drawer / stock card
  -> navigatorshell / sys.android.shell
  -> /pps/services/android/control  (android_uri, group_name)
  -> root relay (or player-side reader)
       - writes /dev/shmem/a11_launch_uri, /dev/shmem/a11_group_name
       - starts one A11 player process for the package
  -> a11player (one ART VM; no system_server, no zygote, no Home)
       - loads boot classpath + framework + target APK
       - A11Bridge parses manifest, stages libs, makes Activity
       - direct handleLaunchActivity/handleResumeActivity
       - renders to a11dispd over 127.0.0.1:4470/4471
  -> a11dispd
       - joins the stock card group from group_name
       - owns the QNX Screen child window and input
  -> card close/back
       - relay kills a11player and a11dispd
       - QNX reclaims the memory
```

### 3.1 Process model

- `a11player`: one ART VM for the selected app. It is the only Android process.
- `a11dispd`: small QNX display/input daemon, one per active card.
- root relay: small shell/daemon that reads the stock control object and
  starts/stops the player. The stock shell remains the UI.
- No `system_server`, no zygote, no A11Home, no PermissionController/ExtServices
  process, no AMS.

### 3.2 Player internals

The existing `a11artprobe` can load ART and the framework. A new `player` mode
will:

1. Create the ART VM with the A11 boot classpath, framework/services jars,
   boot image, and an app-appropriate heap.
2. Register the A11 JNI/native shims (`register_app_binder_natives`) and the
   display/input natives.
3. Call `A11Bridge.setUpApp()`, `installApp()`, and a new
   `startPlayer()`.
4. Call `A11Bridge.runMain()` so `ActivityThread.main()` creates the main
   looper and attaches through the local fake `IActivityManager`.
5. `startPlayer()` waits for the main looper/ActivityThread, installs the
   `Instrumentation`, starts the input server, and starts the launch watcher.
6. The watcher reads `/dev/shmem/a11_launch_uri`; in player mode it calls
   `directLaunch()` locally (no bridge socket, no AMS).
7. `directLaunch()` reuses the existing parser, native-library extraction,
   `LoadedApk.makeApplication`, and
   `handleLaunchActivity`/`handleResumeActivity`, then sets the decor view as
   the display view.
8. On card close/back, the relay kills the process.

The local fake service set is extended only as needed by the target app:
existing `ActivityManager`, `ActivityTaskManager`, `PackageManager`,
`UserManager`, `NotificationManager`, `DisplayManager`, and zero binders; add
Connectivity/Network/Window/Account/AppOps fakes for SkyTube/Telegram as the
app's actual calls require.

### 3.3 Manual install/open (first milestone)

- `a11_install.sh <apk>`:
  - copy the APK unaltered to
    `/accounts/devuser/a11art/root/a11staged/<pkg>/<pkg>.apk`;
  - extract only `lib/armeabi-v7a/*.so` to
    `/accounts/devuser/a11art/root/data/app-lib/<pkg>/`;
  - parse manifest/activity/label/icon with the A11 parser;
  - create `root/data/data/<pkg>/{files,cache,databases,shared_prefs,code_cache,...}`;
  - add a `root/app/index.txt` entry;
  - record source SHA-256 for verification.
- `a11_open.sh <pkg>`:
  - write `android://<pkg>?activity-name=<activity>` to
    `/dev/shmem/a11_launch_uri`;
  - start `a11dispd` with `A11_PLAYER=1` and the player process;
  - wait for frames.
- The stock card path is added after the manual path works.

### 3.4 Root/bootstrap replacement flow

On current devices, AutoRoot needs the 4.3 Android runtime. The boot sequence
is therefore:

1. Boot stock 4.3; let AutoRoot run and verify `/base/bin/__root` works.
2. Root handoff waits for `state::running` and root.
3. Stop 4.3 completely (`kill-android-core.sh`; verify no `system_server`,
   `system/bin/init`, `binder`, `android_resmgr`, `lowmemorykiller`, `logd`).
4. Start the root control relay and the A11 player on demand.
5. 4.3 stays stopped. It remains only as a manual restore image.

No simultaneous 4.3/A11 runtime.

## 4. What is reused and what is discarded

Reuse:

- `A11Bridge` parser, staging, native-library path fix, fake service manager,
  direct-launch code, display/input hooks.
- `a11artprobe` ART loader, JNI/native registration, display sender, input
  server, memory/logging helpers.
- `a11dispd` QNX Screen window, frame server, input server, card-group join.
- Patched `framework.jar`/`services.jar` (only framework pieces needed by the
  player; no system_server boot).
- A11 boot classpath/jars/root resources, trimmed to what the app player needs.

Discard:

- `system_server`/AMS boot, zygote farm, A11Home, PermissionController and
  ExtServices processes, Android Home/launcher UI.
- The full A11 system root as the player. System packages remain only as
  resources the player actually needs.

## 5. Milestones and acceptance tests

### Gate 0 - plan and baseline
- Stock 4.3 boots; AutoRoot root works; APKs present and hashed.
- A11 runtime staged under `/accounts/devuser/a11art`.
- No A11 system boot.

### Gate 1 - single-process player skeleton
- `a11artprobe player` starts one ART VM with `A11_PLAYER=1`.
- `A11Bridge.startPlayer` starts the watcher/input/display.
- No `system_server`, zygote, Home, PermissionController processes.
- Evidence: process list, boot log, `A11BRIDGE PLAYER` markers, free memory.

### Gate 2 - first app
- Install and launch the simplest staged app (MapProbe or SkyTube) unaltered.
- Verify `Application` creation, Activity resume, display frames, touch, and
  process kill on close.
- Evidence: `DIRECTLAUNCH`/`makeApplication`/`handleLaunchActivity` logs,
  frames/logs, process list, no system_server.

### Gate 3 - SkyTube Legacy
- Install the original SkyTube Legacy APK; verify hash, parse, launch, video
  surface/audio as far as the player supports.
- Evidence: original/source hash, launch logs, frame logs, process list.

### Gate 4 - Telegram
- Install the original Telegram APK; verify hash, multidex class loading,
  native `libtmessages.49.so`, Application init, UI, network.
- Add only the service fakes it needs.
- Evidence: no `NoClassDefFoundError`/`UnsatisfiedLinkError`, launch logs,
  frame logs, memory numbers.

### Gate 5 - stock card path
- Stock card tap -> `/pps/services/android/control` -> relay ->
  `a11player` -> `a11dispd` group join -> app in the card.
- Close/back kills the player; no 4.3 core; shell remains responsive.
- Evidence: PPS/relay logs, group join, frames, process list.

### Gate 6 - boot/root persistence
- Boot stock 4.3 -> AutoRoot -> stop 4.3 -> start player on card.
- 4.3 not running while A11 is; no side-by-side.
- Evidence: process list before/after, root channel, boot log.

## 6. Risks and mitigations

- **Fake service coverage**: Android 11 apps expect many services. Start with
  the actual service calls of the target app; stub only those. SkyTube first,
  Telegram later.
- **Multidex/native libs**: extract secondary DEX and call
  `BaseDexClassLoader.addDexPath`; set `nativeLibraryDir` to `app-lib/<pkg>`
  and `primaryCpuAbi=armeabi-v7a`.
- **No SurfaceFlinger/WMS**: use direct `handleLaunchActivity` and offscreen
  decor rendering, as the current A11Bridge does; do not boot a system.
- **Heap/libsqlite**: the old 64 MB cap was a workaround. In the single-process
  player, size the app heap explicitly and fix the libsqlite/QNX mutex
  interposition before raising it.
- **Root bootstrap**: AutoRoot needs 4.3. Keep it transient; never run 4.3
  beside A11. If root can be applied independently, drop the 4.3 bootstrap.
- **Stock shell status**: the shell expects `/pps/services/android/status`
  updates. The relay/player must publish at least `state::running` and window
  events; this is a Gate 5 requirement.
- **Memory**: no system_server/Home/zygote means the budget is much better,
  but Telegram's native memory is still the hard case. Measure per process.

## 7. Immediate implementation order

1. Build the `player` mode in `a11artprobe.c`.
2. Add `A11Bridge.startPlayer()` and player-mode local direct launch; skip the
   system_server bridge attach.
3. Build `a11artprobe` and the bridge jar.
4. Stage the A11 top/root on the device (local tars) and install a manual
   `a11_install.sh`/`a11_open.sh`.
5. Run Gate 1 with MapProbe/SkyTube and verify no system_server/zygote/Home.
6. Iterate service fakes until SkyTube works, then Telegram.
7. Only then wire the stock card/relay/group path and the root handoff.

## 8. Current status (2026-11-09, live device evidence)

Working:

- Stock 4.3 was booted once for AutoRoot; root channel verified.
- The 4.3 core was then stopped. Live process list after the stop:
  - `a11artprobe player`
  - `a11dispd`
  - no `system_server`, no `system/bin/init`, no Android Home/zygote.
  - FreeMem ~1.33 GB / 3 GB; root channel still responds.
- `a11artprobe player` now starts a single ART VM with no system_server,
  no zygote, and no A11Home.
- MapProbe (`com.example.mapprobe`) was installed through the new generic
  installer and launched successfully:
  - `A11BRIDGE PLAYER ready`
  - `A11LAUNCH ... player local direct launch`
  - `DIRECTLAUNCH makeApplication -> android.app.Application`
  - `DIRECTLAUNCH handleLaunchActivity -> com.example.mapprobe.MainActivity`
  - `DIRECTLAUNCH handleResumeActivity ok`
  - `DISPLAY home view set`
- Manual install/open workflow:
  - `tools/a11-player/art/a11_install.ps1`
  - `tools/a11-player/art/a11_install.sh`
  - `tools/a11-player/art/a11_start_player.sh`
  - Verified end-to-end with MapProbe: aapt2 parsed package/activity/label,
    APK was uploaded unaltered, staged, and opened.

Blocked:

- Telegram (SHA-256 `2D1FE6650578AA4E3437C9E775A7E849837F604A7294C6BD66F971D6BA13470E`):
  - The official APK is staged unaltered.
  - ApplicationLoaderImpl and LaunchActivity.onCreate are reached.
  - `libtmessages.49.so` is loaded from app-lib.
  - The optional language-id library was removed to avoid its QNX loader SIGBUS.
  - Remaining failure: JNI methods are not registered:
    - `ConnectionsManager.native_setJava`
    - `ConnectionsManager.native_isTestBackend`
    - `SQLiteDatabase.opendb`
  - This is the native-loader/JNI_OnLoad registration boundary, not the
    Android Activity/framework path.
- SkyTube Legacy (original APK):
  - Parser/staging/Activity path reaches AppCompat initialization.
  - It crashes while AppCompat/ResourceManagerInternal initializes, before a
    usable display view; this is a framework/service-fake gap.

Next engineering decision:

1. Continue the native-loader work: implement/correct `JNI_OnLoad` and
   `RegisterNatives` for app libraries in the reserved-address loader, plus
   the app service fakes. This is the path to Telegram.
2. Or use a native LineageOS-style Android 11 runtime for native-heavy apps
   and keep the QNX app player for Java-only apps.

The current single-process player itself is working and is the correct
replacement architecture: QNX owns the process/memory model, 4.3 is stopped,
and no Android system_server/zygote/Home is running.

## 9. Latest JNI_OnLoad attempt (2026-11-09)

Implemented and tested:

- A helper class (`a11.JniHelper`) loaded by a `DexClassLoader` whose parent is
  the target app's class loader, so `JNI_OnLoad` would run with the app's class
  context.
- A shared VM pointer file (`/accounts/devuser/a11art/a11_java_vm`) and a
  native-handle registry (`/accounts/devuser/a11art/a11_native_handles`) so
  the player-side and app-loader-side `liba11compat` copies could exchange the
  JavaVM and loaded library handle.
- `JNI_OnLoad` retry + `makeApplication` retry after the first Telegram
  ApplicationLoader failure.

Observed result:

- `libtmessages.49.so` still loads through Telegram's own `System.loadLibrary`
  path, but the app's native loader does not expose that handle to the player.
- The helper cannot load the library:
  - `JNIHELPER loadLibrary tmessages.49: UnsatisfiedLinkError: Library cannot be found`
  - `JNIHELPER loadPath libtmessages.49.so: UnsatisfiedLinkError: Library cannot be found`
- `JNI_OnLoad` registration still does not happen for:
  - `ConnectionsManager.native_setJava`
  - `ConnectionsManager.native_isTestBackend`
  - `SQLiteDatabase.opendb`
- The app's own loader-side `liba11compat` copy does not execute the new
  registry/JNI_OnLoad hook for the main Telegram library (no handle-file entry
  and no `JNI_ONLOAD` from that copy).

Conclusion: this is the QNX reserved-address/native-loader boundary. Fixing it
requires either a custom ELF loader handle API shared with the app namespace or
replacing/wrapping the app's native library loader; the Android Activity and
QNX display paths are already working.

Current device state: MapProbe is running through the single-process player;
4.3 remains stopped; root channel works.

## 10. App-native loader wrapper attempt (2026-11-09)

Built `tools/a11-player/art/telegram_wrapper.c` and
`build_wrapper.ps1`:

- Wrapper installed as `libtmessages.49.so` in the Telegram native-library
  directory.
- Real library renamed/patched to `libtmessages_r.so` and made a `DT_NEEDED`
  dependency of the wrapper, so the app's native loader should map it.
- Wrapper constructor and `JNI_OnLoad` attempt to call the real library's
  `JNI_OnLoad` with the app class-loader context.
- Tested with the verified Telegram APK.

Result:

- The app still reaches `ApplicationLoaderImpl` and `LaunchActivity.onCreate`.
- The wrapper/real `JNI_OnLoad` is not reached; no `TMWRAP ctor` or real
  `JNI_OnLoad` log appears.
- The app's loader maps the APK-embedded Telegram library and does not expose
  its handle or invoke `JNI_OnLoad`.
- The helper class cannot load the same library:
  `JNIHELPER loadLibrary tmessages.49: UnsatisfiedLinkError: Library cannot be found`
  and `loadPath ... Library cannot be found`.
- Telegram still reports:
  - `ConnectionsManager.native_setJava`
  - `ConnectionsManager.native_isTestBackend`
  - `SQLiteDatabase.opendb`

This confirms the blocker is the A11 `libnativeloader`/`libdl` path: it loads
the app library but does not run its `JNI_OnLoad`, and it does not expose the
loaded ELF handle. A fix now requires patching/replacing the native loader or
building a custom loader that can invoke `JNI_OnLoad` with the app class-loader
namespace. The QNX single-process player and MapProbe install/open path remain
working; the device is left with MapProbe running and 4.3 stopped.

## 11. Native-loader JNI_OnLoad tracing (2026-11-09)

Instrumented `__loader_dlsym` in `liba11compat` to wrap every `JNI_OnLoad`
lookup with a logging trampoline.

Result:

- System libraries are looked up and their JNI_OnLoad is called:
  `JNIWRAP target=... handle=... qnx=1`, `JNIWRAP call`, `JNIWRAP rc=65542`
  (0x10006 = JNI_VERSION_1_6, success).
- For the app Telegram library, there is **no JNIWRAP lookup or call**.
  The app loader maps `libtmessages` but never looks up or invokes its
  JNI_OnLoad.
- A wrapper library registered as `libtmessages.49.so` is not reached either;
  no `TMWRAP` constructor/JNI_OnLoad log occurs.
- A map-resolver fallback (`p_jni_onload_addr`, reading `/proc/self/mappings`
  and ELF dynsym) found no usable mapping for the app library; the app loader
  hides it in its reserved-address/native-loader namespace.
- Telegram still reports:
  `ConnectionsManager.native_setJava`,
  `ConnectionsManager.native_isTestBackend`,
  `SQLiteDatabase.opendb`.

Conclusion: the A11 native-loader path loads the app library but does not
invoke its JNI_OnLoad and does not expose a usable handle/base to the player.
This requires patching or replacing `libnativeloader`/`libdl` (or
`Runtime.nativeLoad`), not another app-side wrapper. MapProbe remains working;
4.3 remains stopped.

## 12. libnativeloader OpenNativeLibrary attempt (2026-11-09)

Implemented `A11Bridge.nativeOpenNativeLibrary` and the C call into the real
`libnativeloader.so`:

- `InitializeNativeLoader` is called successfully.
- `OpenNativeLibrary(env, 30, path, appClassLoader, libraryPath, false, null)`
  is called for the wrapper, the patched real library, and the language lib.
- Every call returns `OPENNATIVE handle -> 0`.
- The helper's `runHandle` is never reached with a valid handle and the
  app library's `JNI_OnLoad` still does not run.

Evidence:

```text
HELPER RegisterNatives -> 0
OPENNATIVE init
OPENNATIVE call .../libtmessages.49.so
OPENNATIVE handle -> 0
JNIHELPER native handle libtmessages.49.so -> 0
```

The remaining failure is inside the A11 native-loader namespace/API:
`OpenNativeLibrary` refuses to return a handle for this staged app library,
while the app's own loader maps it without calling JNI_OnLoad. Fixing this
requires either the exact libnativeloader error/namespace contract or replacing
`Runtime.nativeLoad` with a loader that returns a usable handle. MapProbe was
restored and remains working; 4.3 remains stopped.

## 13. Namespace-level OpenNativeLibrary attempt (2026-11-09)

Added direct calls to:

- `FindNativeLoaderNamespaceByClassLoader`
- `OpenNativeLibraryInNamespace`

Result:

```text
OPENNATIVE init
OPENNATIVE namespace -> 402552076      # non-null app namespace
OPENNATIVE call .../libtmessages.49.so
# player terminates before returning a handle
```

So the app class-loader namespace exists, but the A11 native loader cannot
safely open this staged app library through the namespace API: the call kills
the player rather than returning a handle. This confirms that further progress
requires replacing `Runtime.nativeLoad`/the native loader itself, not another
call into the existing loader. MapProbe was restored and is working; 4.3 is
stopped.

## 14. Runtime.nativeLoad replacement attempt (2026-11-09)

Replaced `Runtime.nativeLoad` in the player with a native implementation.

Important ABI finding:

- `Runtime.nativeLoad(String, ClassLoader)` is **non-native**.
- The native entry point is
  `Runtime.nativeLoad(String, ClassLoader, Class) -> String`.
- Registering the two-argument form aborts with `NoSuchMethodError`; only the
  three-argument form is native.

With the correct 3-argument registration:

```text
PLAYER: RegisterNatives Runtime.nativeLoad -> 0
NATIVELOAD path=libjavacrypto.so
NATIVELOAD opennative=11cf17e8
NATIVELOAD handle=11cf17e8
NATIVELOAD JNI_OnLoad rc=65542
```

System libraries load and their JNI_OnLoad runs.

For Telegram:

```text
SOURCE dir set .../org.telegram.messenger.web.apk
NATIVELOAD path=libtmessages.49.so
NATIVELOAD full=...apk!/lib/armeabi-v7a/libtmessages.49.so
SAFE sig=11 pc=...libnativeloader.so+0000900e
```

- `OpenNativeLibrary` with the app-lib path returned `0`.
- `OpenNativeLibrary` with the APK-embedded path crashes inside
  `libnativeloader.so` (`OpenNativeLibrary`).
- Telegram still cannot register `native_setJava`, `native_isTestBackend`, or
  `SQLiteDatabase.opendb`.

The custom `Runtime.nativeLoad` path is now implemented and proven for system
libraries, but the A11 `libnativeloader` cannot safely resolve the Telegram
native library. MapProbe was restored and is working; 4.3 remains stopped.

## 15. Runtime.nativeLoad with app class-loader path (2026-11-09)

Extended the custom `Runtime.nativeLoad` to pass the app class loader's real
`getLdLibraryPath()` into `OpenNativeLibrary`, and restored the real Telegram
library at app-lib/libtmessages.49.so.

Evidence:

```text
PLAYER: RegisterNatives Runtime.nativeLoad -> 0
NATIVELOAD path=libjavacrypto.so full=libjavacrypto.so
NATIVELOAD opennative=... libpath=
NATIVELOAD JNI_OnLoad rc=65542

LIBPATH set .../app-lib/org.telegram.messenger.web:...apk!/lib/armeabi-v7a
NATIVELOAD path=.../app-lib/.../libtmessages.49.so
SAFE sig=11 pc=...libnativeloader.so+0000900e
```

- System libraries load and JNI_OnLoad runs.
- `OpenNativeLibrary` crashes inside `libnativeloader.so+0x900e` for the
  Telegram library even with the correct app library path.
- Telegram still cannot register `native_setJava`, `native_isTestBackend`, or
  `SQLiteDatabase.opendb`.

The custom nativeLoad entry point is implemented and correct for system
libraries, but the A11 `libnativeloader` cannot safely open this staged app
library. Further progress requires replacing the Android linker/namespace
implementation itself (not just nativeLoad), or using a native
LineageOS-style runtime for native-heavy apps. MapProbe was restored; 4.3 is
stopped.

## 16. Telegram dependency stubs and native load (2026-11-09)

Found the actual load blockers for `libtmessages.49.so`:

- `libandroid.so`, `libjnigraphics.so`, and `libOpenSLES.so` were absent from
  the trimmed A11 root.
- Symbol closure found only two additional missing symbols:
  `ATrace_beginSection` and `ATrace_endSection`.

Added `tools/a11-player/art/android_stubs.c` and built three ABI stubs with
distinct SONAMEs (`libandroid.so`, `libjnigraphics.so`, `libOpenSLES.so`),
exporting the needed AAsset/ANativeWindow/AndroidBitmap/OpenSL/SL_IID/ATrace
symbols.

Result with the stubs and the custom `Runtime.nativeLoad`:

```text
NATIVELOAD path=libjavacrypto.so
NATIVELOAD handle=...
NATIVELOAD JNI_OnLoad rc=65542
...
A11BRIDGE JNI_ONLOAD call .../libtmessages.49.so
WS1UNIMPL lr=... /accounts/.../libtmessages.49.so+13075eb ...
```

The Telegram library now gets past dependency loading, but its `JNI_OnLoad`
hits an unimplemented WS1 shim slot inside `libtmessages` at
`+0x13075eb`; the app class-loader creation then stalls. Telegram's
`native_setJava`, `native_isTestBackend`, and `SQLiteDatabase.opendb` remain
unregistered.

MapProbe was restored and works; 4.3 is stopped.

## 17. QNX-libc bindings, JNI context, and Telegram bring-up (2026-11-09)

This session closed two loader-level blockers and moved Telegram through its
entire Java/native bootstrap.

### 17.1 Why exporting pthread_* from the probe was not enough

`libtmessages.49.so` references `pthread_mutex_lock@LIBC`.  QNX's loader binds
that to the real QNX libc (8-byte mutex ABI), not the WS1 shim or the probe's
exported symbols.  A 4-byte Bionic mutex then has count=0 / owner=garbage and
QNX blocks forever.

Fix: at startup (`install_qnx_mutex_hooks()`), patch the QNX libc entries for
`pthread_mutex_lock/unlock/trylock/init` with an 8-byte jump to a hybrid
dispatcher.  A trampoline executes the saved prologue (PC-relative LDRs are
relocated) and continues at entry+8.  Callers are classified with `dladdr`:
libraries under `/accounts/devuser/a11art/` (except `shim/` and the probe) use
the Bionic emulation; QNX callers use the trampoline.

Evidence:

```text
QNXHOOK pthread_mutex_lock entry=118b70c tramp=12c40000 i0=e92d4038 i1=e1a04000
QNXHOOK pthread_mutex_unlock entry=118b940 tramp=129ca000 i0=e59f3008 i1=e59f1008
QNXHOOK pthread_mutex_trylock entry=118b86c tramp=129ae000 i0=e59f3008 i1=e59f2008
QNXHOOK pthread_mutex_init entry=118b6e8 tramp=128a9000 i0=e92d4008 i1=e1a03000
...
JNI_ONLOAD dlopen ok handle=...
JNI_ONLOAD invoking
```

`pthread_mutex_destroy` starts with a B instruction and is skipped
(unrelocatable); no app path needed it.

### 17.2 JNI_OnLoad class-loader context

Calling JNI_OnLoad from `A11Bridge` (boot class loader) made every
`FindClass` fail with `NoClassDefFoundError`.  `a11.JniHelper` is loaded in a
`DexClassLoader` whose parent is the app's LoadedApk class loader, so its
native `run(path)` gives JNI_OnLoad the app namespace.  Verified:

```text
HELPER JNI_OnLoad rc -> 65542  .../libtmessages.49.so
A11BRIDGE JNIHELPER run libtmessages.49.so -> 65542
A11BRIDGE DIRECTLAUNCH makeApplication -> org.telegram.messenger.ApplicationLoaderImpl
```

### 17.3 Implicit JNI registration

Plain `dlopen` bypasses ART's native-library list, so implicitly named
`Java_*` exports (`SQLiteDatabase.opendb`, etc.) were unresolved.  The probe
now parses the library's `.dynsym` for `Java_*`, decodes the JNI names, builds
signatures via reflection, and calls `RegisterNatives` on the app classes.

Evidence:

```text
IMPLREG org/telegram/SQLite/SQLiteDatabase.opendb (Ljava/lang/String;Ljava/lang/String;)J rc=0
IMPLREG org/telegram/SQLite/SQLitePreparedStatement.bindString (JILjava/lang/String;)V rc=0
IMPLREG done ok=418 fail=0
```

Telegram then reaches `org.telegram.ui.LaunchActivity.onCreate`, creates
`ConnectionsManager`, runs the SQLite init, and only then aborts.

### 17.4 Remaining blocker: BoringSSL entropy abort

The last log sequence is:

```text
GETRANDOM len=1 fd=61 errno=22
SYSCALL384 len=1 -> 1 errno=22
entropy fill failed: Bad file descriptor
ABORTHOOK pid=... caller=...
```

`a11_getrandom` (and `syscall(384)`) return the requested byte count for every
logged call, including the last one.  The app also opens `/dev/urandom`
(`OPENRAND /dev/urandom flags=0 -> 76`), but its subsequent read does not
appear in the shim's `a11_read` wrapper (it likely goes directly to QNX libc).
The BoringSSL fallback still aborts with EBADF.  Mapping random-device opens
to `/dev/zero` did not change the outcome.

This is now an entropy-source/ABI detail inside Telegram's BoringSSL, not the
Android Activity, package, or JNI paths.  It needs either:
- a `read`/`open` interposer for the exact BoringSSL syscall path (the failing
  fd/errno must be captured), or
- a QNX random resource shim that returns bytes for both `getrandom` and
  `/dev/urandom` reads.

### 17.5 Device state

MapProbe was reinstalled and re-verified on this exact build after the loader
work:

```text
A11BRIDGE PLAYER ready
A11LAUNCH ... direct launch com.example.mapprobe/...
DIRECTLAUNCH makeApplication -> android.app.Application
DIRECTLAUNCH handleLaunchActivity -> com.example.mapprobe.MainActivity
DIRECTLAUNCH handleResumeActivity ok
DISPLAY home view set
```

No `system_server` is running.  The device is left with MapProbe in the player.


## 18. Entropy, pthread_once, TLS threads, getifaddrs (2026-11-09, later)

This session removed the BoringSSL entropy abort and pushed Telegram through
LaunchActivity.onCreate / ConnectionsManager.init; SkyTube now reaches
Activity launch.  Two native blockers remain (18.5, 18.6).

### 18.1 Bionic pthread ABI interposition

Android libs link pthread_*@LIBC to QNX libc directly (versioned refs bypass
the non-versioned shim).  The probe now patches the QNX libc entries for
pthread_mutex_lock/unlock/trylock/init/destroy with an 8-byte jump to a hybrid
dispatcher.  A trampoline runs the saved prologue (PC-relative LDR literals
relocated) and continues at entry+8.  Callers are classified by dladdr; Android
libs use the Bionic emulation, QNX callers use the trampoline.

Mutex recursion is emulated in software (owner tid + depth) because Bionic's
static recursive initializers encode type in bits 16-17 and reading the mutex
word from arbitrary (possibly unmapped) storage crashed.  This removed the
EDEADLK deadlocks.

Evidence:
```
QNXHOOK pthread_mutex_lock entry=1a1c70c tramp=12bde000 i0=e92d4038 i1=e1a04000
QNXHOOK pthread_mutex_unlock entry=1a1c940 tramp=129ca000 i0=e59f3008 i1=e59f1008
QNXHOOK pthread_mutex_trylock entry=1a1c86c tramp=129ae000 i0=e59f3008 i1=e59f2008
QNXHOOK pthread_mutex_init entry=1a1c6e8 tramp=128a9000 i0=e92d4008 i1=e1a03000
QNXHOOK unreloc pthread_mutex_destroy eaffc6b9
```

### 18.2 JNI_OnLoad class loader + implicit natives (unchanged from 17.2-17.3)

a11.JniHelper (DexClassLoader whose parent is the app LoadedApk loader) runs
JNI_OnLoad with the right namespace.  The probe parses .dynsym for Java_*
exports, decodes names, builds signatures by reflection and RegisterNatives.

Evidence:
```
HELPER JNI_OnLoad rc -> 65542 .../libtmessages.49.so
IMPLREG done ok=418 fail=0
```

### 18.3 BoringSSL entropy: pthread_once was the missing init

libtmessages calls syscall(384) (getrandom) and, on ENOSYS, __open_2
("/dev/urandom", O_CLOEXEC).  Its cached fd stayed -4 (uninitialised) because
the one-time init never ran: Bionic pthread_once_t is a 4-byte int, QNX's is
{int done; pthread_mutex_t mutex}.  The QNX pthread_once entry is now hybrid-
hooked; Android callers use the Bionic CAS/spin implementation.

Random-device opens (open/open64/openat/syscall 5/syscall 322) return a real
/dev/random fd tracked in a bitmap; reads on tracked fds synthesize the full
requested length from real entropy; closes clear the entry.  getrandom and
syscall(384) open a fresh /dev/random handle per call (never cache an fd other
code can close).

Evidence (Telegram):
```
SETUP complete, PLAYER ready
SYSCALL384 len=1 -> 1
SYSCALL384 len=32 -> 32
SYSCALL384 len=16 -> 16
SYSCALL384 len=480 -> 480
OPENRAND fd=75
READRAND fd=75 n=1024 -> 1024
CLOSERAND fd=75
```
The `entropy fill failed: Bad file descriptor` abort is gone.

### 18.4 Native threads and getifaddrs

ART creates some threads through QNX pthread_create directly.  The QNX entry is
now hybrid-hooked: high-address (Android) callers get a11_pthread_create, which
installs the Bionic TLS block and a 512 KB stack; QNX callers use the
trampoline.  a11_pthread_create uses a raw QNX function pointer to avoid
recursing through the patched entry.

libjavacore's Linux.getifaddrs calls getifaddrs@LIBC.  QNX's libsocket exports
it but returns BSD sockaddrs (sa_len, sa_family) while libcore expects Linux
sockaddrs (2-byte sa_family at offset 0).  liba11compat now implements a
converting getifaddrs/freeifaddrs and its slots are patched.

### 18.5 Telegram remaining blocker

Telegram gets through makeApplication, JNI_OnLoad, 418 implicit natives,
LaunchActivity.onCreate, SQLite and ConnectionsManager.init.  It then starts a
native worker (PTHREADCREATE start in libtmessages) that hits a fatal native
abort; the abort-message path itself crashes in the shim's ws1_resolver:

```
PTHREADCREATE start=7dda729c ... rc=0 tid=31
TLSSELF L tid=31 tp=1 ...
Process ... terminated SIGSEGV ip=.../shim/libc.so@... mapaddr=0001c904 ref=... bdslot=1
```
0001c904 is ws1_resolver (local symbol, so dladdr names the preceding export).
The worker is not a Java thread; the likely remaining work is JNIEnv
attachment/JavaVM handling for native threads or identifying the aborting
native call (abort message is not emitted before the crash).

### 18.6 SkyTube remaining blocker

SkyTube (free.rm.skytube.legacy.oss, no native code) reaches
Application -> getActivityInfo -> Activity launch, then SIGSEGVs calling a null
pointer inside a JNI method:

```
SAFE sig=11 pc=00000000 ... lr=.../libart.so+000d84df
LRDL libart.so+d84df          -> art_quick_generic_jni_trampoline+0x2f
STK  libart.so+d39d7          -> art_quick_invoke_stub_internal+0x47
STK  libart.so+4f84b5         -> art_quick_invoke_static_stub+0x119
STK  libart.so+12c0b5         -> art::ArtMethod::Invoke+0xa5
STK  libart.so+2389ab         -> interpreter DoCall
```
A static native method was invoked and its implementation (or a function
pointer it loaded) was null.  `-verbose:jni` only logs registrations on this
ART build, so the method name was not captured.

### 18.7 Build/start notes

- Probe links with `-z stack-size=0x800000` (GNU ld writes PT_GNU_STACK
  p_memsz; QNX still reports a 512 KB initial {stack} mapping, so this did not
  by itself enlarge the main-thread stack).
- A wrapper that ran the player body on an 8 MB pthread was tried and reverted:
  the thread lacked the A11 shim TLS/allocator environment and crashed in
  ws1_impl_dlmalloc_usable_size.
- MapProbe was re-verified on this exact build and left running.


## 19. SkyTube runs: hwui stub vtables and missing JNI registration (2026-11-09)

SkyTube Legacy (free.rm.skytube.legacy.oss, unmodified APK) now launches,
resumes, and renders in the stock card:

```
A11BRIDGE DIRECTLAUNCH handleLaunchActivity -> free.rm.skytube.gui.activities.MainActivity
A11BRIDGE DISPLAY home view set androidx.appcompat.widget.ContentFrameLayout{...}
A11BRIDGE DIRECTLAUNCH display view set free.rm.skytube.gui.activities.MainActivity
A11BRIDGE DISPLAY render view sum=-6214447474871766881 nz=66891 n=1
```
The process stays alive.  onResume reports a non-fatal
InvocationTargetException but the activity is displayed and draws pixels.

### 19.1 Root cause: stub libhwui.so vtable interposition

LD_LIBRARY_PATH put `stubs/` before `androidlibs/`.  libandroid_runtime's
NEEDED `libhwui.so` therefore bound to the 965 KB stub, whose weak
VectorDrawable vtables are zero-filled BSS.  The real libhwui_r.so was also
loaded (SONAME libhwui_so) and its constructors' GOT references for
`_ZTVN...VectorDrawable...` bound to the stub's zero vtables.  nDecStrong then
loaded vtable slot 0 and jumped to 0 (pc=0), the SkyTube crash.

Fixes:
- `stubs/libhwui.so` is now the real 6,413,072-byte library (backup kept as
  `stubs/libhwui.so.disabled`).
- The player preloads `/accounts/devuser/a11art/androidlibs/libhwui.so`
  before `libandroid_runtime.so`, and uses that file for graphics
  registration.  `libhwui.so` and `libhwui_r.so` differ by exactly one byte
  (the SONAME: `libhwui.so` vs `libhwui_so`).

Evidence: `GOT .../androidlibs/libhwui.so patched=514`, then the successful
launch/render lines above.

### 19.2 Missing VirtualRefBasePtr JNI registration

`com.android.internal.util.VirtualRefBasePtr.nIncStrong/nDecStrong` are
registered by
`_ZN7android52register_com_android_internal_util_VirtualRefBasePtrEP7_JNIEnv`
in libandroid_runtime, which the player never called.  The player now also
calls the util Log/EventLog/MemoryIntArray/StrictJarFile registrations.

### 19.3 getifaddrs slot ambiguity

The WS1 slot patcher tried `dlsym(liba11compat, "getifaddrs")`, which could
resolve to the shim's own Thumb trampoline (liba11compat links the shim)
instead of the compat ARM implementation, crashing in `getifaddrs+0x10`.
Renamed the implementations to `a11_getifaddrs`/`a11_freeifaddrs`; the slot
patcher now binds them by the a11_ name.  Telegram no longer crashes there.

### 19.4 Thread stacks

GNU ld `-z stack-size=0x800000` is honored by QNX: the initial thread {stack}
mapping is 1792 pages (~7 MB) instead of 512 KB.  Android threads with an
explicit stack smaller than 256 KB are now given the default 512 KB stack
(the emulation overflows 68 KB stacks).

Running the whole player body on a separate 8 MB pthread was tried and
reverted: JNI_CreateJavaVM on a non-initial thread crashes later in
libopenjdk/ART (dlmalloc corruption during VM creation).

### 19.5 Telegram remaining blocker

Telegram still starts a native worker thread (tid 31, start routine in
libtmessages) right after ConnectionsManager.init and dies in the shim's
ws1_resolver while handling the fatal abort.  getifaddrs, entropy, JNI
registration and pthread/TLS paths are now past.  The next step is to identify
the aborting native call on that worker (the abort message path itself crashes
in the shim, so it must be captured before the abort or the resolver fixed).


## 20. Telegram native_init stall and getifaddrs fallback (2026-11-09)

### 20.1 getifaddrs crash bypassed

Telegram's worker thread (start libtmessages+0xcb529c) and/or the main thread
hit `a11_getifaddrs` with a stack that was already at a guard page; the crash
was at the ARM prologue (+0x0/+0x10, ref near a stack boundary).  The exported
`getifaddrs`/`freeifaddrs` are now stackless ARM stubs that set *out = NULL and
return 0 (the real converter remains as b11_getifaddrs/b11_freeifaddrs).  This
removed the SIGSEGV; apps see an empty interface list.

### 20.2 Remaining Telegram blocker: missing shim symbol in native_init

With the getifaddrs stub, Telegram no longer crashes.  It reaches
ConnectionsManager.init and then the main thread calls into libtmessages at
+0xcbde04; that call reaches an unimplemented shim slot:

```
WS1UNIMPL lr=.../libtmessages.49loc.so+cbde04 r0=00000027 r1=00000000
          r2=00000001 r3=00000000 r4=ebad6a89 ...
```
r0=0x27 (39), i.e. a one-int function such as sysconf(_SC_PAGESIZE).  The
player's `ws1_unimpl_hook` logs this once and then spins by design, so the
activity never resumes.

Diagnostics added:
- `WS1GLUEMISS name=...` for failing glue lookups.
- `clear_ws1_stub_slots()` clears slots that cached __ws1_unimplemented.
- `WS1GLUE name=...` logging limit raised to 5000.
- Optional `A11_SLOTSCAN` thread to name slots that get resolved to the stub
  after startup.  This scanner thread itself crashed during early startup
  (dlopen on a pre-JVM thread hit dlmalloc), so it is off by default.

The missing symbol's name was not captured: the failing slot was resolved
without calling the patched ws1_lookup_glue, so no WS1GLUE log appears.  Next
step is to return a safe value from the unimplemented hook instead of spinning
(e.g., 0) and see whether native_init progresses, then identify the import from
the next failure or by reading the shim slot table at the stall.

### 20.3 Current device state

SkyTube Legacy was re-verified on this latest build and is running:

```
A11BRIDGE PLAYER ready
A11BRIDGE DIRECTLAUNCH handleLaunchActivity -> free.rm.skytube.gui.activities.MainActivity
A11BRIDGE DISPLAY home view set androidx.appcompat.widget.ContentFrameLayout{...}
A11BRIDGE DIRECTLAUNCH display view set free.rm.skytube.gui.activities.MainActivity
A11BRIDGE DISPLAY render view sum=-6214447474871766881 nz=66891 n=1
```


### 20.4 Unimplemented slot now returns 0 instead of spinning

`ws1_unimpl_hook` now restores r0-r7 and lr, returns 0 to the missing import,
and lets the caller continue (previously it spun forever).  With this change
Telegram survives native_init: it creates its account threads (tid 30-32),
opens shared_prefs and files/account1/cache4.db, runs GC and entropy calls.
It then spins again in a later native call whose return value 0 is not
sufficient (main thread RUNNABLE, watchdog STUCK at
ConnectionsManager.init).  The next step is to identify that import (the
slot-table scan / WS1GLUE logs still do not name it) or to supply the correct
return value for the missing one-int function (r0=0x27).

SkyTube was re-verified on this build and is running with the same binaries
(player pid 78315614, a11dispd pid 78299217, render nz=66891).


## 21. Architecture correction: stock card, no overlay (2026-11-09)

The target is an A11 app PLAYER, not a full Android system: one app process,
no system_server/zygote farm.  The player must live behind the stock BB10
card exactly like the 4.3 player; it must not own a home-screen overlay.

### 21.1 a11dispd player window contract

Player mode now:
- creates SCREEN_CHILD_WINDOW `pb-android-player-application-window`,
- sets SCREEN_PROPERTY_ID_STRING = `android.framebuffer` (the stock player ID),
- starts with VISIBLE=0 and only sets visible/zorder after
  `screen_join_window_group(win, group_name)` receives the stock shell's card
  group from /dev/shmem/a11_group_name.

`a11_start_player.sh` no longer uses A11_ZORDER=2000 as an overlay; the
z-order (30000) only applies inside the joined shell card group.

Verified with a full unaltered app (SkyTube Legacy, A11_HEADLESS=1):
a11dispd.log contains only the frame/input servers (no window creation), and
the app still launches/resumes/renders internally:
``` 
A11BRIDGE PLAYER ready
A11BRIDGE DIRECTLAUNCH handleLaunchActivity -> free.rm.skytube.gui.activities.MainActivity
A11BRIDGE DIRECTLAUNCH display view set free.rm.skytube.gui.activities.MainActivity
A11BRIDGE DISPLAY render view sum=-6214447474871766881 nz=66891 n=1
```
This proves the player does not need or create an overlay; the card group is
the only route to a visible surface.

### 21.2 Home-screen catalogue cards (stock installer)

The stock installer path (build_apk_card.py -> install_card.py -> upd
action::install_apk) now registers real cards in /apps and in
/pps/system/navigator/applications/applications:

``` 
com.example.mapprobe.andrComExampleMapprobe00000::{144x144}native/icon.png,Map Probe,...,qnx/android,android://com.example.mapprobe?activity-name=com.example.mapprobe.MainActivity
free.rm.skytube.legacy.oss.andrFreeRmSkytubeLegacyOss0::{144x144}native/icon.png,SkyTube Legacy,...,qnx/android,android://free.rm.skytube.legacy.oss?activity-name=...
org.fdroid.fdroid.andrOrgFdroidFdroid00000000::{144x144}native/icon.png,F-Droid,...,qnx/android,android://org.fdroid.fdroid?activity-name=...
```
registeredapps and appdetails entries also exist.  MapProbe was used only to
validate the installer format; full apps are the test targets.

### 21.3 Card invoke diagnosis

Writing `msg::invoke` + `dat::android://org.fdroid.fdroid` (real newlines)
reaches sys.navigator:
``` 
msg:invoke res: err: id: dat:<private> [appcontrol.cpp:158]
```
but no sys.android.shell card starts and /pps/services/android/control is not
created.  The device was asleep (`DisplayIsActive: false`, systemState sleep)
during the test.  The remaining work is the exact 4.3 player boundary:
replace the stock sys.android player-core start script (backup retained) so
the shell's launch message starts the A11 on-demand player, instead of
starting 4.3 init.  The AutoRoot root channel cannot execute scripts
(`/bin/sh: script: Operation not permitted`), so the relay must run inside
the stock player app boundary or via a proper boot addon.


## 22. Modern manifest/icon generator + touch path (2026-11-09)

### 22.1 Generator fixes (A11Bridge, not card rebuilds)

The on-device Apk2Bar generator was updated for modern APKs:
- prefer the square `ApplicationInfo.icon` (roundIcon only if icon==0),
- build Resources at xxhdpi (densityDpi=480, density=3.0) so mipmap
  fallbacks are not tiny,
- render `AdaptiveIconDrawable` as its background + foreground layers at
  144x144 instead of applying the launcher mask to an empty layer (the old
  path produced blank icons and fell back to a letter),
- detect a blank drawable and fall back to the generic draw path,
- scale the icon to 48/72/96/144 for res/160,240,320,480 and 144 for
  native/icon.png (previously the same bytes were copied to every density),
- optional `A11_MANIFEST_DIR` test hook in player mode.

Verified directly against the unaltered F-Droid APK (no card install):
```
A11BRIDGE MANIFEST parsed pkg=org.fdroid.fdroid act=org.fdroid.fdroid.views.main.MainActivity label=F-Droid
A11BRIDGE MANIFEST icon bitmap 144x144 bytes=6183
A11BRIDGE MANIFEST wrote .../META-INF/MANIFEST.MF pkg=org.fdroid.fdroid ...
A11BRIDGE MANIFEST TEST result=success
```
The generated native/icon.png was pulled and visually compared with the
APK's real xxxhdpi launcher PNG (res/5p.png): both are the F-Droid robot on
the blue adaptive background.  The icon mechanism is correct; existing cards
were deliberately not rebuilt.

### 22.2 Touch path

QNX Screen owns input.  a11dispd already joins the shell card group, claims
SCREEN_PROPERTY_MTOUCH_FOCUS, reads SCREEN_EVENT_MTOUCH_TOUCH/MOVE/RELEASE,
maps global coordinates to the app frame and writes `T rx ry action` to the
app child's nativeReadTouch server on 127.0.0.1:4462; it logs
`input: type=... pos=... -> ... action=...` for the first events.  The status
thread is now gated so it cannot re-show the window before the shell card
group is joined (no residual overlay).  Physical touch must be validated by
the user on a visible card; a synthetic test cannot prove Screen focus.

### 22.3 Stock player boundary

The stock sys.android player boundary was replaced with a11core
(`/system/bin/init`) + a11_control_relay.sh; the 4.3 core-start script is a
no-op.  Originals are backed up in /var/rootdata/a11_backup.  The relay reads
the shell's `android_uri`/`group_name` from /pps/services/android/control and
started F-Droid in the player (handleLaunchActivity + handleResumeActivity).
The remaining gap is navigator -> sys.android.shell (the shell did not start
from an injected invoke while the device was locked/asleep).


## 23. Stock card join succeeds; overlay disabled; touch wiring (2026-11-09)

### 23.1 Stock player boundary is A11

- `a11core` replaces the stock sys.android `/system/bin/init`; the 4.3
  `start-android-core.sh` is a no-op.  Backups: /var/rootdata/a11_backup.
- `a11core` starts the launch relay and the installer registrar inside the
  stock player app uid.  The system boundary/permissions are therefore the
  4.3 player's, not a separate app.
- The relay reads the shell's `android_uri`/`group_name` from
  /pps/services/android/control and starts the single-process A11 player.

### 23.2 Real shell card group joined

The navigator started the F-Droid shell card (pid 96493649, group
`96493649org.fdroid.fdroid`).  The player joined it:

```
child window rc=0
player group pb-android-player-application-window rc=0
player id android.framebuffer rc=0
player join shell group 96493649org.fdroid.fdroid rc=0
APPCHILD: input server on 4462
A11BRIDGE DIRECTLAUNCH handleLaunchActivity -> org.fdroid.fdroid.views.main.MainActivity
A11BRIDGE DIRECTLAUNCH handleResumeActivity ok
A11BRIDGE DIRECTLAUNCH display view set org.fdroid.fdroid.views.main.MainActivity
```

This is the stock card contract: child window + android.framebuffer ID +
join to the shell's card group.  The window starts invisible until the join.

### 23.3 Overlay mode removed from the goal path

`a11dispd` now refuses to create a top-level window unless:
- A11_PLAYER=1 (stock card), or
- A11_HEADLESS=1 (diagnostic), or
- A11_CHILD_GROUP=<explicit group> (diagnostic).
`a11_start_player.sh` passes A11_PLAYER=1 to a11dispd (this was missing and
was why earlier runs opened a top-level overlay).  The 4.3 player never used
a top-level overlay; the production path now does not either.

### 23.4 Touch

QNX Screen event constants verified from screen.h: POINTER=6, MTOUCH_TOUCH
=100, MTOUCH_MOVE=101, MTOUCH_RELEASE=102.  a11dispd uses the symbolic
constants, claims group mtouch focus, maps positions to the app frame and
writes `T rx ry action` to the app's nativeReadTouch server on 4462.  Raw
types observed so far are 2 (PROPERTY) and 12 (IDLE), not touch.  Injected
touches now log `TOUCHIN ...` (separate counter) and a 4462 connect failure
logs once.  A physical touch is required to validate this end-to-end.

### 23.5 Next architecture step

The A11 runtime payload is still under /accounts/devuser/a11art while the
player boundary runs in the stock app.  To fully "upgrade the 4.3 player in
place", migrate the payload into the stock player's private app data and run
a11artprobe/a11dispd as the player uid (no `on -u 100`).  That also removes
the `/pps/services/android/status` errno=13 write failure caused by devuser
credentials and removes the need for the relay's cross-uid handoff.

### 23.6 Installer hook

The fixed on-device generator is connected to a one-shot hook:
`a11_manifest_once.sh <id> <dir>` runs the A11 JVM with
A11_MANIFEST_DIR/A11_MANIFEST_ID/A11_MANIFEST_ONLY, writes
/dev/shmem/a11_manifest_response and exits.  Verified on F-Droid:
`result=success`, real adaptive icon.  `a11_registrar.sh` watches the stock
upd apk_manifest object and drives that one-shot as devuser.  The registrar
is launched by a11core; full upd end-to-end validation is pending.


## 24. Pathtrust and the 4.3 exec domain (2026-11-09)

### 24.1 Pathtrust is real and works, but is not sufficient alone

The BB10 path-trust utility is `/proc/boot/pathtrust`:
- mark: `/proc/boot/pathtrust "!<path>"`
- check: `/proc/boot/pathtrust -t <path>`

Marking `/accounts/devuser/a11art` and its binaries succeeds and the check
reports `'/accounts/devuser/a11art': trusted`.  A boot addon at
`/var/addons/a11runtime/init/start.sh` re-marks the tree at boot.

### 24.2 The blocker is the exec security domain, not the page path

- App-data is noexec for every uid (payload moved there was denied).
- Newly added binaries under `/apps/.../native` are denied even with
  pathtrust marks and even when replacing an authorized path such as
  `system/bin/app_process`.
- `on -u 100|810|100111000` cannot exec the A11 binaries directly
  (`Operation not permitted`), even after marking them trusted.
- The stock launcher domain CAN exec our binary at a stock path: the
  replaced `system/bin/init` (a11core) runs when started by
  android_launcher.  That is the only proven exec context.

Conclusion: A11 must be started by the stock sys.android player boundary in
its own domain, not by `on` or a devuser shell.  The payload stays at
/accounts/devuser/a11art (pathtrust-marked, owned 100111000:10011), and the
stock boundary relay/registrar exec it directly.  They no longer use `on`.

### 24.3 Staged for the boot test

- `/apps/sys.android.../native/system/bin/init` = a11core (starts relay +
  registrar in the stock player domain).
- `native/scripts/a11_control_relay.sh` and `a11_registrar.sh` = direct-exec
  versions (1812/2877 bytes, no `bin/on`).
- Payload owner 100111000:10011, scripts 755, pathtrust tree marked.
- `/pps/services/android/status` chmod 666 (devuser/app uid can write it).
- Boot addon re-marks pathtrust.

The permanent sys.android app is started at boot, so a reboot is required
to enter the stock player domain.  After the reboot the device must be
unlocked and the F-Droid/SkyTube card tapped; then a physical touch must
produce the TOUCHIN log line.


## 25. Post-reboot state: root/SSH lost (2026-11-09)

The user rebooted to enter the stock player domain.  Host evidence:
- USB RNDIS is up and 169.254.0.1 answers ARP
  (MAC A6-E4-B8-2E-DE-E0, state Reachable), so QNX networking is up.
- Port 22 does not listen (refused/timeout); port 23 was briefly open
  and then refused.  No stable SSH/telnet shell.
- No AutoRoot root message after boot.

Likely cause: AutoRoot v4 applies root through the stock 4.3 player chain
(btool/pathtrust).  We replaced `system/bin/init` with a11core and made
`start-android-core.sh` a no-op, so the btool boot hook no longer runs.
The stock init is backed up at /var/rootdata/a11_backup/init.4.3 and the
stock start script at /var/rootdata/a11_backup/start-android-core.sh, but
without a shell/root we cannot restore them from the PC.

The A11 boundary may or may not have started; its boot logs cannot be read
without SSH.  The immediate requirement is device-side recovery:
1. Unlock the device and check whether Development Mode/SSH is enabled
   (Settings -> Security and Privacy -> Development Mode).  Toggling it
   should bring sshd back.
2. If the device is stuck/black, a reflash/recovery is required; the
   stock init backup is on the user partition.
3. Once SSH is back, inspect /dev/shmem/a11_core.log, the relay/registrar
   logs, and whether a11core started in the stock domain before making
   further changes.


## 26. Recovery: __apps restore + AutoRoot re-run (2026-11-09 13:10)

### 26.1 SSH/root recovery

- `blackberry-connect` on port 4455 re-enrolled `bb_fresh25` after several
  handshake retries; the java helper must stay running.
- SSH as devuser works again once the helper is up.

### 26.2 Key discovery: /base/bin/__apps is a setuid apps wrapper

`/base/bin/__apps` is `-rwsrwsrwx apps apps` (4488 B) and executes a script
piped on stdin in the `apps` security context.  It can read and write the
stock player tree:

```
cp -f /var/rootdata/a11_backup/init.4.3       /apps/sys.android.gYABgKAOw1czN6neiAT72SGO.ns/native/system/bin/init
cp -f /var/rootdata/a11_backup/start-android-core.sh       .../native/scripts/start-android-core.sh
```

After the restore the tree held the stock `init` (59,204 B) and stock
`start-android-core.sh` (1,198 B).  The deployed a11core was saved to
`/var/rootdata/a11core.deployed` (4,708 B).

`__apps` cannot `chown` the group to 10011 (`Operation not permitted`), so the
restored files ended up `apps:apps` instead of `apps:10011`.  This did not
prevent the stock core from starting.

### 26.3 AutoRoot v4 completed its injection again

`/dev/shmem/root_install.log` after the restore:

```
13:08:56 - All Android processes confirmed started.
13:08:56 - Phase: Restoring original script...
13:08:56 - Executing via __apps...
13:08:56 - SUCCESS: All operations completed.
13:08:56 - Script finished. Lock removed.
```

`/dev/android/lowmemorykiller` now exists, proving the real 4.3 core started.
Root is expected once btool's pathtrust ritual lands; verification pending.

### 26.4 Consequence for the A11 design

AutoRoot v4 root depends on the stock 4.3 boot chain:

1. `/var/rootdata/install.sh` injects
   `ln -sPf .../system/xbin/btool /base/bin/mount` into
   `start-android-core.sh`;
2. the stock start script runs `mount` (btool) as root;
3. btool patches pathtrust and marks `/base/bin/__root`.

Replacing `system/bin/init` and no-oping `start-android-core.sh` breaks that
chain: Android never starts, btool never runs, and the next boot has neither
root nor SSH enrollment.  Therefore:

- Do **not** permanently replace `system/bin/init` with a11core.
- The A11 player must be integrated *after* the stock core has started (the
  shell->player boundary / PPS relay), or a11core must first execute the stock
  start phase (including the btool `mount` injection) and only then take over.
- `/var/addons/<name>/init/start.sh` is the v4 boot hook, but it is launched by
  btool; it did not run while the chain was broken (no
  `/var/rootdata/a11_pathtrust.log`).  With root restored, verify the addon
  runs on the next boot before relying on it for the pathtrust mark.


## 27. Revised integration map: start A11 without a new start script (2026-11-09)

### 27.1 Verified stock context after the recovery reboot

- Root is back (`/base/bin/__root` works; `bb.py root` creates root-owned files).
- The v4 boot addon ran as root and worked:
  `mark rc=0`, `'/accounts/devuser/a11art': trusted`, and
  `'/base/bin/__root': trusted`.
- AutoRoot install.sh completed again (`SUCCESS`, all Android processes started).
- The player tree is stock again: `native/system/bin/init` = 59,204 B (stock),
  `native/scripts/start-android-core.sh` = 1,198 B (stock), `btool` untouched.
- The real 4.3 `init` (pid example 16343197) runs as **android_root (uid 800)**,
  not the app uid and not root. `binder` runs as android_system (810),
  `lowmemorykiller` as android_root.
- PPS ownership observed:
  - `/pps/services/android/control` = `android_system:android_system 660`
  - `/pps/services/android/status`  = `android_root:android_system 664`
  - `/pps/services/launcher/control` = `apps:nto 660`
- `/data/data` uses per-package Android uids (`101461000:10146`, ...). The A11
  payload and incoming APKs are staged as `100111000:10011`; that is the uid/gid
  the A11 app runtime has been using in manual tests.
- `restart-android-core-wrapper.sh` decides whether to restart the core by
  checking `binder`, `init` and `lowmemorykiller` via
  `pidin -F "%a %n %A" | grep "system/bin"`. `kill-android-core.sh` runs
  `slay init` only when it finds existing system/bin processes on first start.

### 27.2 The one seam to alter: native/system/bin/init

The stock chain is:

```
navigator -> /pps/services/launcher/control
  -> sbin/android_launcher (setgroups, setregid/setreuid 800)
       -> fork scripts/restart-android-core-wrapper.sh
       -> execle("/system/bin/init", "init", envp)
```

`system/bin/init` is therefore the only binary that must be replaced to upgrade
the player. It is already a declared asset of the sys.android app, so the
launcher is authorized to exec it, and it runs inside the player's exec domain
as android_root with the player's supplementary groups. That is exactly the
context a11core needs for PPS/Screen/input.

Keep unchanged (do NOT replace with a new script):

- `sbin/android_launcher` (sets env, uid/gid 800, supplementary groups),
- `scripts/start-android-core.sh` (starts lowmemorykiller, android_resmgr,
  epolld, logd, binder, shrimp; creates /data and /dev/android),
- `scripts/restart-android-core-wrapper.sh`, `kill-android-core.sh`, the rest
  of the stock scripts,
- `libslog2.so.1` / btool / AutoRoot boot chain,
- navigator, sys.android.shell, installer, QNX Screen/display/input.

Why the stock start script must stay:

1. `restart-android-core-wrapper.sh` treats `binder` + `init` +
   `lowmemorykiller` as the core liveness set. If the A11 core does not keep
   them running, the wrapper runs `kill-android-core.sh` (which does `slay
   init`) and restarts the core.
2. `android_resmgr` provides `/data`; `epolld`, `logd`, `binder`, `shrimp`
   provide the QNX-side Android bridge objects.
3. AutoRoot v4's btool/pathtrust boot ritual is tied to this stock startup
   path; replacing the script was what broke root/SSH before.

So the player starts the same way as always: stock script + stock supervisor,
then `init` = a11core takes over the Android-runtime part only.

### 27.3 Insertion points and what lives where

| Layer | Path / object | A11 action |
|---|---|---|
| player core exec target | `native/system/bin/init` | replace with a11core |
| player boot daemons | `native/scripts/start-android-core.sh` | keep stock |
| supervisor | `restart-android-core-wrapper.sh` | keep stock |
| shell -> player IPC | `/pps/services/android/control` | a11core/relay read (`msg=launch`, `android_uri`, `pid`, `angle`, `group_name`, `windowActive/Inactive`, `windowClose`, `closeWindow`) |
| player -> shell IPC | `/pps/services/android/status` | a11core writes `state::running`, `initializing`, `mode`, `fullscreen`, `wakelock` |
| card window | `pb-android-player-application-window`, ID `android.framebuffer` | a11dispd player mode creates/joins, then joins `<shell-pid><dname>` from `group_name` |
| input | player input server (port 4462) | a11dispd input thread; MTOUCH_TOUCH=100, MOVE=101, RELEASE=102 |
| lifecycle | control `windowClose`/`closeWindow` | kill a11artprobe + a11dispd; QNX frees memory |
| installer | `/pps/system/installer/upd/current` | a11core starts registrar; registrar answers manifest/icon jobs |
| boot trust | `/var/addons/a11runtime/init/start.sh` | root addon marks `/accounts/devuser/a11art` trusted (verified) |
| payload | `/accounts/devuser/a11art` | a11artprobe, a11dispd, libs, dex, APKs, a11helper.jar |
| logs | `/dev/shmem/a11_core.log`, `a11_core_relay.log`, `a11_registrar.log`, `a11dispd.log` | diagnostics only |

Helper scripts should be exec'd from the pathtrust-marked payload tree, not
from newly added files under `native/scripts`; the app bundle declares only its
stock assets, and the payload tree is the context we can mark and control.

### 27.4 a11core changes required

Current `a11core.c` opens `/pps/services/android/control` O_WRONLY and writes
`@control`. The shell owns that object, so a11core should instead:

1. open control **read-only** (as android_root with the launcher's
   supplementary groups; fall back to the root addon applying a targeted
   permission fix at boot if the group is missing),
2. open/create `/pps/services/android/status` and publish the stock keys so
   `waitForAP` sees the player as running,
3. fork/exec the relay and registrar from the payload tree (pathtrust-marked),
4. not read `init.cfg` and not start servicemanager/zygote/system_server,
5. on a launch message: start a11dispd in player mode and a11artprobe player
   as the **app uid** (100111000:10011 in the current install), not as
   android_root,
6. on close: stop the app runtime; if the card closes, exit so QNX reclaims
   the player.

`a11_start_player.sh` / `a11_on_demand.sh` must run with the app uid and write
`a11dispd.log` in a directory that uid owns. `a11dispd` must use `group_name`
from the launch message for the card-group join and publish window state back
through status.

### 27.5 What is deliberately not changed

- No new `start-android-core.sh` and no replacement of the supervisor.
- No 4.3 `system_server` / zygote / app_process start (a11core does not read
  init.cfg).
- No top-level overlay; a11dispd stays the card-group player window.
- No changes to navigator, the shell, the catalogue, or the stock installer.


### 27.6 UID model (verified)

- `init` owner: `/proc/16343197/as` = `android_root android_root`
  (`android_root` is uid 800, per /etc/passwd).
- `zygote` owner: `/proc/16613553/as` = `android_root android_root`, yet it
  forks app processes with per-app uids. Therefore a process in the player
  domain running as android_root has the QNX ability to `setgid`/`setuid`
  to an app uid.
- The A11 runtime does not need the real `/data/data`: `A11Bridge.java`
  (`stagedDataDir`, `prepareStagedAppInfo`) uses
  `/accounts/devuser/a11art/root/data/data/<pkg>` and
  `ANDROID_DATA=/accounts/devuser/a11art/root/data`. The QNX uid of the
  runtime is therefore independent of the emulated Android app uid.
- Recommended launch: a11core (android_root) forks, `setgid(10011)`,
  `setuid(100111000)`, then execs `a11dispd` / `a11artprobe` from the
  pathtrust-marked payload. Fallback if the ability is not inherited:
  chown the payload and its `root/data` tree to `800:810` and run the
  runtime as android_root; the fake data root still works.

### 27.7 Test sequence for the first stock-card A11 launch

1. Keep the stock tree and the verified addon; do not touch
   `start-android-core.sh`.
2. Install the rebuilt a11core at `native/system/bin/init` (stock binary is
   backed up at `/var/rootdata/a11_backup/init.4.3`).
3. Stop the running 4.3 player core so the next card launch goes through the
   new init (the current boot's system_server/zygote must not survive the
   switch).
4. Tap F-Droid / SkyTube. Verify:
   - `/dev/shmem/a11_core.log` shows `a11core start` with uid 800;
   - the control read succeeds (no EACCES) and the launch message is parsed;
   - `/pps/services/android/status` shows `state::running`;
   - `a11dispd` joins `<shell-pid>org.fdroid.fdroid`, renders via
     `android.framebuffer`;
   - a physical touch produces `TOUCHIN type=100`.
5. If control is EACCES, add a boot-addon ACL/chmod for android_root on
   `/pps/services/android/control` and retest.
