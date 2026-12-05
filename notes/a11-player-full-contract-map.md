# A11 player full contract map (4.3 → A11)

Status: working document, 2026-11-07. This is the map we should have built
before replacing anything. It consolidates the existing reverse-engineering
notes and the live failures, and separates **proven** facts from **unverified**
items.

Sources:
- `notes/stock-shell-player-contract.md`
- `notes/player-architecture-map.md`
- `notes/runtime-full-map.md`
- `notes/session95-stock-android-player-interface.md`
- `notes/session98-a11-display-first-light.md`
- `notes/a11-player-parity-and-cutover.md`
- `notes/a11-player-validation-20261106.md`
- `recon/passport-runtime-4.3/` (1,179-file runtime dump + manifest)
- live Passport logs (`android_launcher`, `navigator`, A11 logs)

## 0. Executive summary

The stock 4.3 player is **AOSP 4.3 recompiled against QNX**, not a normal
Android container. Its contract is not just a `/system` tree; it is the
combination of:

1. the BB10 `sys.android.gYABgKAOw1czN6neiAT72SGO.ns` app/container,
2. `sbin/android_launcher` (uid/gid 800, `/data` and `/system` symlinks,
   environment, `exec /system/bin/init android_core`),
3. the factory `restart-android-core-wrapper.sh` → `restart-android-core.sh`
   → `start-android-core.sh` daemon chain,
4. the 4.3 `init` / `init.cfg` service set (`servicemanager`, zygote,
   `system_server`, SurfaceFlinger, `installd`, keystore, media, adbd, …),
5. QNX Screen window/group contract
   (`pb-android-player-application-window`, ID `android.framebuffer`,
   `joinWindowGroup(group_name)`),
6. PPS lifecycle (`android/status`, `android/control`, `navigator/control`,
   launcher control),
7. AutoRoot v4 `btool`/pathtrust/`__root` and the player start chain,
8. the unsigned BB10 installer/catalog and `.bar` trust/manifest rules.

The correct replacement is **external/contract equivalence**: keep the stock
shell, card, `android_launcher`, root chain, and QNX services; replace only the
player runtime behind the shell card, or run A11 in parallel and take over on
demand. The existing repo notes explicitly say:

> Do not replace `/system/bin/init` in the stock player app before root is
> preserved. Do not run A11 as the stock player app's init. Do not remove the
> stock player until Gate 5.
> — `notes/a11-player-parity-and-cutover.md` §4

The recent in-place attempt violated that. It replaced `init`, `app_process`,
and `bootanimation` and modified `system/lib`, which broke the QNX daemon
dependency set and the pathtrust/root chain. The device then fell back to the
minimal dev-mode boot. That is a contract violation, not an A11 runtime bug.

## 1. Proven launch lifecycle

```
BB10 navigator / app card
  └─ /pps/services/launcher/control
       msg::start
       dat::sys.android.gYABgKAOw1czN6neiAT72SGO.ns,ORIENTATION=0
       id::blah
  └─ sbin/android_launcher
       setgroups/setregid/setreuid → 800
       creates /data and /system symlinks, build.prop
       forks scripts/restart-android-core-wrapper.sh
       waits for the daemon launcher script
       exec /system/bin/init android_core
  └─ restart-android-core-wrapper.sh
       └─ restart-android-core.sh
            ├─ kill-android-core.sh (factory)
            └─ start-android-core.sh (factory)
                 lowmemorykiller, android_resmgr, epolld, logd, binder, shrimp
  └─ /system/bin/init + native/init.cfg
       console, adbd, servicemanager, zygote/app_process, drmserver,
       mediaserver, bootanimation, installd, keystore, dumpstate/flashlog
       (SurfaceFlinger is started by system_server, not init)
  └─ zygote → system_server → apps
```

Live proof of the failure mode:
- `navigator` sends `msg:start` to `sys.android.shell` and creates a card
  window/group `<shell-pid><dname>`.
- `android_launcher` logs `starting`, forks the process killer and PPS state
  initializer (`state::initializing`), forks the daemon launcher script, and
  waits.
