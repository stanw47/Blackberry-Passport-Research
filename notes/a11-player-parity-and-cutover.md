# A11 player parity and cutover plan

Status: Gate 2 in progress, not passed. Stock BB10/4.3 and AutoRoot/btool are
healthy; A11 is staged under `/accounts/devuser/a11art`. **Do not modify the
stock player init or the AutoRoot start chain, and do not switch yet.**

## Current Gate 2 status (2026-11-06)

- With the 4.3 **runtime core** stopped (reversible lowmemorykiller path) and
  the stock QNX shell/card intact, A11 boots, starts `system_server`, reaches
  `A11HOME onCreate`, and posts a 1440x1440 first frame.
- The best clean headroom measured after Home is about **221 MB free** with the
  known-good system side: 32 MB ART heap, real `ExtServices`, original
  `services.jar`, no fake vold/iorapd binders.
- SkyTube Legacy is staged and direct-launch reaches
  `MainActivity.onCreate`; data directories, notification channels, and user
  unlocked now work. `AppCompatDelegate.getActivityInfo()` still follows a
  stale PackageManager binder in some runs; `forcePackageManager()` plus a
  two-layout ComponentName parse are in the current `A11Bridge` build.
- 64 MB heap avoids the 32 MB `system_server` bad_alloc but triggers
  `libsqlite` stack-smash/address-space pressure. 128 MB is worse.
- The 3 GB device cannot hold the full A11 `system_server` + Home + a real app
  with enough headroom. Starting the app at ~220 MB free saturates QNX again.
  The next work item is a **lighter A11 system_server profile** (skip/halt
  optional services such as the ExtServices notification assistant,
  NetworkStack/tethering, camera/storage retries, and unnecessary telephony
  apps) or a targeted runtime replacement, not more blind app launches.
- The current tests stop only the 4.3 runtime core; they do not run the full
  4.3 and A11 runtimes simultaneously.

### Minimal A11 services profile (in progress)

- Removed `NetworkStack`, `TeleService`, `Telecom`, and `TelephonyProvider`
  from the staged priv-app set.  QNX owns networking and telephony.
- Stubbed `android.ext.services` with a manifest-only APK whose package name
  is exactly `android.ext.services` (the required services-extension check).
- Patched `NotificationManagerService$NotificationAssistants` so
  `loadDefaultsFromConfig` and `resetDefaultAssistantsIfNecessary` are no-ops;
  this prevents the ExtServices notification-assistant process from starting.
- Kept the real `com.android.permissioncontroller` package because
  `RoleManagerService` requires its `RoleControllerService` component; a
  manifest-only stub with the service was not resolved by
  `RoleControllerResolver` on this framework.  The process can be trimmed
  after boot.
- This profile reaches `A11HOME` and the first 1440x1440 frame with about
  **505 MB free** at the 90-second mark, versus ~221 MB for the full package
  set.  The remaining drain comes from post-boot framework processes; the
  guard trims NetworkStack/ExtServices/PermissionController at 75/105/135s.
- Next run: pre-write the SkyTube launch URI before starting A11, use
  `A11_LAUNCH_DELAY=120`, and let the fixed trims run before the app launch.
  The last attempt to write the URI after boot timed out because the device
  was already saturated.

## 0. Rule

The 4.3 player is the fallback and the root-provider until the A11 player has
passed every gate below. The stock shell/card, `navigatorshell`, QNX Screen,
PPS, telephony, power/backlight, `android_resmgr`, and AutoRoot/btool remain
untouched throughout the verification.

## 1. What the stock 4.3 player actually supplies

