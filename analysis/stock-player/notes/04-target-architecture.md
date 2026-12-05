# Target architecture: stock signed host, post-root A11 runtime, stock APK install path

Status: proposal for approval. **No device changes were made in this pass.**
Date: 2026-11-09.

This document answers the "new manifest option / parallel player" question and
replaces the earlier "replace `system/bin/init` permanently" sketch with a
stock-first, post-root cutover that preserves the AutoRoot/btool chain.

---

## 0. One-page answer

**Do not ship a parallel player or a new manifest entry-point type as the
production path.** The launcher's verification, authman capability, and QNX
pathtrust gates still apply to any new package, and BlackBerry signing is dead.
A new `EntryPointType`/`LaunchDelegate` is a real launcher extension point, but
it cannot turn an unsigned app into a launchable app, and it does not redirect
the existing `android://` cards.

**Use the RIM-signed `sys.android` package as the host.** Keep its manifest,
`META-INF`, `META-INF`-listed assets, shell/card, installer, catalogue, and the
stock 4.3 start path. After the stock 4.3 runtime has booted and AutoRoot has
applied root, the `restart-android-core.sh` cutover stops the 4.3 runtime and
starts the A11 runtime **inside the same player domain**. The stock app
identity, the `android_player` capability, the PPS card contract, and the root
chain are preserved.

The APK user flow is the normal BB10 flow:

```text
user taps .apk
  -> stock App Installer / Apk2Bar
  -> A11 parser-only manifest+icon service answers apk::create_manifest
  -> stock installer creates a normal Qnx/Android card in the normal drawer
  -> user taps the card
  -> stock shell creates the card window/group
  -> A11 player reads android_uri/group_name, joins the card group
  -> A11 runtime installs/launches the activity in the card
  -> physical touch is delivered through the stock Screen/input path
```

The acceptance test is the user's: **the user taps the APK, installs it, and
launches it from the normal card.** Nothing in this plan installs an app on
their behalf.

---

## 1. What is proven, and what is not

### 1.1 Proven

- The stock `sys.android` app is the only trusted Android host:
  - `Package-Name: sys.android`, `Package-Version: 10.3.3.213`
  - `Entry-Point: app/native/sbin/android_launcher`
  - `Entry-Point-Type: Qnx/Elf`
  - `Entry-Point-User-Actions: access_shared,android_player`
  - `Entry-Point-System-Actions: run_native,permanent,hidden`
  - `Application-Development-Mode: false`
  - every asset is listed in `MANIFEST.MF` with a SHA-512 digest.
- The launcher performs package verification itself:
  - `pv_package_verify_init`, `verify_package`, `verify_manifest_digest`,
    `verify_assets`, `verify_file`;
  - CMS/X.509 chain via `tp_CmsSignedDecode*`, `tp_X509CertDecode*`,
    `crypt_verify_named_signature`, `crypt_verify_signature_and_cert_chain`;
  - `Package-Author`, `Package-Author-Id`, `Application-Development-Mode`,
    `devmode_is_author_valid` -> `/pps/system/development/control`,
    `msg::check_author`;
  - `authman` capability requests (`/dev/authman`,
    `cap_authman_getcap_allowed`, `allow_android_launch`);
  - `launch_binary` -> `posix_spawn` -> QNX loader/pathtrust.
- The exact signed `sys.android` BAR installs (`result::success`, version 213,
  correct modes and signatures), but in the session-76 incident it did not
  restore the launcher/navigator UI or AutoRoot root. A reflash was required.
  Reinstalling the player BAR is not a recovery or upgrade mechanism.
- The unsigned installer only bypasses install-time digest/signature checks.
  The launcher still refuses a test app/dev app with no valid debug token. With
  BlackBerry signing gone, a new app cannot obtain that token.
- QNX pathtrust is per boot, per filesystem/inode. Writing a new inode (copy,
  rename, install) makes it untrusted; overwriting an existing trusted inode in
  place preserves trust. Scripts are read as data by a trusted `/bin/sh`, so
  scripts are exempt in practice. The stock player tree is writable as root and
  is the player domain's own filesystem view.
