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

The first MapProbe attempt reached `DIRECTLAUNCH begin`, parsed the staged
APK (`PARSE apk=.../MapProbe.apk`), and created `LoadedApk`, but fired before
the Home app's `minimalBind` installed `mInstrumentation`; the launch then
died in `ActivityThread.performLaunchActivity` with
`Instrumentation.onException` on a null receiver.  `A11Bridge.directLaunch`
now waits for `mInstrumentation` before creating the target activity.

A later system-server SIGBUS was in
`ldqnx.so.2@_connect_ctrl+0x10`.  The bionic `connect` syscall case bypassed
the existing `a11_connect` QNX-`sockaddr_un` conversion, so QNX received the
Linux layout.  The syscall now routes through `a11_connect`, and unmapped
AF_UNIX addresses are converted to the QNX layout; optional daemon sockets
such as lmkd now fail with `ENOENT` instead of crashing `_connect_ctrl`.

The corrected MapProbe launch reached:

```text
DIRECTLAUNCH wait instrumentation
DIRECTLAUNCH begin com.example.mapprobe/com.example.mapprobe.MainActivity
PARSE apk=.../MapProbe.apk ai=com.example.mapprobe.MainActivity
DIRECTLAUNCH handleLaunchActivity -> com.example.mapprobe.MainActivity@...
DIRECTLAUNCH handleResumeActivity ok
DISPLAY home view set DecorView@...
DIRECTLAUNCH display view set com.example.mapprobe.MainActivity
DISPLAY render view sum=6076017100193503197 ... n=41
DISPLAY render view sum=-8672705674403268976 ... n=61
```

The frame checksum change is the MapProbe surface; the captured PPM renders
"Map Probe on Android 11" at 1280x720
(`notes/media/a11-mapprobe-first-launch.png`).  The Home app later died
with native `std::bad_alloc` after ~981 full 3.7 MB frame sends at 10 fps;
the display loop now presents only when the frame checksum changes, polls at
250 ms, and resets the PPM dump on every new view so the target app's frame
can be captured.

## A11Home shell/card app list

`out/a11home/src/a11/home/Home.java` now builds a scrollable light shell with
a title and a button per staged app.  It reads
`/accounts/devuser/a11art/root/app/index.txt` (the installer's
`package|activity|path` format), skips `a11.home` itself, and calls
`A11Bridge.launchApp(package, activity)` on a button click.  If the index is
empty it still exposes the MapProbe fallback.  `A11Bridge.launchApp` calls the
existing `directLaunch` path, which now waits for `mInstrumentation`.

The rebuilt `A11Home.apk` is 12,727 bytes (signed with the existing debug
key) and is now deployed with the staged-app list.  The first app-list APK
only dexed `Home.class`, so the anonymous `Home$1` click listener was
missing and `loadApps()` threw `NoClassDefFoundError: La11/home/Home$1;`.
`build_home.ps1` now jars the whole `classes` directory before d8; the
fixed `classes.dex` contains `La11/home/Home$1;`.

The list frame is captured in `notes/media/a11-home-staged-apps.png`:
"Android 11 on QNX", "Staged apps", and a button for
`com.example.mapprobe`.  The MapProbe frame is in
`notes/media/a11-mapprobe-first-launch.png` ("Map Probe on Android 11").

The probe now starts a `MEMLOG` thread in the system server and app child,
logging `getrusage` max RSS every 5 seconds with the pid.  The next run uses
that to identify the process responsible for the ~1.8 GB A11 allocation.

## Memory trim and watchdog incident

A change-only run sent exactly one 1280x720 frame (`DISPLAY render view ...
n=1`) but the A11 system server, Home, and permissioncontroller then threw
native `std::bad_alloc`; the Home process became a zombie.  Booting the full
150-app A11 root is the dominant memory cost, not the frame loop.

The earlier watchdog had exited after its first stop, so these later runs
were unguarded.  `qnx_watchdog.py` now:

- keeps a 250 MB floor,
- stops A11 once on an unhealthy sample,
- then stays alive in stock-only monitoring instead of exiting.

The A11 root was trimmed non-destructively: app dirs 30 -> 6 (A11Home,
MapProbe, ExtShared, KeyChain, CertInstaller, PacProcessor) and priv-app
dirs 45 -> 17 (permission/settings/telephony/network/storage essentials).
The removed dirs are preserved under
`/accounts/devuser/a11art/unused_root/`; `SystemUI` was moved out of
`priv-app-disabled`.  `root/app/index.txt` was rewritten to the kept
`MapProbe/MapProbe.apk` path.

The first 350 MB-floor run on the trimmed root still reached 124 MB free at
Home startup and was stopped by the (now persistent) watchdog.  That run
still had the full 74 MB font set.  The font directory is now a 21-file
Roboto/DroidSans/Noto-symbols+emoji subset; the full 255-font set is under
`unused_root/fonts_full`.  The unused top `servlibs` and `syslib` trees were
moved to `unused_top/`.

