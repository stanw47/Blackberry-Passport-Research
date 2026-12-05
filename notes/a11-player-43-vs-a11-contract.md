# 4.3 player vs A11: file, boot, and QNX contract

Date: 2026-11-09
Scope: the stock BB10 `sys.android.gYABgKAOw1czN6neiAT72SGO.ns` player
app and the A11 single-process player that is replacing its runtime.

Artifacts produced with this document:

- `notes/a11-player-43-file-inventory.csv` - all 1,087 files under the stock
  player app, with size, sha256, group, A11 disposition and note.
- `notes/a11-player-43-file-inventory-summary.md` - grouped counts and the
  complete `system/bin` / `sbin` / `xbin` / `scripts` disposition table.

This document is the contract: what each layer is, what it touches, and what
the A11 replacement must provide.

---

## 1. Stock player inventory at a glance

1,087 files under `_player/sys.android.gYABgKAOw1czN6neiAT72SGO.ns/`:

| group | files | role |
|---|---:|---|
| META-INF | 5 | app signature and per-file manifest |
| native/other | 8 | descriptor, init.cfg, version, splash, icon |
| images | 55 | stock card/text-selection/splash assets |
| sbin | 2 | `android_launcher`, `adbd` |
| scripts | 19 | stock start/supervisor/kill/launch scripts |
| system/bin | 68 | Android runtime, services, busybox-style tools |
| system/etc | 236 | Android configuration/databases |
| system/fonts | 54 | fonts |
| system/lib | 181 | Android + QNX bridge libraries |
| system/other | 414 | system data/usr/etc subdirs |
| system/usr | 40 | keylayout/keychars/icu |
| system/xbin | 2 | `btool` (AutoRoot), `dexdump` |

Disposition summary:

| disposition | files | meaning |
|---|---:|---|
| keep-stock | 1,010 | untouched stock asset |
| not-used | 64 | 4.3 runtime/service binary A11 does not start |
| keep-daemon | 5 | started by stock `start-android-core.sh` |
| keep-integrity | 5 | META-INF, never modify |
| keep-descriptor | 1 | `blackberry-tablet.xml` permissions/actions |
| keep-root | 1 | `system/xbin/btool` AutoRoot chain |
| replace-a11core | 1 | `system/bin/init` |

The exhaustive per-file table (path, size, sha256, disposition, note) is the
CSV. The complete executable/script table is the summary file.

### 1.1 The only file A11 replaces

`native/system/bin/init` (59,204 B stock). It is the exec target of
`native/sbin/android_launcher`:

```
android_launcher: setgroups; setregid(800); setreuid(800);
                  execle("/system/bin/init", "init", envp)
```

The real stock init runs as `android_root` (uid 800). `zygote` also runs as
android_root and switches per-app uids, so the player domain has the ability to
drop to an app uid. This is why `a11core` can run the app child as
`100111000:10011`.

### 1.2 The five stock daemons A11 keeps

`native/scripts/start-android-core.sh` is forked by `android_launcher` and
starts, in order:

```
lowmemorykiller  -> /dev/android/lowmemorykiller
android_resmgr   -> /data
epolld           -> /dev/android/epoll
logd             -> /dev/log/main, /dev/log/system
binder           -> /dev/binder
shrimp           -> (not waited on)
```

They are QNX-side bridge daemons, not Android `system_server`/zygote. They must
stay for three reasons:

1. `restart-android-core-wrapper.sh` checks `binder`, `init` and
   `lowmemorykiller` via `pidin`; if any is missing it runs
   `kill-android-core.sh`, which does `slay init` and can kill the A11 core.
2. `android_resmgr` mounts/provides `/data`; A11 now uses real `/data`.
3. AutoRoot v4's btool/pathtrust boot ritual is tied to this stock path.

`init` (A11 core) must therefore be named/visible as init and keep those
daemons alive.

### 1.3 Stock boot/launch chain

```
navigator / launcher
  -> /pps/services/launcher/control   msg::start, dat::sys.android..., ORIENTATION=0
  -> sbin/android_launcher
       -> fork scripts/restart-android-core-wrapper.sh
       -> exec /system/bin/init android_core
  -> init reads native/init.cfg (AOSP 4.3 init.rc)
       -> servicemanager, zygote, system_server, drmserver, mediaserver,
          installd, keystore, bootanimation, dumpstate...
```