- The working A11 exec placement is **inside the player app tree**. A11 code at
  `.../native/scripts/a11core` ran as uid `100111000`/gid `10011` after
  `pathtrust "!<path>"`; binaries under `/accounts/devuser` were still denied
  in the player domain.
- The stock shell/card contract works: the shell creates
  `pb-android-player-application-window`, sets the ID string
  `android.framebuffer`, and sends `msg=launch`, `android_uri`, `pid`, `angle`,
  `group_name` on `/pps/services/android/control`. The A11 display daemon
  joined the real shell card group
  (`<shell-pid><dname>`) with `rc=0` and rendered app frames.
- The stock installer's `apk::create_manifest` request/response was confirmed
  live. The A11 manifest generator produced a factory-shaped manifest and real
  adaptive icon for F-Droid. The stock card path succeeded for an API-18
  MapProbe test APK, including `registeredapps`, `appdetails`, and navigator
  entries.
- AutoRoot v4 root is applied through the stock player start chain. The
  `btool`/`/base/bin/mount`/pathtrust ritual must run before the 4.3 runtime is
  stopped. Replacing `start-android-core.sh` with a no-op or permanently
  replacing `system/bin/init` broke that chain and lost root.

### 1.2 Not yet proven

- A modern, unaltered full APK (Telegram/SkyTube) installed by the stock
  installer and launched end-to-end in the stock card.
- The stock installer's 4.3 `Apk2Bar` path for a modern APK before the
  `apk::create_manifest` hook. The hook is proven; the 4.3 pre-parser is not.
- Physical touch into a visible stock card. Synthetic touch and group join are
  proven; the user's finger has not yet been the input source end-to-end.
- The A11 single-process runtime's remaining native/hwui gaps for Telegram and
  SkyTube:
  - Telegram native init needs additional shim symbols; entropy/pthread/
    getifaddrs blocks were addressed but not all are closed.
  - SkyTube legacy needs real hwui/vtable/JNI behavior; the stub hwui path
    reached `MainActivity` but not a clean visible/touch-complete app.
  - Full A11 `system_server` + Home + app exceeded the 3 GB device memory and
    could disturb QNX; the single-process player is the chosen path for that
    reason, but it is not feature-complete.
- The live device state after the user's latest restart/stage. The current
  SSH key enrollment is being rejected (`Permission denied (publickey,
  keyboard-interactive)`), so this pass did not verify root, the player tree,
  or the staged A11 payload. No runtime change was attempted.

---

## 2. Why a new manifest type / parallel player is not the production route

### 2.1 The extension point is real

`/base/sbin/launcher` reads `/etc/system/config/launcher.cfg` and
`/etc/system/config/launcher_caps`. The live/local config contains:

```ini
[LaunchDelegate]
name=cascades
exe_path=/bin/cascades
kind=zygote
interface_path=/dev/cascades
restart_delay_ms=2000
launches_per_instance=0
capabilities=is_launch_delegate allow_mlock_ability
package_name=sys.launch_delegate.cascades
group_name=cascades
debug=false

[EntryPointType]
type=qnx/elf
cmd_template=%b %a
launch_method=native

[EntryPointType]
type=qnx/cascades
cmd_template=%e %a
launch_method=delegate,cascades
```

The parser (`FUN_00022528`) supports `[LaunchDelegate]` and
`[EntryPointType]` sections, fields `name`, `kind`, `interface_path`,
`exe_path`, `restart_delay_ms`, `launches_per_instance`, `group_name`,
`capabilities`, `package_name`, `start_timeout_ms`, `argv`, and
`cmd_template`/`launch_method`. `launch_method` accepts `native`, `binary`, and
`delegate,<name>`. The delegate spawn path uses `posix_spawn` with
`setgroups`/`setcred`, and the delegate must have `is_launch_delegate` and a
real authman `package_name`.

### 2.2 Why that does not solve this device