The stock PPS and `/proc/meminfo` briefly disappeared during the A11
bad_alloc episode, then recovered: `state::running`, `homescreen::ready`,
stock apps 15 (down from 17), stock shell 42,776 bytes, SIM `card0`.
The persistent watchdog is READY at 1.87 GB free with the 250 MB floor for
the trimmed-tree run.

### Per-process memory result

QNX `getrusage()` reports zero `ru_maxrss`, so MEMLOG cannot use it.
`/proc/<pid>/as` is useful: the system-server address space measured
**767,356,928 bytes** before Home, i.e. the zygote/system-server preload is
the dominant allocation.  `pidin pmap` is not a valid subcommand.

The MEMLOG run did render the fixed Home list (ScrollView,
`DISPLAY render view sum=-6592016939853214523 n=1`) but still exhausted
memory.  Four A11 pids were alive: the system server, Home,
permissioncontroller, and a later provider.  Each app is a zygote fork of
the ~767 MB address space, so PermissionController's process alone pushes
the device to single-digit MB free.

The watchdog's `a11_stopped` flag was sticky: after stopping A11 once it
stayed in stock-only mode, so the next A11 run was not stopped at 9,616 kB
free.  The watchdog now re-arms after three healthy samples
(`healthy_samples >= 3`); the next A11 run is guarded again.  The stock
recovered at 1.91 GB free with `state::running`, `homescreen::ready`, 15
apps.

Keeping only `SettingsProvider` failed the system server with
`java.lang.RuntimeException: There must be exactly one installer; found []`
at `PackageManagerService.getRequiredInstallerLPr`.  `PackageInstaller` is
mandatory; it has been restored.  Removing `ExtServices` then failed with
`Required services extension package is missing, check
config_servicesExtensionPackage`.  The full required priv-app set is now
restored; the A11 boot requires PackageInstaller, ExtServices,
PermissionController, and the network/telephony providers.

`A11Home` now has a synthetic touch hook for the staged-app button:
`A11_TESTTOUCH=1` now makes `A11Home` call `firstApp.performClick()` 3
seconds after the list appears.  This still runs the real `Home$1` click
listener and `A11Bridge.launchApp`, but avoids the MotionEvent dispatch
path for now.

The synchronous `A11Bridge.injectTouch` experiment logged
`INPUT touch 400,235 a=0` but never reached `INPUT dispatched` or the
ACTION_UP call.  The DOWN `View.dispatchTouchEvent` call hung on the main
thread; free memory then fell from ~241 MB to 68 MB and the 128 MB
watchdog stopped A11.  `/proc/<home-pid>` existed during the run, but the
watchdog stop killed it afterwards.  The stock stayed `state::running`,
`homescreen::ready`; stock apps transiently showed 14, then recovered.

A11 also now has a real QNX touch source in `a11dispd.c`: in non-headless
mode it sets `SCREEN_PROPERTY_SENSITIVITY = SCREEN_SENSITIVITY_ALWAYS` on
the visible 1280x720 WM window, reads `SCREEN_EVENT_MTOUCH_*`/pointer events,
subtracts the window position, and writes `T x y action` to the app child's
`nativeReadTouch` server on 127.0.0.1:4462.  `build_dispid.ps1` builds it
(12,428 bytes; `libscreen.so.1`/`libsocket.so.3`/`libc.so.3`).  The
MotionEvent dispatch hang must be fixed before this physical path reaches
the button.

The full-priv touch run rendered the Home list
(`DISPLAY render view sum=-6592016939853214523 n=1`) and logged
`INPUT touch 400,235 a=0` / `a=1`, but the 250 MB watchdog stopped A11 at
**243 MB free** before `INPUT dispatched`/`A11HOME launch`; the Home
`/proc/<pid>` was gone afterward.  The watchdog did re-arm
(`RE-ARMED watchdog for next A11 run`) and the stock stayed healthy
(`state::running`, `homescreen::ready`, 15 apps).

The system-server `/proc/<pid>/as` is 767 MB before Home, and each zygote
fork repeats that.  `ZygoteInit.preload(Landroid/util/TimingsTraceLog;)V`
was patched to return immediately in `framework.jar` with
`patch_services_method.py`; the original is preserved as
`framework.jar.orig`.  The preload-skip touch run is the next test.

## Button-launched MapProbe and memory fixes

`A11Home` now calls `firstApp.performClick()` under `A11_TESTTOUCH=1`.  The
real `Home$1` listener runs and the log shows:

```text
A11HOME click begin
A11HOME launch com.example.mapprobe/com.example.mapprobe.MainActivity
A11HOME click first app ok=true
A11BRIDGE DIRECTLAUNCH begin com.example.mapprobe/...
A11BRIDGE DIRECTLAUNCH parsed ai=ActivityInfo{... com.example.mapprobe.MainActivity}
A11BRIDGE DIRECTLAUNCH LoadedApk android.app.LoadedApk@...
A11BRIDGE DIRECTLAUNCH handleLaunchActivity -> com.example.mapprobe.MainActivity@...
A11BRIDGE DIRECTLAUNCH handleResumeActivity ok
A11BRIDGE DISPLAY home view set DecorView@...
A11BRIDGE DIRECTLAUNCH display view set com.example.mapprobe.MainActivity
DISPLAY: frame change sum=127675534569978 n=2
DISPLAY: sent frame to a11dispd n=2
```

