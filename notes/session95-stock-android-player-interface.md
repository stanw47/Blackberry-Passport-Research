# Session 95 - Stock Android Player interface (factory scripts/binaries)

This is the detailed map of the factory BB10 Android Player.  It explains why
the previous A11 attempt broke QNX settings/telephony/root: we replaced or
killed QNX-facing player components, not just the Android 4.3 runtime.

The factory scripts/binaries themselves are proprietary RIM/BlackBerry
artifacts.  They are kept locally for analysis under
`tools/a11-player/art/out/` (untracked); this note is our own analysis and
summarizes the commands/interfaces.  Do not publish the extracted RIM files.

## Stock baseline (reflashed, healthy)

- `sys.android` package: **BlackBerry Runtime 10.3.3.213**
  - QNX app, `run_native,permanent,hidden`, action `android_player`,
    `access_shared`.
  - Entry point: `native/sbin/android_launcher`.
  - Key assets: `system/lib/libandroidloader.so`, `libhwcwindow.so`,
    `libpowermanager.so`, plus the 4.3 Android system tree.
- `sys.android.shell` package: stock `navigatorshell` (42,776 bytes).
- Stock process snapshot: 243 processes, no A11.
  - QNX: `sys.navigator`, `launcher`, `backlight`, `powerman`, `power_brain`,
    `cellular-*`, `qct_rrm`, `phone`, `btool`/root.
  - Android core/player: `android_resmgr`, `servicemanager`, `zygote`,
    `system_server`, `drmserver`, `mediaserver`, `installd`, `keystore`,
    `logcat`, `adbd`.
- Stock launch snapshot: 264 processes after Amazon + Skytube.
  - `launcher` (9048193) -> two `sys.android.shell`/`navigatorshell`
    processes (24014985, 24580341).
  - `zygote` (15564837) -> `com.amazon.mShop.android` (24027274),
    `free.rm.skytube.legacy.oss` (24580345), plus other `app_process` apps.
  - `android_resmgr` (15483085) parent 1; `system_server` child of zygote.
- `pidin -F %a,%e,%N` gives pid,parent,name for the full tree.

## Factory player scripts

Located in `sys.android/native/scripts`.  Local copies:
`out/player_scripts.tar` and `out/player_scripts_extracted/`.

### android-player-cmd.sh

Sets the stock 4.3 Android environment and runs `$*`:

```sh
PATH=/system/sbin:/system/bin:/system/xbin:$PATH
LD_LIBRARY_PATH=/system/lib:$LD_LIBRARY_PATH
ANDROID_ROOT=/system
ANDROID_DATA=/data
EXTERNAL_STORAGE=/sdcard
ANDROID_PLAYER_HOME=/apps/sys.android.gYABgKAOw1czN6neiAT72SGO.ns/native
BOOTCLASSPATH=/system/framework/core.jar:...:framework.jar:...:services.jar:...
```

This is the 4.3 runtime environment wrapper.  An A11 player variant needs the
A11 root/apex/classpath equivalents, not these 4.3 paths.

### start-android-core.sh

Starts the QNX/Android core services, in order:

```sh
lowmemorykiller &
waitfor /dev/android/lowmemorykiller 20
android_resmgr &
waitfor /data 20
epolld &
waitfor /dev/android/epoll 20
logd &
waitfor /dev/log/main 20
waitfor /dev/log/system 20
binder &
waitfor /dev/binder 20
shrimp &
```

`shrimp` is explicitly non-critical.  `android_resmgr` is the QNX Android
resource manager; `binder`/`servicemanager` are the Android binder core;
`logd`/`lowmemorykiller`/`epolld` are Android kernel/service bridges.  This
script is intended to run **inside the Android Player**, not from a root shell.

### restart-android-core.sh / restart-android-core-wrapper.sh

- Health-check uses `pidin -F "%a %n %A"` for `system/bin`, `binder`, `init`,
  `lowmemorykiller`, excluding `system_server`.
- Restarts via `kill-android-core.sh` + `start-android-core.sh`.
- Marker `/tmp/android_core_started_by_player`.
- `restart-android-core-wrapper.sh` is called by the launcher, redirects
  output, and runs the restart script.

### launch-app.sh

The factory app-launch contract:

```sh
echo msg::invoke\ndat::android://$package > /pps/services/navigator/control
```

The BB10 navigator/launcher creates/activates the card.  This is the app icon
path; it does not need the 4.3 runtime to be replaced, only the player behind
it.

### launch-android.sh

Starts the Android Player app through the BB10 launcher:

```sh
echo msg::start_system\ndat::sys.android.gYABgKAOw1czN6neiAT72SGO.ns\n >> /pps/services/launcher/control
```

### stop-android.sh

Graceful core stop:

```sh
echo shrink:-16 > /dev/android/lowmemorykiller
```

This is the sanctioned stop.  It asks lowmemorykiller to shrink/kill
`system_server` and the app processes; it does not `slay` QNX navigator,
telephony, power, or btool.

### kill-android-apps.sh / kill-android-core.sh