`init.cfg` services are exactly what A11 must NOT start. `a11core` does not
read `init.cfg`.

### 1.4 Stock shell/card contract

The shell (`sys.android.shell.gYABgCWpLq.7ipa6NFYT0JaLpt8`) is the visible BB10
card. It:

- creates the Screen window/group and its own EGL card child,
- opens `/pps/services/android/status?wait,delta`,
  `/pps/services/navigator/control?wait`, and
  `/pps/services/android/control?wait`,
- writes `msg=launch` with `android_uri`, `pid`, `angle`, `group_name`
  (`<shell-pid><dname>`) to the Android control object,
- expects the player to join `android.framebuffer` to that group and to publish
  status/window state.

The player core must create `/pps/services/android/control` early; otherwise
the shell's `open(...?wait)` blocks and the card progress stalls (observed at
80%).

Window contract:

```
stock player: screen_create_window_type(SCREEN_CHILD_WINDOW)
              screen_create_window_group(win, "pb-android-player-application-window")
              SCREEN_PROPERTY_ID_STRING = "android.framebuffer"
              join group <shell-pid><dname> from the launch message
```

`android.framebuffer` is a window ID string, not the group name. A11dispd
reproduces this exactly; no overlay/top-level window.

### 1.5 QNX touchpoints

| touchpoint | owner/perms observed | direction | A11 component |
|---|---|---|---|
| `/pps/services/launcher/control` | `apps:nto 660` | shell/navigator -> launcher | stock only |
| `/pps/services/android/control` | `android_system:android_system 660` | shell -> player | a11core creates; relay/dispd read |
| `/pps/services/android/status` | `android_root:android_system 664` | player -> shell | a11core writes; lowmemorykiller also writes daemon state |
| `/pps/services/navigator/control` | navigator | shell <-> navigator events | stock only |
| `/pps/system/installer/upd/current` | installer | upd job files | a11_registrar.sh |
| `/dev/android/lowmemorykiller` | `android_root` | start-script readiness | stock daemon |
| `/dev/android/epoll`, `eventfd` | android_system/root | start-script readiness | stock daemons |
| `/dev/binder` | android_system | 4.3 binder | stock daemon (kept) |
| `/data` | `android_system:android_system 771` | app data | a11_prepare_data.sh + runtime |
| `/data/data/<pkg>` | runtime uid 100111000:10011 771 | app data | real data (no fake root) |
| `/data/app-lib/<pkg>` | runtime uid 771 | native libs | real app-lib |
| `/dev/shmem/a11_launch_uri` | 0666 | relay -> app | relay/start player |
| `/dev/shmem/a11_group_name` | 0666 | relay -> display | relay |
| Screen | QNX Screen | card group | a11dispd |
| input server 127.0.0.1:4462 | loopback | touch -> app | a11dispd / a11artprobe |
| `/base/bin/__root`, `btool`, pathtrust | root/AutoRoot | boot root | addon marks payload |

## 2. A11 payload inventory

`/accounts/devuser/a11art` (pathtrust-marked at boot by the verified addon):

