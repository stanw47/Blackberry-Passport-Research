# A11 player parity and cutover plan

Status: post-reflash. Stock BB10/4.3 is healthy, AutoRoot/btool root is
verified, and `/accounts/devuser/a11art` is wiped. **Do not modify the stock
player init or the AutoRoot start chain.** A11 must be verified in parallel and
only then replace the 4.3 runtime.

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