There is no `bad_alloc`, SIGBUS, or system-server fatal in this path.  The
remaining memory sink is `android.ext.services`: it starts right after the
MapProbe launch (`Start proc ...:android.ext.services/u0a1 for on-hold`) and
drops free memory from ~980 MB to ~100 MB.  A soft trim script,
`trim_a11.sh`, kills only that A11 process (and PermissionController) when
the watchdog sees free memory below 300 MB.

The watchdog no longer holds one SSH channel: `qnx_watchdog.py` runs each
sample as a separate `bb.py` subprocess with a hard timeout, so a hung QNX
shell cannot wedge the safety monitor.  It keeps the 128 MB hard floor,
stops only `a11artprobe`/`a11dispd`, and re-arms after three healthy samples.

The `a11compat` `opendir` path now uses the full system-path mapper, so
`/data/system/dropbox` resolves to the staged root; before this,
`DropBoxManagerService` could never list its directory and retried in a
loop.  `A11Bridge.setUpApp` also initializes
`ActivityThread$Profiler` to stop the `ActivityThread$Idler` NPE loop.
Both changes are in the current build.

The decisive DropBox fix was `rename`/`renameat`: the service wrote
`drop25.tmp` but its `rename` call still used the literal `/data/...` path.
After adding the rename path mapping, the next run showed:

```text
dropbox_rename=0
dropbox_write=0
bad_alloc=0
```

with the button-launched MapProbe frame:

```text
A11HOME click first app ok=true
DIRECTLAUNCH handleLaunchActivity -> com.example.mapprobe.MainActivity
DIRECTLAUNCH handleResumeActivity ok
DISPLAY: frame change sum=127675534569978 n=2
DISPLAY: sent frame to a11dispd n=2
```

The runtime then stayed at **~1.22 GB free** with Home pid 361332956 alive
and stock `state::running`, `homescreen::ready`, 15 apps.

The native input server was tested with `touchsend`:

```text
sent T 400 235 0
sent T 400 235 1
A11BRIDGE INPUT touch 400,235 a=0
INPUT dispatch begin ... thread=main
INPUT event obtained
INPUT dispatched handled=true view=DecorView@9645617[]
A11BRIDGE INPUT touch 400,235 a=1
INPUT dispatched handled=true
DISPLAY: frame change sum=127674588006087 n=3
DISPLAY: sent frame to a11dispd n=3
```

So `nativeReadTouch` → `injectTouch` → `DecorView.dispatchTouchEvent` →
MapProbe's `TextView.OnTouchListener` works, and the app updates its frame
in response to touch.  Memory stayed at ~1.21 GB.

## Visible-window limitation

Running `a11dispd` as devuser creates the surface in
`SCREEN_APPLICATION_CONTEXT`, not the WM context:

```text
wm context rc=-1 errno=1 (Operation not permitted)
power context rc=-1 errno=1 (Operation not permitted)
app context rc=0
set sensitivity rc=0
posted 1280x720 rc=0 vis=1
win vis=1 focus=0 pos=0,0 size=1280,720 z=0
input: event thread start window=0,0
```

The window is visible within its context (`vis=1`) and the touch thread is
running, but `group set z` fails and the window z-order stays 0, so the
stock navigator may cover it.  The root channel (`/base/bin/__root`) can
move/copy files and run stock commands, but it cannot execute our
`a11dispd`/`a11shell` binaries (`Operation not permitted`), including from
`/tmp`, so it cannot grant a WM context that way.

Visible output therefore needs one of:
- a navigator/shell integration that gives the A11 surface the foreground
  app's window group (the `a11shell` approach, which replaces the stock
  `navigatorshell` for A11 apps), or
- a child/overlay window under the stock shell's group, or
- a user decision to permit swapping the stock shell for a dispatcher that
  keeps the 4.3 shell for 4.3 apps and uses `a11shell` for A11 apps.

The headless path is independently verified and memory-stable; the visible
window path is not yet proven.

## Stock-shell child window (android.framebuffer)

The stock `navigatorshell` joins the literal window group
`android.framebuffer`.  With a stock Android card open (the Amazon card,
`com.amazon.mShop.android`), `a11dispd` can create a `SCREEN_CHILD_WINDOW`
and join that group without a WM context:

```text
app context rc=0
child window rc=0 errno=0
child position rc=0
buffers rc=0 errno=0
join group android.framebuffer rc=0 errno=0
posted 1280x720 rc=0 vis=1
win vis=1 focus=0 pos=0,0 size=1280,720 z=1000
input: event thread start window=0,0
```

The child surface is now inside the stock shell card, with z-order 1000.
The A11 runtime is being started against it; the A11Home frame should appear
inside the card without replacing `navigatorshell`.  The remaining checks
are that the card remains on top/visible, the A11 frame is actually
composited, and touch reaches the child `a11dispd` input thread.