- If the daemon script exits non-zero, `android_launcher` logs
  `Fatal: daemon launcher script failure, status=0x100`, kills the core, and
  the card stays loading.
- After a failed player death, the `sys.android.shell` handler remains warm;
  later taps only re-send `msg:start` to the **existing** handler and create a
  new card window. No new `android_launcher` is forked. Closing the card does
  not necessarily terminate the handler. A full app close or reboot is needed
  for a cold start.

## 2. 4.3 responsibilities → A11 equivalent (status)

| # | Responsibility | 4.3 implementation | A11 current equivalent | Status / gap |
|---|---|---|---|---|
| 1 | BB10 card/container | `sys.android` app, `android_launcher`, `sys.android.shell` card, `.bar`/catalog/installer | keep stock shell/card; A11 runtime behind it | Stock kept in the correct design; current in-place attempt damaged it |
| 2 | QNX bootstrap | lowmemorykiller, android_resmgr, epolld, logd, binder, shrimp | stock QNX daemons remain | Must not overwrite the 4.3 libs the daemons load |
| 3 | Android init/services | `init` + `init.cfg`: servicemanager, zygote, system_server, SurfaceFlinger, installd, keystore, media, adbd | A11 `a11artprobe`/zygote/system_server | A11 init substitute is not equivalent; do not replace stock init |
| 4 | Framebuffer/window | `libframebuffer_screen`: child window group `pb-android-player-application-window`, ID `android.framebuffer`; `libandroid_servers.joinWindowGroup(group_name)`; HWC/gralloc | `a11dispd` player mode, A11Bridge software 1440/720 | Must join the shell card group on the player's own fb window; child overlay was proven wrong |
| 5 | Input | `libinput`: screen_notify/get_event, InputReader/Dispatcher; shell windowActive/group focus | `a11dispd` MTOUCH + A11Bridge `injectTouch` | Physical touch verified in dev; shell card focus/keyboard/pointer not fully verified |
| 6 | PPS/lifecycle | `/pps/services/android/status?wait,delta`; `/pps/services/android/control?wait`; `navigator/control`; keys: state/initializing/AP died, android_uri, group_name, windowActive/Inactive, windowClose, orientation, screenshot | `a11dispd` control reader + status writer | Partial; status stuck at initializing; control object missing in warm-handler failure; full schema/direction not live-traced |
| 7 | App model | PackageManager, installd, zygote, ActivityManager/WindowManager, APK install/launch | A11 framework/PM/zygote/A11Home; A11Bridge | Install/launch paths exist; real SkyTube/Telegram end-to-end not yet proven |
| 8 | HALs | audio, camera, GPS, Bluetooth, sensors, gralloc/HWC, keystore, power | A11 HAL stubs + QNX libs | Missing/unknown; prioritize display/input/network/storage |
| 9 | Memory/process | lowmemorykiller/oom_adj/lmkd, process lifecycle | A11 runtime, optional trim/guard | 3 GB; A11 alone ~1.8 GB; dual-runtime OOM; lean profile |
| 10 | Root/security | AutoRoot v4 btool/pathtrust/`__root`, player start chain, `android_player` capability, app perimeter | keep stock AutoRoot; pathtrust addon only for A11 tree marks | Current in-place attempt broke root; reflash and do not replace init |
| 11 | Installer/catalog | unsigned `.bar`, `META-INF/MANIFEST.MF`, installer PPS jobs, Apk2Bar | prepared-BAR install path; A11 registrar for Apk2Bar manifests | Prepared BAR works; APK-card path/registrar needs verification |
| 12 | Compatibility | AOSP 4.3/API 18/Dalvik, legacy storage | A11/API 30/ART | API 30 apps need testing; old APIs may need shims |

## 3. File/process/environment contract

### 3.1 Container layout (proven)

```
/apps/sys.android.gYABgKAOw1czN6neiAT72SGO.ns/
  META-INF/MANIFEST.MF        authoritative asset manifest
  native/
    init.cfg                  710-line AOSP 4.3 init.rc derivative
    sbin/android_launcher      18,056 B; sets uid/gid 800, /data,/system
    sbin/adbd
    scripts/                   launch/restart/start/kill scripts
    system/
      bin/ 68   lib/ 181   app/ 129   etc/ 236   framework/ 59
      fonts/ 54  media/ 207  usr/ 40  tts/ 12  xbin/ 2  native/ 6
  public/                     icon/splash
```

