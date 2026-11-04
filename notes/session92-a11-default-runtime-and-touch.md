# Session 92 - A11 default runtime, touch, installer, boot switch

## Result

Android 11 is now the runtime used by the BB10 Android-app icon path:

- A BB10 icon tap carries the real `ANDROID_URI` into the custom
  `navigatorshell`.
- The shell creates the BB10 card, waits for the first A11 frame, then writes
  the launch URI.
- The Home app child reads the URI, parses the target APK directly (its PMS
  copy is stale), and runs the target activity in-process.
- The target frame is sent to `a11dispd` and served to the shell.
- Touch events on the BB10 card are forwarded to A11 and dispatched to the
  target's decor view.

Cold-start evidence (zy642/zy643 and later runs):

```text
shell: ANDROID_URI=android://com.example.mapprobe?...
shell: launch uri written after first frame
A11:   INPROC uri=android://com.example.mapprobe?...
A11:   DIRECTLAUNCH handleLaunchActivity -> com.example.mapprobe.MainActivity
A11:   DIRECTLAUNCH handleResumeActivity ok
A11:   DIRECTLAUNCH display view set com.example.mapprobe.MainActivity
A11:   DISPLAY: sent frame to a11dispd n=2
daemon: served frame 1280x720 seq=2 to shell
```

Touch evidence (zy647) after the BB10 tap path was exercised:

```text
shell: touch 1081,750 -> 960,386 action=0
shell: touch 1080,750 -> 960,386 action=2
shell: touch 1056,753 -> 938,389 action=1
A11:   INPUT touch 640,360 a=0
A11:   INPUT dispatched 640,360 handled=true view=DecorView@...
A11:   INPUT touch 640,360 a=1
A11:   INPUT dispatched 640,360 handled=true view=DecorView@...
A11:   DISPLAY render view sum changed to -8898169419713998091
```

The user confirmed the screen said `Map Probe Touched` with the tap
coordinates. With the 4.3 runtime still running, the icon tap and touch still
went to A11; the 4.3 runtime is not on the app execution path.

## Touch implementation

`a11shell.c`:

- Starts an input thread after creating the card window.
- Reads `SCREEN_EVENT_MTOUCH_*` / `SCREEN_EVENT_POINTER` from the app screen
  context.
- Maps the letterboxed BB10 coordinates back to the 1280x720 A11 frame.
- Sends `T <x> <y> <action>` to `127.0.0.1:4462`.

`A11Bridge.java` / `a11artprobe.c`:

- Home app child starts an input thread and a QNX TCP input server on 4462.
- `nativeReadTouch()` returns packed x/y/action.
- `injectTouch()` posts a `MotionEvent` to the main looper and calls
  `decorView.dispatchTouchEvent()`.
- The A11 `libinput.so` stub crashes in `MotionEvent.nativeInitialize`
  (`pc=0`), so the runtime registers a compact MotionEvent native shim
  (`nativeInitialize`, getters, pointer coords/properties, copy/dispose,
  transform/offset/scale) instead of the broken libinput path.

## Drag/drop APK staging

- `a11_incoming.sh` watches `/accounts/devuser/a11art/incoming/*.apk`,
  copies each APK into `root/app/<name>/<name>.apk`, and moves the source to
  `incoming/done/`.
- `install_apk.ps1` reads package/activity with `aapt2 dump badging`, creates
  the remote stage directory, pushes the APK, fixes ownership/mode, appends to
  `root/app/index.txt`, and can write a launch URI.
- Test: `incoming/drop_test.apk` was staged to
  `root/app/drop_test/drop_test.apk`; `install_apk.ps1` staged MapProbe to
  `root/app/mapprobe/mapprobe.apk`.

## Boot switch

- `/var/addons/a11runtime/init/start.sh` is the AutoRoot v4 boot addon.
- With `/var/rootdata/a11_autostart`, it installs the custom
  `navigatorshell` and runs `a11_boot.sh` as devuser.
- With `/var/rootdata/a11_stop43`, it starts a loop that holds the 4.3
  `zygote`/`system_server`/`systemapps`/`android_resmgr` down.
- `/accounts/devuser/a11art/a11_restore_43.sh` creates
  `/var/rootdata/a11_stop43_off`, removes the autostart flags, restores
  `navigatorshell.real`, and stops A11.

The addon has not yet been exercised by a reboot. The 4.3 runtime is
supervised by `android_resmgr`/the player service and restarts after a bare
`slay`; the boot addon's stop loop is the intended persistent switch. A
manual `__root` loop can hold it down for a test window, but the 4.3 runtime
was still alive during the successful A11 icon tap, so the safe claim is:
**A11 is the default app runtime; 4.3 is not used for launches.**

## Limitations

- The target activity still runs in the Home app child process, not a
  separate Android app process. Separate-process spawning remains.
- Newly staged APKs do not automatically get BB10 icons; the icon database is
  still the BB10/4.3 metadata layer.
