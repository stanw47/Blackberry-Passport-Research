# Session 96 - A11 runtime/QNX isolation failure and required guard

## What happened

The A11 runtime was deliberately kept under `/accounts/devuser/a11art`,
with the stock 4.3 player/core/display supposed to remain alive.  During the
latest A11 system-server boot, the stock QNX/4.3 process tree disappeared.

The A11 boot had progressed further than before:

- `ART-PROBE: JNI_CreateJavaVM -> 0`
- `ZygoteInit.main` reached `forkSystemServer`
- `ZYGCHILD: postForkSystemServer`
- `A11BRIDGE server started`
- `SystemServer: Entered the Android system server!`
- `SystemServerTiming: startBootstrapServices`
- `StartActivityManager`, `ActivityManagerService$Lifecycle`
- `BatteryStatsImpl`, `DisplayManagerService`

The A11 system server then failed in `DisplayManagerService`/`ColorSpace`
(`nativePtr is null`), but before/around that failure the **whole QNX process
tree disappeared**.  `pidin ar` showed 200+ processes before the run and only
6 afterwards:

```text
qconn
sshd
sh -c sh
pidin ar
./a11artprobe zygote   (later stopped)
./a11dispd             (later stopped)
```

The stock `sys.navigator`, `launcher`, `android_resmgr`, `zygote`,
`system_server`, `sys.android.shell`, `cellular-*`, `qct_rrm`, `phone`,
`btool`, `backlight`, `powerman`, and `power_brain` were all gone.

The A11 log repeatedly shows the system server's `ProcessCpuTracker`
enumerating the QNX PIDs before the loss:

```text
ProcessCpuTracker: Skipping unknown process pid 49165
ProcessCpuTracker: Skipping unknown process pid 49168
...
ProcessCpuTracker: Skipping unknown process pid 4825151
```

This is the same class of failure as the earlier overreach, but it happened
through the **Android side** rather than manual `slay`/PPS writes.  The A11
system server can see/manage QNX PIDs and shares the same QNX process table,
binder namespace, PPS namespace, and lowmemorykiller device.

## Immediate recovery

- A11 processes stopped (`a11artprobe`, `a11dispd`); no A11 autostart is
  installed.
- Stock `navigatorshell` restored from the 42,776-byte backup:
  `/apps/sys.android.shell.gYABgCWpLq.7ipa6NFYT0JaLpt8/native/navigatorshell`
  is now the stock binary again (backup `.real` still present).
- The A11 runtime tree remains at `/accounts/devuser/a11art` for inspection.
- **A user reboot is required** to restore the QNX/BB10 services and the
  stock 4.3 player/core/display.  Do not try to restart individual QNX
  services by hand or write PPS controls.

## Root-cause candidates (not yet distinguished)

1. **A11 ActivityManager/process management** signalled QNX PIDs.  The A11
   `ActivityManagerService` sees all QNX processes in `/proc` and can call
   `Process.killProcess`/`kill`; `a11compat` currently does not interpose
   `kill`, `tgkill`, `killpg`, or `raise`.
2. **QNX lowmemorykiller / memory pressure**.  A11 system server + ART +
   stock 4.3 together may have crossed the QNX lowmemory threshold, and the
   QNX lowmemorykiller killed the stock tree.  A11 must not write
   `/dev/android/lowmemorykiller` (`shrink:*`) either.
3. **Stock binder/PPS interference**.  A11 must never attach to the stock
   `/dev/binder` or write `/pps/services/**/control`; one wrong path can
   take down the stock 4.3 core and then the QNX-facing services.
4. **Stock 4.3 core died first** (binder/display conflict), and the QNX
   navigator/launcher then exited because the player/card was gone.

The evidence is not yet sufficient to pick one; the guard must cover all
four.

## Hard rules for the next A11 attempt

- Only A11 processes may be signalled by A11 code.  `kill`, `tgkill`,
  `killpg`, `pthread_kill`, and `raise` must be filtered in `a11compat`.
  A11 may signal only PIDs in its own tree (probe/zygote/system_server/app
  children); `pid <= 0` (process group/all) must be denied.
- The A11 tree must never open or write `/dev/android/lowmemorykiller`.
  Return success without writing, or fail the open, so the stock QNX
  lowmemorykiller is untouched.
- The A11 tree must never write `/pps/services/**/control`.  Open for write
  must fail; reads are fine.
- `/proc` must be filtered for A11 consumers: `opendir("/proc")` /
  `readdir` / `stat` should expose only A11 PIDs, so `ProcessCpuTracker`,
  `ActivityManagerService`, and `PackageManagerService` cannot see or manage
  QNX/4.3 processes.
- Never attach to stock `/dev/binder`; keep using the A11 test/fake binder.
- Keep the stock `sys.android` player, `android_launcher`, factory scripts,
  `android_resmgr`, `libandroidloader`, `libhwcwindow`, `libpowermanager`,
  stock shell/card, navigator/launcher, power/telephony/root/PPS untouched.
- Add a **host-side watchdog** for every A11 run: snapshot the critical QNX
  and 4.3 PIDs before launch; if any disappear, immediately stop only the
  A11 processes and report.  The watchdog must never restart or signal QNX
  services.
- Add a **preflight** memory check and keep A11 within a fixed budget; if
  free memory is below the stock-safe threshold, do not start A11.

## Next safe sequence (after user reboot)

1. Confirm stock health: `pidin ar` has the QNX/4.3 tree; SIM/telephony,
   root, brightness, and stock 4.3 apps work.
2. Implement the `a11compat` signal/lowmemorykiller/PPS/`/proc` guard.
3. Run the A11 probe under the host watchdog, with the stock 4.3 core
   confirmed alive at every stage.  Stop at the first missing stock PID.
4. Only after the guarded run survives `SystemServer` startup should the
   custom A11 shell be reinstalled (with the stock `.real` backup kept).
5. Rebuild the reproducible top tar with the guard and all fixed runtime
   libs; keep the stock shell restoration path.

## Status

- A11 system server got through `ActivityManagerService` and into
  `DisplayManagerService`; the remaining functional failure there was
  `ColorSpace`/`SurfaceControl` (`nativePtr is null`).
- The QNX/4.3 tree loss is the blocker, not the Android graphics failure.
- The device is in a minimal SSH-only state until the user reboots.