| # | Responsibility | 4.3 implementation |
|---|----------------|--------------------|
| 1 | BB10 card/container | `sys.android` player app, `android_launcher`, `sys.android.shell` card, `.bar`/catalog/installer |
| 2 | QNX bootstrap | `lowmemorykiller`, `android_resmgr`, `epolld`, `logd`, `binder`, `shrimp`; `init`, `servicemanager`, zygote, `system_server`, SurfaceFlinger, `installd`, keystore, media |
| 3 | Framebuffer/window | `libframebuffer_screen` creates the child window, `pb-android-player-application-window`, ID `android.framebuffer`; HWC/gralloc; shell joins via `joinWindowGroup` |
| 4 | Input | `libinput` `setupInputEventDispatcher` (`screen_create_event`, channel/pulse, `screen_notify(ctx, SCREEN_NOTIFY_EVENT, ...)`) and `getInputEvents` (`screen_get_event`); InputReader/Dispatcher |
| 5 | PPS/lifecycle | `/pps/services/android/status`, `/pps/services/android/control`: `state`, `initializing`, `android_uri`, `group_name`, `windowActive`/`Inactive`, `windowClose`, `AP died`, orientation, screenshot |
| 6 | App model | PackageManager, `installd`, zygote, ActivityManager/WindowManager, APK install, app processes, intents, storage |
| 7 | HALs | audio, camera, GPS, Bluetooth, sensors, gralloc/HWC, keystore, power |
| 8 | Memory/process | lowmemorykiller/oom_adj, lmkd, process lifecycle, watchdog |
| 9 | Root/security | AutoRoot v4 btool/pathtrust/`__root`, player start chain, `android_player` capability, app perimeter |
| 10 | Compatibility | AOSP 4.3/API 18 behavior, legacy storage and permissions |

## 2. A11 player equivalence matrix

The target is **external/contract equivalence**, not a line-for-line copy of
AOSP 4.3 internals. A11 supplies modern ART/API 30 internals behind the same
BB10/QNX seams.

| Responsibility | A11 equivalent | Status | Gap / gate |
|----------------|----------------|--------|------------|
| BB10 card/container | keep stock shell/card; external `a11dispd` player mode | Partial | player mode creates group/status/control listener; shell group join not yet verified end-to-end |
| QNX bootstrap | A11 `a11artprobe` zygote/system_server + shims | Partial | no A11 lmkd/vold; stock QNX bootstrap remains for stock side |
| Framebuffer/window | `a11dispd` creates `pb-android...` + `android.framebuffer`; A11Bridge software 1440x1440; `joinWindowGroup` equivalent implemented | Partial | verify shell card group join from real shell `group_name`; HWC/gralloc not used |
| Input | `a11dispd` MTOUCH session/group focus, A11Bridge `nativeReadTouch`/`injectTouch` | Partial | physical touch verified; shell-card focus/keyboard/pointer/windowActive not verified |
| PPS/lifecycle | status writer, control `group_name` reader | Partial | add `android_uri` launch, windowActive/Inactive/Close, orientation, AP status, ack |
| App model | A11 framework/system_server, PackageManager, A11Home/direct launch | Partial | install/run a real third-party APK before cutover |
| APK installer | `install_apk.ps1` + `a11_incoming.sh` staging | Implemented, unverified | verify install, first run, relaunch, data |
| HALs | A11 HAL stubs + QNX libs | Missing/unknown | prioritize network, storage, graphics, audio for Skytube/Amazon |
| Memory/process | A11 runtime, dirty/offscreen rendering, optional trim | Partial | A11 alone ~1.8 GB; dual runtime OOM; verify long-run after 4.3 core stop |
| Root/security | keep stock AutoRoot; launch A11 after root | Keep | never replace player init/btool/pathtrust |
| Compatibility | API 30 ART/framework | Needs test | legacy apps (Skytube/Amazon) may need storage/permission/ABI checks |

## 3. Cutover gates (reversible)

### Gate 0 — clean stock baseline
- Stock 4.3 boots, card opens, root notification/`__root` works.
- Do not replace `/system/bin/init`, `sbin/android_launcher`, or btool.
- Back up every file before any change.

### Gate 1 — A11 parallel, headless
- Re-stage A11 under `/accounts/devuser/a11art`.
- Boot A11 zygote/system_server headless while stock 4.3 remains untouched.
- Verify system_server, A11Home, binder path, and long-run memory.
- No stock player/init modifications.

### Gate 2 — real app on A11
- Install Skytube Legacy and/or NewPipe Legacy through the A11 staging path:
  - `C:\Users\Stanley Williamson\Downloads\APKs\SkyTube_Legacy_2.999.apk`
    (9,070,422 B)
  - `C:\Users\Stanley Williamson\Downloads\APKs\NewPipe_Legacy_0.20.8.apk`
    (8,215,549 B)
