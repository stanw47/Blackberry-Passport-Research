# Session 100 - A11 player in place of 4.3: first card frame

## Result

The stock BlackBerry Android player is now the single A11 player.  The stock
`sys.android` package keeps its dname, manifest, icons and actions; only:

- `native/system/bin/init` is `a11core` (112,208 B, static).  It re-execs
  through `/base/bin/__root` when started at the app uid so it always runs as
  uid 800, then creates `/pps/services/android/control` (mode 0666) and
  `/pps/services/android/status`, starts the control relay and installer
  registrar, and stays alive as `init`.
- `sys.android.shell/native/navigatorshell` is `a11shell` (12,400 B); the
  stock 42,776 B shell is preserved as `navigatorshell.stock`.

No 4.3 player/init/zygote/system_server is started.  The stock global init,
btool, pathtrust, AutoRoot and the shell/launcher are untouched.

## Permission findings

BB10/QNX denies `/data` traversal to **every** non-root uid on this device.
Tested 800, 100111000, 101911000 and 101911000+810; even `chmod 0777 /data
/data/data` did not help, and a world-readable 0666 file under the package
directory stayed `Permission denied`.  Android's `ContextImpl.getDataDir`
therefore failed and SkyTube crashed.

Fix: the in-process A11 runtime runs as root, launched through the trusted
setuid `/base/bin/__root` wrapper (`a11run 0 0`).  The visible window owner
`a11dispd` still runs in the android_root player domain.

## Runtime fixes needed to reach the card

1. `androidlibs` had been cut from 171 to 33 files during trimming; restoring
   the full set removed the `WS1STUCKSLOT` failure and let ART map the boot
   class path.
2. `/system/lib` must not be on the A11 `LD_LIBRARY_PATH`: the 4.3
   `libandroid.so` fails indirect relocation inside A11 (`ldd:FATAL`).
3. `a11shell` matched `VectorDrawable.nCreateTree` against
   `nCreateTreeFromCopy` and routed the two-long method through a one-long
   wrapper, so hwui dereferenced `1`.  Match `nCreateTree(` instead.
4. The hwui/runtime `VirtualRefBase` layouts differ; `nDecStrong` dispatches to
   a null vtable slot.  The probe's JNI wrapper now skips that release (small
   leak) instead of faulting at pc=0.  The generic-JNI hook is required, so
   `A11_JNIPROBE=1` is set by `start_probe_root.sh`.
5. Frame queue rejected anything over 720x720 and the present guard used the
   unused local-window size (720).  Both now allow 1440x1440.
6. `a11dispd` served display clients from `g_latest`, but nothing filled it.
   `frame_client_thread` now keeps the latest 1440x1440 frame.
7. PPS: the launcher start message needs double colons (`msg::start`,
   `dat::...`, `id::...`); single colons return EINVAL.  `a11core` now chmods
   the control object 0666 because PPS applied the process umask.

## Proven evidence

- A11 core: `a11core start pid=... uid=800`, `control object ready`,
  `status published`; `-rw-rw-rw- /pps/services/android/control`.
- Shell card (apps uid 10012): window/buffers/post all `rc=0`,
  `player core start rc=0`, `android_uri sent to core try=0`.
- Relay: `raw=android_uri::android://free.rm.skytube.legacy.oss...`, then
  `start A11 for ...`.
- Player: SkyTube `SkyTubeApp`/`SkyTube_Settings` run, `/data/data/... -> ok`,
  `A11BRIDGE DISPLAY render view ... n=1`,
  `DISPLAY: sent frame to a11dispd n=1`.
- Card host: `frame connected`, `frame 1 1440x1440 posted`.

## Remaining manual step

The device is `isDeviceLocked::passwordLocked`; the navigator rejects
`msg::invoke` while locked (`appcontrol.cpp:158`).  Unlock the phone and tap
SkyTube.  The shell then starts the core only if the control object is absent
(it is currently present), sends the URI, and the relay starts the single
player.

After the next reboot, verify that the stock permanent `sys.android` app
starts `system/bin/init` (a11core) automatically, so the core exists before
the first card tap.  If it does not, the two-phase boot addon must start the
stock player app once btool/pathtrust have run.