- `kill-android-apps.sh`: kill `ps-android-apps.sh` app processes only.
- `kill-android-core.sh`: `slay init`, wait, then `kill -9` the process list
  from `ps-android-core.sh` (non-Java `system/bin`, `sbin/adbd`,
  `sbin/android_launcher`; Java `zygote`, `system_server`,
  `com.android.systemapps`, `systemui`, `phone`).
- These are the factory core stop helpers; they intentionally do not touch
  QNX `sys.navigator`/launcher/telephony/root.

### clean-android-core.sh / restore scripts

- `clean-android-core.sh`: kill core, remove
  `/accounts/1000/appdata/sys.android...`, `/accounts/1000/shared/misc/android`,
  `/tmp/android_core_started_by_player`, `/pps/services/android/status`; touch
  the player manifest to invalidate the launcher cache.  Destructive/reset use.
- `restore-callback.sh`/`restore-cleanup.sh`: B&R restore marker and
  dalvik/media DB cleanup.
- `ps-android-core.sh`/`ps-android-apps.sh`: exact core/app process lists;
  useful for mapping/tests.
- `ap-startup-peak-mem-usage.sh`, `capture-logs.py`, `logs_minimal.txt`,
  `ls-oom-adj.sh`: diagnostics.

## android_launcher boot flow

`native/sbin/android_launcher` strings show the QNX player bootstrap:

- Sets `ANDROID_DATA=/data`,
  `BOOTCLASSPATH=...4.3 jars...`,
  `ANDROID_PLAYER_HOME=/apps/%s/native`,
  `ANDROID_PLAYER_ARGS=%s`.
- Uses player system tree
  `/apps/sys.android.gYABgKAOw1czN6neiAT72SGO.ns/native/system`,
  `system/build.cfg`, `system/build.prop`.
- Reads `.../data/apdata/smp_disable`; may restrict Android to CPU 0.
- Forks the daemon launcher script:
  `.../native/scripts/restart-android-core-wrapper.sh`.
- Execs `/system/bin/init` (`exec init`).
- Runs an android process killer:
  - `/base/bin/echo "shrink:-20" > /dev/android/lowmemorykiller`
  - `/base/bin/slay -fQ init app_process`
  - `/base/bin/slay -fQ binder servicemanager bootanimation android_resmgr`
- Initializes `/pps/services/android/status?nopersist`:
  `[n]state::initializing`, `[n]fullscreen:b:false`.
- Creates `/pps/services/android/camera`.

So the player launcher is the QNX-side controller; the 4.3 runtime begins at
`/system/bin/init` -> `app_process` zygote/system_server.

## QNX/Android-facing player libraries

- `android_resmgr` (39,408 bytes): QNX ELF, links `libpps`, `libcutils`,
  `libbionic`, `libm_android`, `libsocket`; has `ResourceManager`,
  `qnx_uid_to_android`, `getAndroidPlayerGid`,
  `retainAndroidResmgrSystemCapabilities`; paths
  `/pps/services/carriermanager/config_status`, `/system/etc/amzn.apps.ref`,
  `Window`, `android_core`, `android_resmgr`.  It is the QNX Android resource
  manager/PPS/UID bridge, part of the factory core.
- `libandroidloader.so` (38,936): Android ELF loader/linker
  (`linker_init`, `linker_init_exe`, `android_update_LD_LIBRARY_PATH`,
  `bionic/host/androidloader/linker.c`).  The stock player uses it to load
  Android binaries; relevant to how an A11 init/app_process is launched.
- `libhwcwindow.so` (13,840): Android `HWCWindow` -> QNX `libscreen` bridge;
  `screen_get/set_window_property_*`, `makeInvisible`,
  `prepare(hwc_display_contents_1)`.  This is the QNX display/compositor
  bridge for Android surfaces.
- `libpowermanager.so` (13,752): Android `IPowerManager`/`BpPowerManager`
  binder proxy; acquire/releaseWakeLock.  QNX/Android power integration.
- Stock `navigatorshell` (42,776): links `libscreen`, `libpps`, EGL/GLES,
  `libimg`, PNG; strings:
  - `/pps/services/android/status?wait,delta`
  - `/pps/services/android/control?wait`
  - `/pps/services/navigator/control?wait`
  - `android_uri`, `_appURI`, `ANDROID_URI`,
    `Setting _appURI manually to %s since this is a card`
  - `windowActive`, `windowInactive`, `cardChildOpened`, `cardChildClosed`,
    `windowClose`, `closeWindow`, `windowAngle`, `screenshot`
  - `android.framebuffer`, `screen_join_window_group`,
    `screen_create_window_buffers`, `eglCreateWindowSurface`.
  The shell owns the QNX card/window/EGL surface and joins the Android
  framebuffer/window group; it talks to the player via PPS.

## Launch/card contract

1. App icon -> `launch-app.sh` -> `/pps/services/navigator/control`:
   `msg::invoke` + `dat::android://<package>`.
2. BB10 navigator/launcher starts the stock `sys.android.shell` card
   (`navigatorshell`) for that URI.