| artifact | size | role |
|---|---:|---|
| `a11core` | 5,428 (new build) | replacement for `system/bin/init`; status+control object, relay/registrar supervisor |
| `a11run` | 4,204 | setgid(10011)/setuid(100111000) + exec helper |
| `a11dispd` | 18,076 | player-mode Screen window/group, input server, display relay |
| `a11artprobe` | 162,512 | A11 ART single-process runtime |
| `faketest.jar` | 63,704 | A11Bridge/A11FakeKeyStore/MediaStore dex |
| `run_zygote.sh` | 2,954 | sets ANDROID_ROOT/DATA and execs a11artprobe |
| `a11_start_player.sh` | 1,319 | a11dispd + a11run -> app child |
| `a11_on_demand.sh` | 694 | single-instance launch lock |
| `a11_prepare_data.sh` | 1,093 | creates real `/data/data/<pkg>`, `/data/app-lib/<pkg>` |
| `a11_control_relay.sh` | 2,269 | reads player control, prepares data, starts player |
| `a11_registrar.sh` | 2,877 | stock installer manifest/icon hook |
| `a11_manifest_once.sh` | 670 | one-shot manifest/icon generator |
| `a11_stop_player.sh` | 277 | card close -> stop runtime |
| `androidlibs/` | 171 | A11 preload libs incl. real libhwui, libandroid_runtime |
| `syslib/`, `servlibs/`, `libs/`, `stubs/`, `shim/` | 16/238/41/52/4 | QNX/bionic shim and service libs |
| `apexroot/` | 1 | A11 APEX payload |
| `incoming/` | 3 | staged unaltered APKs (F-Droid, SkyTube, Telegram) |
| `root/` | - | A11 **system** image (framework/app/priv-app/tzdata/i18n), not app data |
| `root/data/` | - | legacy fake data; now migrated to real `/data`, no longer used |

A11 jars on the boot class path: framework.jar, services.jar, ext.jar,
telephony-common.jar, conscrypt.jar, faketest.jar, etc.

## 3. Real data model (fake data removed)

The 4.3 player does not use fake data: `installd` creates
`/data/data/<pkg>` (per-app uid, 771), `/data/app-lib/<pkg>`, and the app
process writes there. A11 originally pointed `ApplicationInfo.dataDir` at
`/accounts/devuser/a11art/root/data/data/<pkg>` because the direct-fork launch
skips Zygote/installd and the real dirs were never created. That was an A11
shortcut, not a stock requirement.

A11 is now rewritten to real data:

- `A11Bridge.java`:
  - `stagedDataDir(pkg)` -> `/data/data/<pkg>`
  - `ANDROID_DATA` default -> `/data`
  - `dataPath()`/`installApp()` -> `/data`
  - launch URI only from `/dev/shmem/a11_launch_uri` or `$ANDROID_DATA`
  - removed all `/accounts/devuser/a11art/root/data` fallbacks
- `run_zygote.sh`: `ANDROID_DATA=/data`; `ANDROID_ROOT` remains the A11 system
  image under the payload (system image, not data).
- `a11_prepare_data.sh`: creates real `/data/data/<pkg>` (files/cache/databases/
  shared_prefs/no_backup/code_cache/app_webview), `/data/app-lib/<pkg>`,
  `lib -> /data/app-lib/<pkg>`, chowns `100111000:10011`, chmod 771.
- `a11_start_player.sh`: starts `a11dispd` in the player domain and the ART
  child through `a11run 100111000 10011`.
- `a11_install.sh` / `stage_telegram.sh`: stage into `/data/data` and
  `/data/app-lib`, not `root/data`.
- Existing F-Droid/SkyTube/Telegram/MapProbe data was migrated from
  `/accounts/devuser/a11art/root/data/data/*` to `/data/data/*` and chowned.
  Verified: `/data/data/org.fdroid.fdroid` and
  `/data/app-lib/org.fdroid.fdroid` are `100111000:10011 771`.

The A11 process therefore uses the real kernel uid and real `/data` paths;
the Android framework's internal `app.uid` remains an emulated value.

## 4. A11 vs stock: component mapping

| stock component | A11 replacement | status |
|---|---|---|
| `system/bin/init` (4.3 init) | `a11core` | replacement written; exec seam under test |
| `init.cfg` services | none | A11 does not start servicemanager/zygote/system_server |
| `app_process`/zygote | none | single-process direct launch |
| `system_server` | none | A11Bridge fake services |
| `installd` | `a11_prepare_data.sh` + A11Bridge install | real `/data` dirs |
| `servicemanager`/binder services | none | A11Bridge in-process services |
| `libbionic`/`linker` | `shim/libc.so`, `ldqnx.so.2` | A11 shim |
| `libhwui`/`libandroid_runtime` | real 6.4 MB libhwui + A11 libs | preloaded |
| start script daemons | stock script unchanged | kept |
| restart supervisor | stock unchanged | kept |
| `android_launcher` | stock unchanged | exec seam |
| shell/navigator/card | stock unchanged | untouched |
| 4.3 installer | `a11_registrar.sh` + A11Bridge generator | hooked |
| `btool`/pathtrust | stock + boot addon | verified trusted |
| app data | `/data/data/<pkg>` | rewritten; no fake data |