1. **The config is read-only OS image data.** `/etc` -> `/base/etc`; `/base` is
   an `rcfs` mount. Editing `launcher.cfg` in place fails even as root. It
   would require an rcfs overlay of `/base/etc` (AutoRoot already does a
   smaller overlay for `/base/bin`), plus a launcher restart. That is a
   boot-level OS modification with a new failure surface.
2. **A new app still has to pass `verify_package`.** A new manifest type only
   tells the launcher how to launch an app that the installer accepted and the
   launcher verified. It does not bypass the manifest digest, CMS/X.509 chain,
   `Package-Author`, `Application-Development-Mode`, debug-token, authman, or
   pathtrust checks. New apps cannot be signed, and the debug-token service has
   no valid author to approve.
3. **The stock cards are hardcoded to `sys.android` and `android://`.** The
   shell starts the `sys.android` player and sends `android_uri` to it. A new
   `Qnx/A11` entry-point type would need a different shell/card host or
   per-card editing. The stock shell is not going to route existing Android
   cards to a new package just because a config type exists.
4. **A `LaunchDelegate` redirect is not a bypass.** It could point the
   `sys.android` launch at another executable, but that executable must still
   be a trusted file and run under an authman-approved package identity. A
   newly installed player cannot be trusted; a stock binary plus a script
   ultimately needs the same in-tree/trusted payload as the stock-host design,
   with more config/authman moving parts.
5. **Reinstalling the player destroys the cache/signature state.** The session-76
   incident proved that a new BAR/tree does not restore the preinstalled base
   trust, and it can break the root chain. The stock preinstalled tree must be
   reused in place.

**Conclusion:** a parallel player is only a packaging experiment. It is not a
shorter path to the user's APK-install/launch test. The stock signed host is
the production route; the A11 runtime can still be packaged as a parallel
`Qnx/Elf` app later if signing/trust ever returns, using the same runtime and
card contract.

---

## 3. Recommended architecture

### 3.1 Layer diagram

```text
RIM boot / QNX / BB10
  sys.navigator, launcher, installer, catalogue, Screen, input, PPS,
  authman, power/telephony, AutoRoot/btool          (all stock)
        |
        v
stock signed sys.android app (do not reinstall, do not rewrite manifest)
  native/sbin/android_launcher                       (stock)
  native/scripts/start-android-core.sh               (stock)
  native/scripts/restart-android-core-wrapper.sh     (stock)
  native/scripts/restart-android-core.sh             (fail-open cutover; stock copy alongside)
  native/system/bin/init                             (stock 4.3)
  native/system/xbin/btool, AutoRoot mount overlay   (stock)
        |
        |  boot phase 1: stock 4.3 starts, btool applies root
        |  boot phase 2: cutover wrapper waits for root/status,
        |                stops 4.3, starts A11 in the same player domain
        v
A11 player boundary (same sys.android package/uid/capabilities)
  a11core / relay: control/status, lifetime, installer registrar
  a11artprobe: one ART VM for one app (no system_server/zygote/Home)
  a11dispd: QNX Screen child window android.framebuffer,
            joins shell group_name, input server 127.0.0.1:4462
        |
        v
stock sys.android.shell card (the only visible UI)
  creates pb-android-player-application-window and <shell-pid><dname>,
  writes msg=launch/android_uri/group_name, reads status
```

### 3.2 Boot sequence (two phases, stock first)

**Phase 1 - stock 4.3 and AutoRoot**

1. Boot BB10 normally. The stock `sys.android` app starts through the normal
   launcher path:
   `android_launcher` sets uid/gid 800 and supplementary groups, forks
   `restart-android-core-wrapper.sh`, then execs stock `/system/bin/init`.
2. The stock `start-android-core.sh` starts the QNX bridge daemons:
   `lowmemorykiller`, `android_resmgr` (mounts `/data`), `epolld`, `logd`,
   `binder`, `shrimp`.
