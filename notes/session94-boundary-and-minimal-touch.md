# Session 94 - QNX / Android 4.3 / A11 boundary

## The correction

The previous attempt replaced too much.  The goal is:

> Replace the Android 4.3 **runtime** with Android 11, while keeping QNX and
> the BB10/QNX-facing Android integration intact.

The custom `navigatorshell`, the 4.3 stop loop, and killing the 4.3 player /
display / telephony / root processes were QNX-side changes, not runtime
replacement.  They broke:

- BB10 card buffer allocation (the 4.3 player/display layer was stopped; the
  shell stopped at `usage rc=0` before `screen_create_window_buffers`).
- Cellular/SIM state and the AutoRoot path (4.3 system_server/zygote/telephony
  and the player/root trigger were killed).
- Panel brightness/screen timeout (the 4.3/power/display path was disturbed;
  the fault also reproduces with A11 not running).

## Boundary

### Keep: QNX / BB10 / QNX-facing integration

- QNX kernel/procnto, init, btool, AutoRoot, `/base/bin/__root`.
- BB10 UI, navigator, card/window manager, screen buffers/compositor.
- Stock `sys.android.shell` / `navigatorshell` and the `sys.android` player.
- `android_resmgr` and the QNX display/input/power path the player uses.
- Power/backlight (`backlight`, `powerman`, `power_brain`), PPS services.
- Telephony/SIM/radio (`cellular-control`, `qct_rrm`, phone services, UICC).
- App manager, icon database, settings, `/apps`, `/base`, `/var/addons`.
- Dev Mode, SSH/Connect.jar, key enrollment.

These are QNX/BB10 implementations even where they carry Android-facing names.
Do not replace or kill them.

### Replace: Android 4.3 runtime

- `/system/bin/servicemanager` and the Android binder service manager
  (A11 uses its own fake/test binder; do not touch the stock QNX binder).
- `/system/bin/zygote`, `system_server`, `app_process`.
- `/system/framework`, ART, PMS/AMS, Android system services.
- Android app processes and APKs.
- The Android-side runtime launch behind the stock player, if it can be
  separated from the QNX card/display/input contract.

### Bridge: the contract to capture

The stock shell/player receives `ANDROID_URI`, creates the BB10 card, and
starts the Android player/runtime for that app.  The boundary to capture is:

- which executable/args/env the stock shell/player invokes;
- how the app surface/window is created and handed to the runtime;
- how input, lifecycle, and URI delivery reach the runtime;
- which of those are QNX/Bb10 services and which are 4.3 runtime internals.

The A11 runtime must implement only the runtime side of that contract.  It
must not replace the QNX card/window/display/input/telephony/root services.

## Previous overreach evidence

- Custom shell installed over `sys.android.shell/native/navigatorshell`;
  stock backup `navigatorshell.real` (42776 bytes) exists.
- With the 4.3 player/display stopped, the custom shell logs:
  ```text
  ctx rc=0
  window rc=0
  group rc=0
  size rc=0
  format rc=0
  usage rc=0
  ```
  and never reaches `buffers rc=...`; the navigator closes the card.
- Killing 4.3 `system_server`/`zygote`/`systemapps`/`android_resmgr` broke
  cellular/SIM and root/AutoRoot.
- Raw `echo` writes to `/pps/services/.../control` blocked the caller and
  hung the session.  Do not use raw PPS writes.
- Boot addon `on -u devuser` fails with
  `Password and Shadow files on different devices`; numeric UID `100` works.
  This is a boot-script detail, not a runtime boundary.

## Minimal-touch rules for the next attempt

1. Do not replace `navigatorshell` or the `sys.android` player/display layer.
2. Do not kill 4.3 system_server/zygote/telephony/root/player to "switch".
3. Do not use a stop loop, autostart addon that kills services, or raw PPS
   control writes.
4. Keep the stock card/window/input/power/telephony/app-manager path.
5. Replace only the Android runtime executable/classpath/services behind the
   stock player, or provide an A11 player that implements the captured runtime
   contract.
6. Scope `a11compat` shims to A11 processes only.  Required candidates:
   bionic/TLS/pthread, test binder, `/dev/socket` staging, ashmem,
   `/system`/`/data`/`/apex` path mapping.  Do not redirect QNX PPS, screen,
   backlight, telephony, radio, navigator, or the stock binder.
7. Every modified QNX-side file gets a backup and a restore script before the
   change.

## Stock baseline capture (next device step)

On the clean/reflashed stock device, before changing anything:

1. Verify SIM/cellular, brightness/screen timeout, 4.3 app launch, root, and
   Dev Mode/SSH.  If root is not restored, reapply AutoRoot v4 first.
2. Capture the stock Android app launch chain:
   - reversible logging shim around the stock `navigatorshell` (the existing
     `navigatorshell_shim.c` already logs `ANDROID_URI`, env, uid/gid);
   - reversible wrapper around `android_launcher` / `app_process` / `zygote`
     that logs argv/env/fds then execs the stock binary;
   - `pidin`, `/proc`, read-only PPS, and `slog2` process maps;
   - identify QNX card/display/input/power/telephony processes vs 4.3 runtime
     processes before and after an app launch.
3. Do not replace or kill anything during the capture.  Restore any shim.

Only after that map is complete should the A11 runtime side be implemented.

## Artifacts

- Host A11 tree: `tools/a11-player/art` (~6.5 GB), commits `d901e88`,
  `50ace8a`, `7befe46`.
- Exact staged A11 root backup: `out/root_backup.tar` (350,853,120 bytes,
  SHA-256 `F747FE1DD74195DED45CB5711F994A39D552C56F7AF9EA7B4A8F8FD801356FD2`).
- Bring-up/recovery notes: `session91`, `session92`, `session93`.
- The phone was reflashed after the overreach; confirm stock health before
  reapplying A11.