`native/system/build.prop` is a symlink to `build.cfg`; `ro.build.version.sdk=18`,
`release=4.3`, `id=10.3.3.213`, `incremental=player-2.0.0_dev.eng.SER`.

### 3.2 Startup scripts / env (proven)

- `android_launcher` sets `ANDROID_DATA=/data`, `BOOTCLASSPATH` (4.3 jars),
  `ANDROID_PLAYER_HOME=/apps/<ns>/native`, `ANDROID_PLAYER_ARGS`, supplementary
  groups/uid 800; forks the restart wrapper and waits for it; execs
  `/system/bin/init android_core`.
- `start-android-core.sh` starts the six QNX daemons in order and waits for
  `/dev/android/*`; `set -e` means one daemon failure aborts the launcher.
- `restart-android-core.sh` health-checks `binder`, `init`, `lowmemorykiller`;
  first run kills/restarts the core; marker `/tmp/android_core_started_by_player`.
- `kill-android-core.sh` slays `init` and kills `system/bin`/`adbd` processes;
  it is the factory stop path (no raw QNX/telephony/root kills).
- The QNX daemons are QNX binaries; their libraries come from the 4.3
  `system/lib`/`/proc/boot`/`/lib`/`/usr/lib`. Overwriting the 4.3 libs with A11
  libs breaks them. A11-only libs must be isolated (`system/lib/a11`) and
  selected first only for the A11 process's `LD_LIBRARY_PATH`.

### 3.3 init.cfg services (proven)

`console`, `adbd`, `servicemanager`, `zygote` (`app_process -Xzygote ...
--zygote --start-system-server`), `drmserver`, `mediaserver`, `bootanimation`,
`installd`, `keystore`, `dumpstate`, `flashlog`, `dumplog`.
SurfaceFlinger is started by `system_server` (`system_init.startsurfaceflinger=1`;
its init service block is commented out). A11 must reproduce the ordering or keep
the stock core until the A11 takeover point.

## 4. PPS / status / control contract

### Paths and direction (proven/partial)

- `/pps/services/launcher/control`: navigator → launcher
  `msg::start dat::sys.android...ns`.
- `/pps/services/android/status?wait,delta`: player/shell readiness.
  Keys: `state`, `initializing`, `fullscreen`, `mode`, `AP died`, `windowActive`,
  `windowInactive`, `windowAngle`, `rotateEffect`, `orientationCheck`.
- `/pps/services/android/control?wait`: shell → player launch handoff:
  `msg=launch`, `android_uri`, `pid`, `angle`, `group_name`.
  The shell creates its card window group `<shell-pid><app-dname>` and sets its
  `SCREEN_PROPERTY_ID_STRING`.
- `/pps/services/navigator/control`: invoke/close/orientation to the navigator.
- The shell's `waitForAP` reads the status object and waits for AP/state
  readiness before launching.
- Current failure: the A11 init/daemon left `state::initializing`; the shell
  never created `/pps/services/android/control`, so `a11dispd` retried with
  errno 2. The A11 contract must publish the same state transitions
  (`initializing` → `running`, AP/window state) and consume the control message.

### PPS keys observed in shell rodata (proven)

`invokeTarget android_uri angle group_name removeBadge windowActive
orientationDone cardChildOpened cardChildClosed SWIPE_START SWIPE_DOWN back
orientation AP died windowClose closeWindow rotateEffect windowAngle screenshot
paymentSystemType getExistingPurchasesType orientationCheck state initializing
MODE ANDROID_URI ORIENTATION id msg res`.

## 5. Screen / window / input contract

- The stock shell (`navigatorshell`) opens:
  `/pps/services/android/status?wait,delta`,
  `/pps/services/navigator/control?wait`,
  `/pps/services/android/control?wait`.