3. The shell reads `ANDROID_URI`/sets `_appURI`, creates the QNX card/window/
   EGL surface, joins the app window group (`android.framebuffer`), and
   writes `android_uri`/window events to `/pps/services/android/control`.
4. The Android Player (`sys.android`/`android_launcher`) starts the core,
   runs `init`/`app_process`, starts the app process via zygote, and the app
   renders through `libhwcwindow`/QNX screen into the card group.
5. The shell reads `/pps/services/android/status` and displays the card;
   input goes back through the shell/player.
6. `launch-android.sh` starts the player app via
   `/pps/services/launcher/control` (`msg::start_system`,
   `dat::sys.android...`).

## Boundary (corrected)

Keep QNX/BB10/QNX-facing:

- `sys.navigator`, `launcher`, BB10 UI/settings, app manager/icon DB.
- Stock `sys.android.shell`/`navigatorshell`, card/window/EGL/PPS/input.
- Stock `sys.android` player package, `android_launcher`, factory scripts,
  `android_resmgr`, `libandroidloader`, `libhwcwindow`, `libpowermanager`.
- QNX screen/display, power/backlight, telephony/SIM/radio, PPS, btool/root.

Replace Android 4.3 runtime:

- `/system/bin/init`, `app_process`/zygote/system_server,
  Android framework/PMS/AMS, app processes/APKs.
- The 4.3 boot classpath/environment in `android-player-cmd.sh`/launcher.
- `servicemanager`/`binder`/`bootanimation` are Android core; A11 uses its own
  fake/test binder and must not attach to the stock QNX `/dev/binder`.
- `android_resmgr`/`binder`/`logd`/`lowmemorykiller`/`epolld`/`shrimp` are
  factory core services; keep the QNX-facing ones and adapt A11 around them.
  The exact minimal set is an open question.

Do not use `slay system_server`/`zygote`/telephony/root or stop loops.  Use
the factory `stop-android.sh`/`launch-android.sh`/`launch-app.sh` and the
player's `restart-android-core` path.

## Previous overreach

- Replaced stock `navigatorshell` with a custom QNX shell.
- Killed 4.3 `system_server`/`zygote`/`systemapps`/`android_resmgr`/player and
  telephony/root-adjacent services.
- Used a stop loop and raw PPS `echo` writes.
- Result: card buffers failed at `usage rc=0` when the player/display core was
  stopped; cellular/SIM/root/brightness broke.  These are QNX-facing player
  components, not just the 4.3 runtime.

## Next experiment (minimal touch)

1. Do not modify anything yet.  Use factory scripts to validate:
   - `launch-app.sh <package>` / `launch-android.sh` starts the player.
   - `stop-android.sh` stops the Android core gracefully.
   - Confirm QNX navigator/telephony/root/brightness survive the core stop.
2. Create an **A11 player/core variant** behind the stock shell:
   - Keep `sys.android.shell`/navigatorshell, navigator/launcher,
     `android_resmgr`, `libhwcwindow`, `libpowermanager`, power/telephony/root.
   - Replace only the player's `/system/bin/init`/app_process/zygote/
     system_server/framework/classpath with A11 equivalents.
   - The A11 runtime must accept the navigator `msg::invoke`/`android_uri`
     contract and render into `android.framebuffer`/the shell's card group.
3. Test the A11 core with a simple app; verify SIM/cellular, brightness,
   root, and BB10 UI remain untouched.
4. Back up every player file/script before modification; restore via the
   factory scripts if needed.

## Local analysis artifacts (not committed)

```text
out/player_scripts.tar             102,400 bytes, 19 factory scripts
out/player_scripts_extracted/      extracted text scripts
out/stock_navigatorshell           42,776 bytes (stock shell)
out/player_android_launcher        18,056 bytes
out/player_android_resmgr          39,408 bytes
out/player_libandroidloader.so     38,936 bytes
out/player_libhwcwindow.so         13,840 bytes
out/player_libpowermanager.so      13,752 bytes
out/player_blackberry-tablet.xml   manifest
out/stock_baseline_ps.txt          243-process stock baseline
out/stock_apps_ps.txt              264-process after Amazon/Skytube
out/stock_apps_tree.txt            pid/parent/name tree
out/root_backup.tar                350,853,120 bytes (SHA-256 F747FE1D...356FD2)
```

## Open questions

- Exact `android_resmgr` PPS schema and `android.framebuffer` window-group
  creation/join protocol.
- Whether an A11 `app_process`/system_server can use the stock
  `libandroidloader`/`android_resmgr`/`libhwcwindow`/binder, or needs an A11
  equivalent that speaks the same QNX/PPS/display contract.
- Which factory core services (`binder`, `servicemanager`, `android_resmgr`,
  `logd`, `lowmemorykiller`, `epolld`, `shrimp`) must remain for QNX
  power/telephony/display, versus being replaceable with A11.
- How the stock shell/player passes input and lifecycle; the shell's
  `windowActive`/`cardChild*`/PPS messages are the likely seam.
- Power/backlight: `libpowermanager`/Android binder vs QNX `powerman`/
  `backlight`; the brightness fault must be separated from runtime changes.