3. AutoRoot's `/base/bin/mount` -> `btool` ritual runs. `btool` patches
   pathtrust and marks the root helpers; the `/var/addons/.../init/start.sh`
   boot hook runs as root.
4. The stock 4.3 core reaches `state::running`; the stock shell/card can open
   ordinary Android apps. This proves root and the platform are healthy before
   any A11 switch.

**Phase 2 - post-root A11 cutover**

5. The cutover lives in `native/scripts/restart-android-core.sh`, the script the
   stock `restart-android-core-wrapper.sh` calls from the player domain. A
   stock copy (`restart-android-core.stock.sh`) is kept. The cutover wrapper:
   - runs the stock copy first, so 4.3 and the btool/AutoRoot chain start
     exactly as stock;
   - waits for AutoRoot root (a root marker or a successful `/base/bin/__root`
     probe);
   - waits for the stock player to reach `state::running` and the
     launcher/navigator to be up.
6. If root is not available, the wrapper exits and leaves 4.3 running. This is
   the fail-open rule. Root/UI recovery must not depend on A11.
7. If root is available, the wrapper stops only the 4.3 Android runtime with
   the factory stop path (`stop-android.sh` / `kill-android-core.sh`). It does
   not kill QNX navigator/launcher/telephony/power/btool.
8. The wrapper starts the in-tree A11 boundary (`a11core`/relay + `a11dispd`)
   in the player domain. The stock `sys.android` package, its uid 800 context,
   its supplementary groups, and its `android_player` capability are reused.
   The stock `init` is left in place; if the wrapper fails before the stop, the
   stock 4.3 runtime still starts normally.
9. The A11 core publishes `/pps/services/android/status` (`state::running`,
   `initializing`, `mode`) and services `/pps/services/android/control`
   (launch URI, group name, close events).
10. When a card is tapped, the stock shell writes `android_uri` and
    `group_name`; `a11dispd` joins the shell group and the A11 runtime launches
    the activity. On `windowClose`/`closeWindow`, the A11 core stops the app
    runtime/display daemon and exits so QNX reclaims the memory.

The cutover is intended to happen at the **boot-time player start, before the
first card**. If a card is already active when the wrapper switches, the A11
relay must read the current `android_uri`/`group_name` from the control object
and join that card; otherwise it waits for the next card. The stock shell is
never asked to create a second card for the switch.

**Why stock first?** AutoRoot v4 obtains root through the stock 4.3 start
chain. If 4.3 never starts, btool never runs, root disappears, and the next
boot cannot recover the player. The session-76 incident is the proof. The
stock-first phase makes root a precondition for A11, not a casualty of it.

### 3.3 What exactly changes on disk

Only these classes of change, in order of preference:

1. **Add** A11 runtime files under the stock player's private tree, e.g.
   `native/a11/`:
   - `a11core` (relay/status/control/lifetime/registrar)
   - `a11artprobe` (single-process ART/API 30 runtime)
   - `a11dispd` (Screen/input daemon)
   - A11 native libraries and JAR/dex payload
   - parser/registrar scripts.
   The executables and shared libraries are marked with
   `pathtrust "!<path>"` **after the final write**. Scripts remain data and run
   through the trusted `/bin/sh`. Only ELF executables and shared libraries
   need the in-tree/trusted placement; JARs, resources, APK data, and the A11
   system image can remain in the app data tree if they are readable. The
   current `/accounts/devuser/a11art` data tree can be reused for those
   non-executable parts.
2. **Replace only** `native/scripts/restart-android-core.sh` with the
   fail-open cutover wrapper. Keep the factory copy at
   `native/scripts/restart-android-core.stock.sh` and in
   `/var/rootdata/a11_backup/`. The wrapper runs the stock copy first, checks
   root, then switches to A11. The stock
   `restart-android-core-wrapper.sh`, `start-android-core.sh`,
   `android_launcher`, and `system/bin/init` are not modified.
3. **Do not modify** `META-INF/MANIFEST.MF`, `AUTHOR.*`, `RDK.*`, the app
   descriptor, `android_launcher`, `system/bin/init`, `init.cfg`, `btool`, or
   the stock QNX daemons.