## 5. 80% stall forensics (2026-11-09)

Observed after the first card tap with `a11core` installed as init:

- shell process `sys.android.shell` pid 26894338 was alive; card at 80%.
- `/pps/services/android/status`:
  `mode::daemon`, `state::initializing` (written by lowmemorykiller).
- `/pps/services/android/control` did **not exist**.
- `/dev/android/lowmemorykiller`, `epoll`, `eventfd` existed.
- slog2 had `android_core.*`, `epolld.*`, `shrimp.*` buffers from 13:39-13:41,
  i.e. the stock start script daemons ran.
- `/dev/shmem/a11_core.log` did **not exist** and no `init` process existed.
- `android_launcher` was not running.

Conclusion: the card's shell started the stock core-start script (daemons
logged), but the player core never entered `a11core` (no log) and the control
object was never created. The card then stalled waiting for the player handoff.

A direct write of the official launcher `msg::start` message did not start the
player either, and restoring the stock `init` (59,204 B) did not change that.
The shell/card host was wedged after the core was killed; a fresh shell/card
(or reboot) is required for a valid test. The direct PPS write is not equivalent
to the shell's own `launchAP` path.

Two separate questions must be tested cleanly:

1. Does the platform accept a replaced `system/bin/init` and exec `a11core`?
   The earlier "a11core ran" log may have been a manual launch, so this is not
   yet proven.
2. Does `a11core` create the control object and status early enough for the
   shell to hand off the launch message?

`a11core` now creates `/pps/services/android/control` (O_WRONLY|O_CREAT 0666,
writes `@control`) and publishes the stock status keys before starting the
relay/registrar. It must be rebuilt/redeployed for the next test.

## 6. Decisive next test

1. Reboot with stock `init` (clean shell/launcher state) and confirm a card tap
   starts 4.3 (baseline: status `state::running`, `android_launcher`/init
   present).
2. Swap `system/bin/init` to the new `a11core` via rename (the running stock
   init keeps its inode); keep `init.stock.busy` and
   `/var/rootdata/a11_backup/init.stock.latest`.
3. Close/kill the 4.3 core, tap the F-Droid card, and check:
   - `/dev/shmem/a11_core.log` contains `a11core start uid=800`;
   - `/pps/services/android/control` exists;
   - `/pps/services/android/status` shows `state::running`;
   - `a11_control_relay.log` shows the launch URI and `pkg=`;
   - `zy_boot.txt`/`a11dispd.log` show launch/display;
   - `/data/data/org.fdroid.fdroid` mtimes change.
4. If `a11core` still never logs, the launcher is rejecting the replaced
   binary; the alternate injection points are:
   - the v4 `libslog2.so.1` preload/hijack pattern inside the player app,
   - a library the stock init loads before reading `init.cfg`,
   - or the stock `start-android-core.sh` execution path (append, not replace).

## 7. Open gaps

- Control object creation and the shell handoff are now implemented in
  `a11core` but not yet tested through a fresh card.
- `a11_prepare_data.sh` chown ability from the player domain (android_root) is
  not yet proven; if it fails, the migrated dirs still work for the current
  packages, but new installs need a root data helper.
- `a11dispd` runs in the player domain as android_root; the ART child runs as
  100111000 via `a11run`. Display/input sharing between the two must be
  revalidated after the uid split.
- Physical touch has still not been validated end-to-end.
- The stock installer registrar/icon path is wired but not revalidated after
  the real-data change.

---

## Appendix A - key stock files and their interfaces