- Amazon's APK can be pulled from the stock BB10 Amazon package or its 4.3
  `/data/app` once the stock runtime is fully up.
- Verify minSdk <= 30, 32-bit ARM native ABI, dex load, first run, relaunch,
  data persistence, network/storage, and no A11-only crash.
- This is the user-visible proof that A11 is usable, not just a screen.

**Gate 2 fixes (direct-launch path).** A staged APK is not installed in the
A11 `PackageManager`, so a normal `startActivity()` starts a second process and
enters AMS's OOM-adjust path with a UID that has no `UidRecord`; that produced
`FATAL EXCEPTION IN SYSTEM PROCESS: android.display` at
`OomAdjuster.updateUidsLocked`. The direct-launch path now:

- uses the Home app UID (currently `u0a39` / 10039) for the staged
  `ApplicationInfo`, matching the already-attached Home `ProcessRecord`;
- creates `data/data/<pkg>/{files,cache,databases,shared_prefs,no_backup,code_cache}`
  under the A11 root before `LoadedApk` builds the app context;
- registers an in-process `"notification"` binder that answers
  `createNotificationChannels` and the common channel/import queries;
- bypasses `startActivity()` when the package resolves to a staged APK.

The display path still renders the target activity's content view through the
A11 `1440x1440` software renderer.  `capture_a11_frame.py` tunnels to the
on-device display client at `127.0.0.1:4471` and saves the latest frame as PNG
for visual verification.

**Gate 2 bring-up fixes (post-reflash).**

- `services.oomfix.jar` returns early from
  `OomAdjuster.updateUidsLocked(ActiveUids, long)`.  The A11 framework
  intermittently gets a null `UidRecord` in the temporary active-UID array and
  treats the resulting NPE on the `android.display` thread as fatal
  (`FATAL EXCEPTION IN SYSTEM PROCESS`).  A11 does not rely on AMS OOM
  bookkeeping because the QNX-side guard owns memory protection.
- `FakeServiceManager` publishes local zero-reply binders for `iorapd`,
  `vold`, `storaged`, and `media.camera`, stopping the framework's
  once-per-second retry/log storms.
- The A11 runtime is pinned to CPU 0 with `/bin/on -C 0`; the safety guard is
  pinned to CPU 2.  This keeps QNX/SSH on CPUs 1-3 instead of starving under
  the Android load.
- `root/priv-app/ExtServices` is a minimal manifest-only APK with the same
  package name.  It satisfies `config_servicesExtensionPackage` without
  spawning the memory-heavy ExtServices process.  The real APK is preserved
  in `unused_root/priv-app/ExtServices.real.apk`.
- `PermissionController` must remain installed.  Removing it makes
  `PackageManagerService.getRequiredPermissionControllerLPr()` abort with
  `There must be exactly one permissions manager; found []`, which kills
  system_server before ActivityManager finishes booting.
- Do not pin the whole A11 runtime to one or two CPUs: system_server stalled
  in `PackageManagerService` under a restricted affinity.  Run A11 unpinned
  and pin only the guard/display/frame-capture helpers.
- The launch watcher waits `A11_LAUNCH_DELAY` seconds (default 30, tested with
  60) so the app does not compete with the final `onBootPhase_1000` work.
- `a11_guard_safe.sh` only stops A11 below 40 MB free; it does not kill
  optional framework processes during an app run.

### Gate 3 — visible A11 over a light stock card
- Open a lightweight stock card (Calculator or a blank player card) with stock
  4.3 intact and root applied.
- Start the A11 player/zygote; confirm full-square 1440, touch, app switching,
  and screen updates while stock remains the fallback.
- Stop if stock shell/player or QNX services become unstable.

### Gate 4 — controlled cutover with stock init/root untouched
- Keep the stock player app/card and AutoRoot chain running.
- After root is applied, stop only the 4.3 **runtime core** using the factory
  stop path.
- Start the A11 player/zygote; publish `state::running`; join the shell card
  group from the shell `group_name`.
- Verify A11Home, real app, install, touch, relaunch, and stock QNX services
  (telephony, power/backlight, PPS, root) all survive.