4. **Do not install** another `sys.android` BAR and do not replace the player
   with a new package.

The one stock script changed is `restart-android-core.sh`. It is data executed
by the trusted `/bin/sh`, not a signed executable. It is a deliberate,
documented exception to the session-76 "do not touch the start path" rule,
with these guardrails: the factory copy runs first; root is checked before
4.3 is stopped; the stock `init` and `start-android-core.sh` are untouched; a
failure leaves or restarts 4.3; and the factory copy is one `cp` away from
rollback. If this exception is not acceptable, the only alternative is a
manual post-boot cutover command (no persistent wrapper) until a separate
root-independent boot trigger is proven.

If the in-tree payload cannot be made to exec in the player domain, the
fallback is the AutoRoot-style **in-place trusted-inode content swap**: overwrite
one existing, already-trusted player library/executable in place (same inode,
same owner/mode), with the stock file backed up, after root. Do not use
`cp`+`rename` or install a new inode. This is not the first choice because it
loses the stock binary and is harder to audit; the in-tree new files are
preferred because they leave the stock tree intact.

### 3.4 Launcher verification and the trust cache

The launcher's cache is keyed by the package manifest timestamp, manifest gid,
and a TTL. Its own strings show:

```text
cache invalidated (manifest_timestamp couldn't be determined)
cache invalidated (time to live expired)
cache invalidated (failed to stat manifest)
cache invalidated (manifest timestamp has changed)
cache invalidated (manifest gid has changed, cached package_gid=%d, actual=%d)
```

`verify_package` checks the cache first; on a cache hit it skips the
`verify_assets` digest walk for the package. This is why the stock tree's
scripts could be modified and still run. The strongest precedent is AutoRoot
v4 itself: it overwrites `sys.appworld`'s `libslog2.so.1` in place and that
hijack survives reboots without re-signing the app. A preinstalled system
app's listed asset can therefore be changed in place as long as the manifest
itself is untouched and the launcher's package cache stays valid. The
architecture nevertheless minimizes such changes: new unlisted files are
preferred, and `restart-android-core.sh` is the only listed script changed.

Concretely:

- leaves `META-INF/MANIFEST.MF` and its timestamp/gid untouched;
- does not reinstall the package;
- adds new, unlisted files rather than replacing listed assets;
- if it ever must replace a listed asset, writes in place (same inode) and
  accepts that an explicit cache invalidation would expose a digest mismatch.

This is an evidence-backed assumption, not a license to rewrite the stock
manifest. The first gate after approval is to re-check the cache behavior on a
stock boot before any A11 switch.

### 3.5 Player/card/display/input contract

The stock shell is unchanged. The A11 boundary must reproduce:

- `/pps/services/android/status`: `state`, `initializing`, `mode`,
  `fullscreen`, AP/window state. The shell's `waitForAP` reads this and
  `/dev/android/lowmemorykiller`.
- `/pps/services/android/control`: reads `msg=launch`, `android_uri`, `pid`,
  `angle`, `group_name`; handles `windowActive`, `windowInactive`,
  `windowClose`, `closeWindow`, orientation/screenshot events.
- Screen: `screen_create_window_type(SCREEN_CHILD_WINDOW)`, group
  `pb-android-player-application-window`, ID string `android.framebuffer`,
  then `screen_join_window_group(win, group_name)`.
- Input: the player input server on `127.0.0.1:4462`;
  `MTOUCH_TOUCH=100`, `MTOUCH_MOVE=101`, `MTOUCH_RELEASE=102`. Physical touch is
  the acceptance gate; synthetic injection is not proof.
- Lifetime: card close -> stop the A11 runtime/display; QNX frees the memory.
  One app at a time; no A11 Home, no system_server, no zygote farm.

### 3.6 APK install and launch (the user's real test)

**Install (user taps the APK):**