| file | role | A11 disposition |
|---|---|---|
| `native/sbin/android_launcher` | sets env/uid 800, forks restart wrapper, execs init | keep; exec seam |
| `native/scripts/start-android-core.sh` | starts 5 QNX bridge daemons | keep |
| `native/scripts/restart-android-core-wrapper.sh` | checks binder/init/lowmemorykiller; restarts | keep |
| `native/scripts/kill-android-core.sh` | slays init and system/bin processes | keep |
| `native/scripts/launch-app.sh` | navigator invoke helper | keep |
| `native/system/bin/init` | 4.3 init; reads init.cfg | replace with a11core |
| `native/system/bin/binder` | QNX binder resmgr | keep daemon |
| `native/system/bin/lowmemorykiller` | memory/readiness | keep daemon |
| `native/system/bin/android_resmgr` | /data resource manager | keep daemon |
| `native/system/bin/epolld` | event loop | keep daemon |
| `native/system/bin/logd` | log device | keep daemon |
| `native/system/bin/shrimp` | Android service bridge | keep daemon |
| `native/system/bin/app_process` | zygote runtime | not used |
| `native/system/bin/system_server` | Android system server | not used |
| `native/system/bin/servicemanager` | binder service manager | not used |
| `native/system/bin/installd` | creates /data dirs | replaced by a11_prepare_data/bridge |
| `native/system/bin/keystore` | keystore daemon | replaced by A11FakeKeyStore |
| `native/system/xbin/btool` | AutoRoot pathtrust/root | keep |
| `native/init.cfg` | 4.3 service list | not read |
| `native/blackberry-tablet.xml` | app permissions/actions/assets | keep |

## Appendix B - complete inventory references

- Full 1,087-file table: `notes/a11-player-43-file-inventory.csv`
- Executable/script table: `notes/a11-player-43-file-inventory-summary.md`
- Stock shell/player contract: `notes/stock-shell-player-contract.md`
- Architecture map: `notes/player-architecture-map.md`
- Full plan/evidence: `notes/a11-app-player-plan.md`


## 8. Exec integrity barrier (2026-11-09, decisive)

The player domain enforces executable integrity that scripts are exempt from.
Verified by direct experiment:

| object | change | result in player domain |
|---|---|---|
| `native/scripts/start-android-core.sh` | modified (trace, A11 handoff) | executes normally |
| `native/scripts/restart-android-core-wrapper.sh` | modified (non-fatal call) | executes normally |
| `native/system/bin/init` | replaced with static a11core | `exec init` reached, no process/log, silently rejected |
| `native/system/bin/init` | replaced with a shell script | same silent rejection |
| `native/system/bin/app_process` | replaced with static a11core | `Operation not permitted` |
| `/accounts/devuser/a11art/a11core` | direct exec from start script | `Operation not permitted` |
| stock `system/bin/lowmemorykiller`, `binder`, etc. | unchanged | execute normally |

Exact launcher evidence:

```
android_launcher: forking daemon launcher script
android_launcher: daemon launcher script completed
android_launcher: exec init
(no init process, no /dev/shmem/a11_core.log)
```

and from the start-script handoff:

```
start-android-core.sh[25]: /system/bin/app_process: Operation not permitted
start-android-core.sh[26]: /accounts/devuser/a11art/a11core: Operation not permitted
```

Conclusion: replacing or adding an executable in the player tree does not work
even with pathtrust marks. Only the shipped, trusted binaries execute. The A11
runtime must therefore enter the player process by **loading code**, not by
replacing an executable.

The proven precedent is AutoRoot v4 itself: it hijacks
`native/lib/libslog2.so.1` in `sys.appworld` to run btool at boot. Libraries
are not covered by the same executable-integrity check.

### 8.1 Viable injection paths

1. **LD_PRELOAD hook (preferred).** The stock start script (which executes)
   launches a trusted QNX binary such as `/bin/sh`, `/system/bin/sh` or a
   stock daemon with `LD_PRELOAD=/system/lib/liba11hook.so`. The hook runs as
   the app uid in the player domain and can load the A11 runtime as a shared
   library.
2. **Replace an app library** (`libslog2.so.1` / another library loaded by the
   player app) with a shim that starts A11. This is the AutoRoot pattern.
3. **Repurpose a trusted stock interpreter** (app_process) with the A11
   bootclasspath/libs, if its loader path can be redirected; this is the least
   proven option.

The hook/runtime must be built as QNX shared libraries, not PIE executables.
`a11artprobe` already contains the ART/QNX glue; it needs a shared-library
entry point (`a11_main`) and a small `liba11hook.so` constructor that loads it.

