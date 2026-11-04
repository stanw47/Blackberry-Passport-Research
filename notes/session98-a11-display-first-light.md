# Session 98 - Android 11 first light on QNX

The A11 framework now boots to `PHASE_BOOT_COMPLETED`, launches
`a11.home/.Home`, and renders a real 1280x720 frame through `a11dispd` while
the stock 4.3 player/QNX display stack stays healthy.

## What was fixed

1. **ColorSpace native pointer**
   `DisplayManagerService` constructs `ColorSpace$Rgb`, whose constructor
   rejects a zero `nativePtr`.  The real `libandroid_runtime` ColorSpace
   native returns 0 in this QNX graphics environment.  `a11artprobe` now
   registers a malloc-backed dummy (`zyg_color_dummy_long`) and a
   `free()`-based `nativeGetNativeFinalizer` (`zyg_color_finalizer`) for
   `android/graphics/ColorSpace$Rgb`.

2. **Matrix JNI**
   The staged `libhwui_r.so` has the full 42-entry `android/graphics/Matrix`
   JNI table at `+0x5a9190`, but its
   `register_android_graphics_classes` does not bind Matrix in this build.
   `WindowManagerService.<init>` then died at `Matrix.<clinit>` with
   `No implementation found for long android.graphics.Matrix.nCreate(long)`.
   The probe now binds that table explicitly after `libhwui_r.so` loads.

3. **libpdfium stub**
   `libhwui_r.so` requires `libpdfium.so` and **BIND_NOW**.  The staged
   `stubs/libpdfium.so` was an empty 1,532-byte file, so `dlopen` failed and
   `register_android_graphics_classes` fell back to the no-op stub.  Deploy
   the complete 3,244-byte `out/libpdfium_stub.so` as
   `/accounts/devuser/a11art/stubs/libpdfium.so`; `libhwui_r.so` then loads
   and `HWUIREAL` is non-zero.

4. **Boot phase duplication**
   The boot watcher called `SystemServiceManager.startBootPhase(1000)`
   manually.  Now that A11Home reports idle, the framework's
   `ActivityTaskManagerService.postFinishBooting()` also calls
   `AMS.finishBooting()`, which calls `startBootPhase(1000)` again.  The
   second call throws `IllegalArgumentException: Next phase must be larger
   than previous` and kills the system server.  The watcher now only calls
   `bootAnimationComplete()`, sets the boot properties, and defers phase
   1000 to the framework.

5. **Debug.isVmapStack SIGBUS**
   With the duplicate phase removed, the system server reached the real
   `finishBooting()`/`PHASE_BOOT_COMPLETED` path, then SIGBUSed in
   `libandroid_runtime.so` at `register_android_os_Debug+0xea1`
   (`android/os/Debug.isVmapStack`).  The crash PC is an unaligned
   `ldrex`/`decStrong` on a fake/ref object pointer (`ref=107a3e8d`), the
   same class of fake-handle problem as ColorSpace.  The probe now
   registers `Debug.isVmapStack` with a safe `()Z` false stub in every
   child.

## Evidence

Before the boot-phase fix:

```text
OnBootPhase_1000
ActivityTaskManager: START ... cmp=a11.home/.Home
ActivityManager: Start proc ...:a11.home/u0a39 for top-activity
A11BRIDGE APP token=A11Bridge$TokenBinder@...
A11HOME onCreate start
A11BRIDGE DISPLAY home view set android.widget.TextView{...}
A11BRIDGE DISPLAY init rc=0
A11BRIDGE DISPLAY render view sum=... nz=29730 n=1
A11BRIDGE DISPLAY frame dumped
A11BRIDGE DISPLAY render view sum=... nz=29730 n=981
```

`a11dispd`:

```text
listening on 127.0.0.1:4470
display server on 127.0.0.1:4471
client connected fd=5
```

`homescreen.ppm` is 2,764,816 bytes (1280x720 P6) and converts to
`homescreen.png`; the frame is the light A11 background with the
"Android 11 on QNX" TextView, 134 colors, 4,758 text pixels.  A copy is in
`notes/media/a11-homescreen-first-light.png`.

Stock health after the rendering run:

```text
/pps/services/android/status  state::running
/pps/services/navigator/state homescreen::ready, running_apps_size:n:17
MemFree: 918444 kB
```

A11 processes still alive: parent zygote, system-server zygote (until the
duplicate-phase crash), A11Home app, and `a11dispd`.

## Notes / next work

- The watchdog's original 700 MB floor stopped A11 during the system-server
  transient.  The current bring-up floor is 150 MB; stock stayed healthy at
  918 MB after the Home render settled.
- The 4,758 text pixels are drawn by the real Android `TextView`/Skia path,
  not the raw fallback (`renderRawHome` logs `DISPLAY raw home frame`).
- `a11dispd` uses a QNX `SCREEN_WINDOW_MANAGER_CONTEXT` and a window group
  with z-order 1000, so the A11 frame is a real on-screen window, not just a
  file dump.
- Remaining boot noise: missing `iorapd`, `lmkd`, camera/audio services,
  `DropBoxManagerService` unable to write `/data/system/dropbox`, and
  `AlarmManager.waitForAlarm` waking every ~30 ms.  None stopped the Home
  render, but the AlarmManager spin should be fixed for idle battery.
- The `isVmapStack` stub held through `FinishBooting`: the next run reached
  `ActivityManagerTiming: FinishBooting` and continued rendering without a
  SIGBUS.  The run was stopped only because free memory fell to 98 MB and
  the 150 MB watchdog floor fired; the stock player stayed healthy.
- The generated `libandroid_servers` stub mapped `waitForAlarm` to a
  no-op `j_int`, so the Java AlarmManager busy-looped.  The generator now
  emits `j_wait_alarm` (200 ms `nanosleep`) for that method; this also
  explains why the earlier `a11_ioctl(0x6101)` sleep never fired.
- `run_zygote.sh` now creates `$ANDROID_DATA/system/dropbox` (mode 777).
  Without it, `DropBoxManagerService` repeatedly failed to list the
  directory, flooding the log and contributing to the memory pressure that
  made the watchdog stop A11 at ~98 MB free.
- Next: verify the system server survives the single framework
  `finishBooting`; add app launch/install (drag/drop APK); trim unused
  AOSP apps to reduce PackageManager memory.

## Drag/drop APK installer

`install_apk.ps1` now:

- defaults to USB host `169.254.0.1` and the current `BB_KEY` (or newest
  `%TEMP%\opencode\bb\bb_key*`),
- validates the APK's `minSdkVersion` (must be <= 30) and 32-bit ARM native
  ABI,
- stages it under `/accounts/devuser/a11art/root/app/<stage>/<stage>.apk`,
- appends `package|activity|path` to `root/app/index.txt`,
- with `-Launch`, writes `android://<package>?activity-name=<activity>` to
  `/dev/shmem/a11_launch_uri`.

`A11Bridge` already polls that file and uses
`parseStagedActivityInfo`/`directLaunch` to parse the staged APK and drive
`handleLaunchActivity` in the Home app child, so the first test app does not
need a package-manager rescan or a reboot.  `Install-A11Apk.cmd` is the
drag/drop wrapper.

First test target: `com.example.mapprobe/com.example.mapprobe.MainActivity`
(`out/MapProbe.apk`).