1. The user taps an unaltered `.apk` in Downloads/SD/browser.
2. The stock App Installer creates `/var/android/<dir>` and writes an
   `apk::create_manifest` request under `/pps/system/android/upd/current`.
3. The A11 registrar (running in the player domain) starts a **parser-only**
   A11 process. It uses the A11 `PackageParser`/`Resources` to extract:
   package, version, label, launcher activity, min/target SDK, ABI,
   permissions/features, signature status, and the real icon
   (adaptive/vector/PNG).
4. It writes the factory manifest and assets:
   - `META-INF/MANIFEST.MF` with correct SHA-512 asset digests;
   - `native/icon.png` (144x144) and `android/res/{160,240,320,480}/...`;
   - `Entry-Point-Type: Qnx/Android`;
   - `Entry-Point: android://<pkg>?activity-name=<activity>`.
5. It replies `apk::done_manifest`, `result::success`, `uri::...`.
6. The stock installer creates a normal card, icon, `registeredapps`,
   `appdetails`, and navigator entry. The card appears in the normal drawer.
7. If the stock 4.3 `Apk2Bar` rejects a modern APK before the hook, the
   fallback is a hidden `.apk` MIME handler/prepared-BAR intake that uses the
   same A11 parser and submits a normal `action::install` job. It still uses
   the stock installer/catalogue and creates a normal card; it is not a
   visible second app.

**Launch (user taps the card):**

8. The stock shell starts the `sys.android` player and writes `android_uri` /
   `group_name` to `/pps/services/android/control`.
9. The A11 core finds the card APK under `/apps/<dname>/android/*.apk`,
   stages it into the A11 data/app-lib paths, and either installs it into the
   A11 PM scan path or uses the proven direct-launch/`LoadedApk` path. The
   target is one app process, no Android Home/system_server.
10. `a11dispd` joins the shell card group and the runtime renders the
    activity; physical touch/back/close work through the stock Screen/input
    path.
11. If the app dies, the card shows an error/retry, not a permanent spinner.

**Constraints:**

- The APK is never modified, repacked, or resigned. Source/installed hashes
  must match.
- Single APK first; minSdk <= 30, 32-bit ARMv7 or universal. 64-bit-only and
  minSdk 31+ are rejected with a normal installer error.
- Split APK/App Bundle, OBB, and GMS-dependent apps are later gates, not the
  first acceptance test.
- Runtime permissions are handled by the A11 bridge/player policy (auto-grant
  for the user-selected app, or a minimal in-card prompt); no Android
  PermissionController/ExtServices process.
- The user installs and launches; the assistant does not install apps.

---

## 4. Rejected alternatives

| Alternative | Why not |
|---|---|
| New `Entry-Point-Type` in a new app manifest | New app still needs a valid signature/debug token; stock shell cards still point at `sys.android`; no routing change. |
| Parallel player package with `android_player` | Needs authman/rcfs changes and a trusted executable; new app cannot be signed; duplicates the card contract. |
| `LaunchDelegate` redirect of `sys.android` | Config is on read-only rcfs; delegate identity/capabilities must exist; target must be trusted; more moving parts than the stock host. |
| Reinstall the exact signed BAR | Session-76 proved it does not restore the launcher/navigator/root chain; a reflash is the reliable recovery. |
| Permanently replace `system/bin/init` with A11 | 4.3/AutoRoot start path must run first; a permanent replacement can break root on the next boot. Only use a post-root, reversible switch. |
| Run A11 `system_server` + 4.3 together | Memory wall and QNX process-table interference; one app at a time is the requirement. |
| Full-screen/overlay A11 Home | Violates the stock card requirement; overlay attempts were not composited above the stock card. |
| Set device `INSECURE`/patch the launcher | Unsupported security downgrade; not needed if the stock signed host is reused. |

---

## 5. Failure and rollback rules

1. **Root is the precondition.** The boot hook checks root before stopping 4.3.
   If root is absent, it leaves 4.3 running.