- The 4.3 runtime is still resident and supervised; the boot stop loop is the
  prototype switch and needs a reboot test.
- Input supports single-pointer touch; no keyboard/multi-touch yet.
- The display thread renders continuously even when the frame is static;
  idle battery optimization is still pending.

## Next

1. Reboot with `a11_autostart` + `a11_stop43`; verify `a11boot.log`, A11
   auto-start, the custom shell, and an icon tap with 4.3 held down.
2. If the icon path survives, make the stop loop cheaper or move it into the
   player/`android_resmgr` control path.
3. Spawn target apps as separate processes and route input/display per app.
4. Add BB10 icon registration for staged APKs.

## Boot test 1 (19:05) and correction

The addon was exercised by a real reboot:

```text
=== Tue Nov 03 19:05:03 ICT 2026 a11 addon start ===
a11 shell installed
starting 4.3 stop loop
```

The shell was installed and the stop loop started, but the addon then used
`on -u devuser a11_boot.sh` (without `-d`).  The addon process ended up
`SIGSUSPEND` and A11 never started; the shell stayed green.  The stop loop
killed `android_resmgr`/the 4.3 player, which also removed the BB10
brightness/power integration and left the runtime un-restartable until reboot.
This is a real regression: do **not** use the stop loop while brightness and
power metadata are needed.

Corrections applied:

- Addon now uses
  `on -d -u devuser /bin/sh /accounts/devuser/a11art/a11_boot.sh`.
- `a11_boot.sh` uses `/dev/shmem/a11_boot.lock` plus `pidin` checks so
  repeated calls cannot start multiple zygotes.
- `/var/rootdata/a11_stop43` is removed and `/var/rootdata/a11_stop43_off`
  exists; the stop loop is disabled.  The 4.3 service layer is allowed to
  start for brightness/metadata, while the custom shell still sends app
  launches to A11.
- A11 was started manually for the current boot (`a11dispd` +
  `a11artprobe`).

## Battery / power note

The unit was on a computer USB port and reported charging while slowly
draining.  A standard USB data port may supply less current than the Passport
consumes with the screen and radios active; use a higher-current wall charger
or powered hub for runtime testing.  The A11 display thread still renders on a
50 ms cadence and the shell input thread polls on a 10 ms cadence; reduce these
for idle battery once the boot path is stable.

## Final working launch (Nov 04)

After restoring the 4.3 player/display stack, the green card stayed open.  A11
was started manually with the card already waiting; the first Home frame then
drove the handoff:

```text
shell: frame connected
shell: launch uri written after first frame
shell: frame 1 1280x720 posted
daemon: served frame 1280x720 seq=1/2/3 fd=7
A11:   INPROC uri=android://com.example.mapprobe?...
A11:   DIRECTLAUNCH begin com.example.mapprobe/... pid=22327500
A11:   DIRECTLAUNCH handleLaunchActivity -> com.example.mapprobe.MainActivity
A11:   DIRECTLAUNCH display view set com.example.mapprobe.MainActivity
A11:   DISPLAY: sent frame to a11dispd n=2/n=3
A11:   DISPLAY render view sum=-8672705674403268976
```

The user saw `Android 11 on QNX`, then `Map Probe on Android 11`.

Important dependency discovered: with the 4.3 player/display stack stopped, the
custom shell creates the window but stops at `usage rc=0` before
`screen_create_window_buffers`; the navigator then closes the card.  The 4.3
player/display layer is required for the BB10 card buffers/visibility.  A11 can
replace the app execution runtime while that display layer remains.  Fully
removing 4.3 requires replacing that card/display integration, not just the
zygote/system_server.

### Boot addon correction

The working addon is now installed and verified:

```sh
on -d -u 100 /bin/sh /accounts/devuser/a11art/a11_boot.sh
```

`-u devuser` fails in the boot context with
`Password and Shadow files on different devices`; numeric UID `100` works.
`a11_boot.sh` now uses `/dev/shmem/a11_boot.lock` and `pidin` checks to prevent
duplicate zygotes.  `/var/rootdata/a11_autostart` is set;
`/var/rootdata/a11_stop43` is absent and `a11_stop43_off` is present, so the
4.3 player/display stack is left alive for the card.

### Battery/backlight finding

The panel brightness does not change even on the BB10 home screen with A11 not
running; the slider UI moves, but `navigator/state` still reports
`backlightTimeoutSeconds:n:0` after setting a 10-second timeout.  The
`backlight`/`powerman`/`power_brain` processes are alive.  This is independent
of A11 and points at the BB10 power/backlight service or the panel hardware.
Raw PPS control writes with `echo` block and must not be used.  Manually turn
the screen off when not testing and use a higher-current charger.

### Idle polling reduction

- A11 display loop changed from 50 ms to 100 ms.
- Shell input event poll changed from 10 ms to 50 ms.
- New `faketest.jar` and `a11shell` are staged on the device; the next A11 start
  uses them.