- It creates a Screen context/window/group named `<shell-pid><app-dname>`, sets
  ID_STRING to its dname, and creates a `SCREEN_CHILD_WINDOW` for the boot
  animation/EGL card surface.
- `libframebuffer_screen.so` creates the player framebuffer child window:
  `SCREEN_CHILD_WINDOW`, group `pb-android-player-application-window`,
  ID `android.framebuffer`.
- `libandroid_servers.so` exposes `joinWindowGroup`/`leaveWindowGroup`; it calls
  `screen_join_window_group(fb_window, group_name)` where `group_name` comes
  from the shell's `msg=launch` control message.
- `libhwcwindow.so` wraps the already-joined window/context; HWC/gralloc render
  into it. Adding a foreign child window is **not** the same; the hardware test
  showed child joins `rc=0` but the user saw only the stock card.
- A11 `a11dispd` must create/use the player framebuffer window and join the
  shell card group from `group_name`; the A11 app frames must be rendered into
  that designated window, not a separate overlay.
- Input: `libinput` uses `screen_notify(ctx, SCREEN_NOTIFY_EVENT, ...)` and
  `screen_get_event`; shell/window focus is `windowActive`/`windowInactive`.
  A11's `a11dispd` MTOUCH/input + A11Bridge `injectTouch` are partial.

## 6. Installer / catalog contract

- `.bar` is a zip; `META-INF/MANIFEST.MF` is authoritative; every non-exempt
  asset must be listed.
- Unsigned installer: `sud.cfg [installer] module=unsigned`.
- Install = PPS job at `/pps/system/installer/upd/current/job.<name>`:
  `action::install_apk` + `package_location::<unpacked bar>` or
  `action::install` + `package_location::<bar>`, `extras::`.
- Apk2Bar creates the factory APK card; our A11 `a11_registrar.sh` answers
  `apk::create_manifest` via `$ANDROID_DATA/a11_manifest_request/response`.
- Prepared-BAR install worked for MapProbe18 (`result::success`, registeredapp +
  navigator entry). The APK-card/A11-registrar path for SkyTube/Telegram is not
  yet end-to-end proven under A11.

## 7. Root / security contract (critical)

- AutoRoot v4 btool runs at startup via the launcher chain; it applies:
  `/proc/boot/pathtrust !/accounts/devuser/rootdata/launcher_patcher`,
  `!/base/bin/mod_nvram`, `!/base/bin/__root`, restarts sshd, posts the
  "Congratulations! ... rooted!" notification, sets `/var/android` ACLs, and
  runs `/var/addons/*/init/start.sh` as root.
- `__root` fails with `Operation not permitted` when btool/pathtrust has not run
  (no rooted notification).
- The player's trusted assets are enforced by pathtrust/permissions. Replacing
  a trusted binary with a new inode/content can be denied unless the path is
  marked trusted (`/proc/boot/pathtrust !/path`) or the app is reinstalled
  through the installer.
- We violated the repo's own guardrail by replacing `/system/bin/init`,
  `app_process`, `bootanimation` and 4.3 libs. The daemon chain and root failed;
  the device fell to minimal dev mode. The correct design keeps the stock init,
  `android_launcher`, root chain, and QNX daemons; A11 runs alongside/on demand
  and joins the shell card group.
- The `/var/addons/a11runtime` pathtrust addon is a recovery/validation tool; it
  must not be a substitute for the stock root chain. It only runs if btool runs.

## 8. A11 asset inventory (current build)

- `a11artprobe` (134,212 B): QNX A11 runtime host; `a11artprobe zygote
  <libart>`; links QNX libc/ldqnx; uses `liba11compat`.
- `a11dispd` (17,496 B): QNX display/input/player daemon; player mode/child
  window/control; `A11_PLAYER`, `A11_CHILD_GROUP`, `A11_ZORDER`.
- `a11shell` (19,082 B): alternative shell/navigator shim (not the current
  card path).
- `faketest.jar` (56 KB): A11Bridge (PM install, card discovery, manifest,
  dexopt/UID, AMS/direct launch).
- `libart.so` (7.16 MB), `shim/libc.so` + `liba11compat`, `androidlibs/`,
  `syslib/`, `servlibs/`, `libs/`, `stubs/`, `apexroot/`.