2. **Stock-first.** The stock 4.3 start script and `init` are kept. The
   cutover wrapper runs the factory `restart-android-core.stock.sh` before it
   stops 4.3; if it fails, the stock `init` still starts 4.3 normally.
3. **Fail-open.** If the A11 start fails, the hook runs the factory restart
   script again and leaves 4.3 available. It logs to `/dev/shmem` and the
   shared misc folder.
4. **Backups.** Before any file change, copy the stock file to
   `/var/rootdata/a11_backup/` and record its SHA-256/mode. The stock BAR and
   `init.4.3` backup are retained.
5. **No persistent broken init.** Do not leave a modified `system/bin/init` as
   the only boot path. If an in-place swap is used, restore the stock copy
   before the next boot or have the hook restore it before 4.3 starts.
6. **No reinstall.** Never use the unsigned/exact BAR installer to "fix" the
   player. Use the file-level backup/restore.
7. **Recovery.** If the player/root is lost, the reliable recovery is a full OS
   reflash. The user performs reboots/reflashes; the assistant does not.
8. **One runtime.** Stop 4.3 before starting A11; never run both.

---

## 6. Gates and acceptance

### Gate A - stock baseline (read-only)
- Stock 4.3 boots, card opens, root notification/`__root` works.
- SSH/Connect is re-established; the staged A11 payload is verified by hash.
- No A11 process, no player modification.

### Gate B - A11 in-tree exec proof (reversible)
- Add one harmless in-tree A11 probe, pathtrust it, execute it from the player
  domain, and remove it. No start-path change.
- Confirms the player domain can run the new in-tree payload.

### Gate C - stock-first cutover test (manual trigger)
- On a boot with root, manually stop 4.3 and start the A11 boundary from the
  player domain. No persistent hook yet.
- Confirm status/control, card group join, and A11 app launch.
- Rollback: restart 4.3 with the factory script.

### Gate D - user APK install
- The user taps a modern unaltered APK; the stock installer reaches the A11
  manifest hook; a normal card appears with the real icon/label.
- No assistant install, no repacked APK.

### Gate E - user APK launch
- The user taps the card; the app opens in the stock card.
- Physical touch works; close/relaunch works; no overlay.
- Test with a simple modern APK first, then SkyTube Legacy/Telegram.

### Gate F - persistence
- Install the restart-script cutover only after Gate C-E pass repeatedly.
- Reboot with the cutover; stock 4.3 bootstraps root, then A11 takes over.
- At least three clean boots/launches before calling it stable.

---

## 7. Open research items before implementation

1. Re-read the live `/etc/system/config/launcher.cfg` and
   `/etc/system/config/launcher_caps` (read-only) to confirm the current
   device's config and whether `/etc` is still rcfs. This pass has the local
   copy, not the live one.
2. Re-check the launcher verification cache on a stock boot: whether a modified
   non-manifest file and a modified listed file are re-digested at launch, and
   whether the `batch_verify` background pass runs before/after the first card.
3. Confirm the stock start script's btool/`mount` timing: when root is applied
   relative to `init`, and whether the background hook can safely wait for a
   root marker.
4. Confirm the in-tree A11 payload can be pathtrusted and executed from the
   stock player domain on this fresh image (Gate B).
5. Confirm the stock installer's `apk::create_manifest` path is reached for a
   modern APK before 4.3 `Apk2Bar` rejects it; otherwise implement the hidden
   intake fallback.
6. Close the A11 runtime gaps for the first target app (native libs, hwui,
   memory) before claiming the user test passes.
7. Validate physical touch and card focus with the user's finger.

---

## 8. What I need from the user

Choose one:

- **A (recommended):** approve the stock signed host + stock-first post-root
  A11 cutover; start with Gate A/B read-only/reversible work, then a manual
  cutover, then the user's APK install/launch test.
- **B:** insist on the parallel player/new manifest experiment first; I will
  document and prototype only the config/authman/trust gates, but it cannot
  produce a launchable unsigned player without a signing/trust bypass.

No apps will be installed and no runtime will be changed until you choose and
we complete the pre-change checks.