The next test is an LD_PRELOAD probe: a QNX shared library constructor that
writes `/dev/shmem/a11_preload_test.log`, preloaded into `/bin/sh` from the
stock start script.


## 9. The exec mechanism: QNX pathtrust (definitive, 2026-11-09)

`/proc/boot/pathtrust` help text, verbatim:

```
%C - Designate trusted file systems
-q -t {[!]<file>} [lockdown]
For each <file>, mark the underlying file system as trusted. If
'!' is specified on the <file>, that particular file is marked as trusted
rather than the whole file system.
...
NAME=pathtrust
DESCRIPTION=Designate trusted file systems for memory mapped files
```

This is the gate. It is **not** ordinary Unix mode/root permission:

- The kernel/loader refuses `exec` / `mmap(PROT_EXEC)` for files whose
  filesystem (or inode, with `!`) is not in the per-boot trust table.
- Root gets `EPERM` too if the file is untrusted (session75: a newly uploaded
  ELF on `/accounts/devuser` returns EPERM even as root).
- Trust is **per boot** and **per inode**: after a rewrite, the new inode is
  untrusted; `pathtrust` must be run **after the final write**. Marking a
  directory does **not** recursively trust its children.
- Scripts are exempt in practice: the trusted `/bin/sh` binary is what is
  mapped executable; the script itself is read as data. That is why modified
  `start-android-core.sh` and the supervisor wrapper always ran.
- Libraries are also executable mappings and need the same trust; the stock
  app libraries are trusted at boot. AutoRoot's `libslog2.so.1` hijack works
  because it is an existing trusted app file/inode.

Live proof (root):

```
'/accounts/devuser/a11art': trusted           # directory
'/accounts/devuser/a11art/a11core': untrusted # file, after upload
pathtrust "!/accounts/devuser/a11art/a11core"
'/accounts/devuser/a11art/a11core': trusted
```

Directory trust is not inherited; each executable/library needs its own mark
after its final write.

### 9.1 Why the player domain still refused `/accounts` binaries

The player app runs in its own filesystem/mount view. Root marked
`/accounts/devuser/a11art/a11core` trusted and `-t` reports trusted, but the
player domain still returned `Operation not permitted`. The app also cannot run
`pathtrust` itself (`/proc/boot/pathtrust: Permission denied` from the start
script), so it cannot mark its own view.

The working placement is the **player app tree itself**:

```
/apps/sys.android.gYABgKAOw1czN6neiAT72SGO.ns/native/scripts/a11core
pathtrust "!<that path>"      # after the final cp
```

and exec it by its real path (`$appdir/scripts/a11core`), not
`/system/scripts/...`:
`/system` maps to `native/system`, not the native root. The proof:

```
UIDLOG: a11 final handoff pid=105779421 appdir=/apps/.../native
        a11core pid=105783521
CORE:   a11core start pid=105783521 uid=100111000 gid=10011
        relay pid=105795815
        registrar pid=105795822
```

So a replaced binary **does** run when it is (a) in the app tree, at the path
the app sees, and (b) marked with pathtrust after its final write.

### 9.2 What remains at the 80% stall

The exec problem is solved; the current failure is AP readiness, not trust:

```
a11core start uid=100111000
status open errno=13 (Permission denied)
control open errno=13 (Permission denied)
```

a11core starts **before** `/pps/services/android/status` and `control` exist.
As app uid it cannot create them in `/pps/services/android`; the stock init or
launcher PPS initializer creates them later. a11core needs to:

1. retry opening/writing `status` and `control` until they exist,
2. publish the stock status keys (`state::running`, `initializing:b:false`,
   `mode::normal`),
3. keep `/dev/android/lowmemorykiller` present (the shell's `waitForAP`
   checks it; the stock lowmemorykiller exits "due to shrink" when no 4.3
   core is present),
4. then the shell writes `android_uri`/`group_name` to control and the relay
   launches a11dispd/a11artprobe.

The in-tree `a11core`/relay/registrar are already running as uid 100111000 in
the player domain; only the PPS readiness ordering is missing.