- Lean root: `app` (A11Home, CertInstaller, ExtShared, KeyChain, MapProbe),
  `priv-app` (PermissionController, SettingsProvider, MediaProviderLegacy,
  ExternalStorageProvider, PackageInstaller, Shell, NetworkPermissionConfig,
  LineageSettingsProvider, ExtServices stub), `framework-res`,
  `org.lineageos.platform-res`, `etc/fonts/i18n/tzdata/system_ext`, data seed.
- Current physical mapping (validation only): `/apps/.../native/system`
  overwritten `init`/`app_process`/`bootanimation` + A11 jars/libs/apps;
  `/data/a11`; `/accounts/devuser/a11art` compat hard links. This is the
  in-place experiment, not the target architecture.

## 9. Gap matrix (what is actually missing)

| Gap | Evidence | Severity | Fix |
|---|---|---|---|
| Stock root/AutoRoot broken by replacing init/app_process | `__root` EPERM; minimal boot; no notification | Critical | Reflash v4; restore stock init/root; do not replace them |
| QNX daemons broken by A11 lib overwrites | daemon launcher `status=0x100`; restored 4.3 libs fixed the daemons | Critical | Keep 4.3 libs in `system/lib`; A11 libs only in `system/lib/a11`/A11 LD path |
| A11 init not equivalent to 4.3 init/init.cfg | no servicemanager/zygote/system_server/status; probe abort | Critical | Do not use A11 as stock init; run A11 parallel/on-demand |
| PPS status stuck initializing | `/pps/services/android/status` state initializing | High | Publish state/AP/window transitions; trace live 4.3 |
| Control object missing | a11dispd errno 2 retries | High | Make shell create it; or root relay reads control and mirrors to A11 |
| Shell group join not proven with real group_name | child overlay failed; `joinWindowGroup` contract | High | Use player framebuffer window/group join; test with real shell group_name |
| Warm shell handler/dead player | no new android_launcher on later taps | High | Cold start (app close/reboot) or a supervisor/restart contract |
| APK card/A11 registrar not end-to-end | MapProbe prepared BAR only | High | Test SkyTube/Telegram via stock installer + A11PM |
| HAL/network/storage/audio not audited | A11 stubs | Medium | Map 4.3 HAL → A11/QNX; test apps |
| Memory/dual runtime | ~1.8 GB A11; dual OOM | Medium | Lean profile; stop 4.3 core with factory script; guard |
| Trust/inode/permissions per asset | pathtrust/ACL | High | Map every executable/lib; use installer/pathtrust addon only as needed |

## 10. Correct architecture (per the repo's own gates)

1. Reflash v4; verify a full BB10 boot and the rooted notification/`__root`.
2. Do **not** modify `/system/bin/init`, `app_process`, `android_launcher`,
   `start-android-core.sh`, btool, or the stock root chain.
3. Deploy A11 top/root under `/accounts/devuser/a11art` (devuser-executable).
4. Run A11 in parallel/headless first; verify system_server/Home and memory.
5. On a stock card:
   - stock shell starts the 4.3 player/root chain;
   - root-side `control_relay.sh` reads `/pps/services/android/control?wait`,
     mirrors `android_uri`/`group_name` to `/dev/shmem`;
   - stop only the 4.3 **runtime core** with the factory stop script;
   - start A11 as devuser/player mode; `a11dispd` joins the shell card group on
     the player framebuffer window;
   - A11 publishes `state::running` and consumes the launch URI;
   - A11 PM installs/launches the card APK.
6. Test install/launch/relaunch/touch/long-run; only then consider removing
   4.3. Rollback = stock scripts/reboot/reflash.

## 11. Immediate recovery from the current state

- The device is in minimal dev-mode (6 processes), no root/launcher. The
  pathtrust addon cannot run without btool. Reflash v4 to restore the stock
  player/root chain.
- After reflash, verify the rooted notification/`__root`, then deploy the
  parallel/on-demand A11 runtime, not the in-place init replacement.
- Keep this document as the checklist; each asset/process/PPS item above must be
  marked proven before cutover.