- Rollback: restart 4.3 via the stock scripts or reboot.

### Gate 5 — remove 4.3 (only after repeated passes)
- Remove/disable only the 4.3 runtime core/app content.
- Keep the stock shell/card, QNX display/input, PPS, telephony, power,
  `android_resmgr`, and AutoRoot/btool.
- Require at least three clean long-run passes of Gate 4 before deletion.

## 4. Do not repeat

- Do not replace `/system/bin/init` in the stock player app before root is
  preserved. AutoRoot v4 applies root through the player start chain; breaking
  it makes `__root` fail and can require a full OS reflash.
- Do not run A11 as the stock player app's init.
- Do not remove the stock player until Gate 5.
- Do not use raw writes to `navigator/control`; use the factory launch path.
- Do not claim parity from a visible screenshot alone: test install, launch,
  relaunch, input, and long-run memory.

## 5. Immediate next work

1. Re-stage the A11 top/root trees under `/accounts/devuser/a11art` on the
   fresh image.
2. Run Gate 1 headless and verify system_server/Home memory.
3. Install Skytube/Amazon and run Gate 2.
4. Add the missing PPS lifecycle/`android_uri` handling to `a11dispd`.
5. Only then run Gate 3/4 with the shell card.

## 6. 720p render + on-demand integration (2026-11-06)

- A11 renders app frames at **720x720** (`A11Bridge.FRAME_W/H`) and
  `a11dispd` scales them to the 1440x1440 card.  Touch coordinates are mapped
  back from card space to the 720x720 app surface.
- The **native probe rebuild** with 720 constants crashed in
  `ZygoteInit.main` (`liba11compat.so+0x70100`, `addr=0x19100024`).  The
  2026-11-05 probe (`out/a11player_top/a11artprobe`) is restored as the
  known-good binary; the 720 change is currently isolated to Java and the QNX
  daemon.  Do not rebuild the probe until that regression is understood.
- The A11 daemon cannot open `/pps/services/android/control` as `devuser`
  (`errno 13`).  `control_relay.sh` runs from the root/player context, mirrors
  `android_uri` and `group_name` into `/dev/shmem`, and starts
  `a11_on_demand.sh` for a real `android://` launch.  `a11dispd` reads the
  group from `/dev/shmem/a11_group_name`; `A11Bridge` reads the URI from
  `/dev/shmem/a11_launch_uri`.
- On-demand sequence: card tap -> stock shell starts the player/root chain ->
  shell writes the control message -> relay stops only the 4.3 core through
  the factory `shrink:-16` lowmemorykiller path -> relay starts A11 in player
  mode as devuser -> A11 joins the shell card group and launches the URI.
- The stock player start chain is still untouched.  AutoRoot applies root by
  temporarily injecting a `btool`/mount symlink into
  `start-android-core.sh` and restoring it; `/var/addons` is absent on this
  image.  The relay boot hook must therefore be added as a reversible
  `start-android-core.sh` append (with backup) only after the runtime gates
  pass.
- Card registration candidate: a normal BAR with
  `Entry-Point-Type: Qnx/Android` submitted as `action::install`.  This avoids
  the stock `install_apk` step that waits for the 4.3 package manager.  The
  MapProbe BAR (`out/cards/mapprobe.bar`) is the test artifact.
- Telegram official APK: `/accounts/1000/shared/downloads/Telegram.apk` is a
  valid ZIP to Python's `zipfile` (7305 entries, CRCs pass) although `aapt2`
  rejects the layout.  Staged untouched; package
  `org.telegram.messenger.web`, activity `org.telegram.ui.LaunchActivity`,
  minSdk 23, armeabi-v7a present.  Do not repack.
- The A11 Home app child could not read `/dev/shmem/a11_launch_uri` even though
  root wrote it (watcher logged `INPROC poll null`).  `A11Bridge.readLaunchUri`
  now also reads `$ANDROID_DATA/a11_launch_uri` and the test/relay write both
  locations.  This is required for the card handoff to actually launch an app.
- Telegram boot reached system_server/Home (watcher poll 81) with ~305 MB free
  at four minutes, but the app did not launch because of the URI-path bug.  The
  720p render path is active; the next run tests the app itself.
