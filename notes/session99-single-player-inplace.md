# Session 99 - single-player decision: modify the stock sys.android player in place

Date: 2026-11-10. Retail Passport E538, BB10 10.3.3.3216, AutoRoot v4,
launcher patched in memory by btool. Stock 4.3 tree restored; A11 runtime
currently stopped; unsigned `sys.a11screen` card installed and running.

## 1. What was proven this session

1. An unsigned BAR installs through the computer-side `upd` job and launches
   with `dev_mode: no`:
   `sys.a11screen` created a real 1440x1440 Screen window and stayed alive.
2. The first crash was our bug, not enforcement: the app's `bind(4470)` failed
   because the old A11 daemon owned the port. Fixed with `A11_PORT` and a
   non-fatal bind in app mode.
3. **Modified assets still launch.** The entry script of `sys.a11screen` was
   changed from 146 to 167 bytes, so its SHA-512 no longer matches
   `META-INF/MANIFEST.MF`. The patched launcher launched it and showed the
   green card. Signature/digest enforcement is bypassed for installed apps.
4. **Filesystem-level pathtrust works.** After
   `/proc/boot/pathtrust <a file under /apps>`, a brand-new file on `/apps`
   reported `trusted` immediately. One boot-time mark covers the whole A11
   payload.
5. **The installer reaches the manifest hook for modern APKs.** P0 with
   Telegram: the 4.3 parser logged `Requires newer sdk version #23`, but
   `installhandlerui` still generated `apk_manifest_*` requests.
6. **The root addon mechanism works.** `/var/rootdata/install.sh`/`installer`
   scans `/var/addons` and launches `init/start.sh` as root after root patches.
   The old `/var/addons/a11runtime/init/start.sh` ran at 02:00:37 and was
   removed afterwards; it can be recreated.

## 2. Signature question, answered

The CMS signature covers `MANIFEST.MF`, which covers the asset SHA-512 digests.
Any payload change invalidates it. There is no way to modify the signed BAR and
keep the signature valid.

It does not matter:

| Layer | Check | State |
|---|---|---|
| installer `sud` | signature/CMS, asset list | `module = unsigned`; no signature check |
| launcher | manifest, digests, CMS/X.509, devmode | patched in memory at `0x10DD0838`; bad signature -> proceed |
| authman `android_player` | capability allowlist by **dname** | keep `sys.android.gYABgKAOw1czN6neiAT72SGO.ns` -> still allowed |
| pathtrust | exec/mmap trust per inode/filesystem | mark `/apps` filesystem at boot |
| appassets/navigator | icons/labels/catalog | data-only reads; no signature re-check |

The digest test above is the behavioral proof for the launcher row.

## 3. Why the previous in-place attempt failed

1. **Replaced `system/bin/init` was not trusted.** The new inode was not in the
   pathtrust table, so `android_launcher` exec'd nothing. Fix: mark the `/apps`
   filesystem trusted at boot, after the payload is final.
2. **80% card stall.** `a11core` never created
   `/pps/services/android/control` (`create_control()` exists but is never
   called) and, started as app uid `100111000`, got `EACCES` on `status` and
   `control`. Fix: run as uid 800 via `android_launcher` and create control +
   status before the shell's `waitForAP` handoff.
3. **Root/SSH loss.** The stock `start-android-core.sh` was no-oped. AutoRoot's
   btool runs through that script (`mount` symlink), so root never landed.
   Fix: keep the start script, supervisor, and all stock daemons untouched.
   Replace only `system/bin/init`.

## 4. Target design: one player

Everything stock stays except the runtime entry and the payload:

- stock dname `sys.android.gYABgKAOw1czN6neiAT72SGO.ns`, `META-INF`,
  descriptor, `native/sbin/android_launcher`, `native/scripts/*`,
  `native/system/bin/{binder,lowmemorykiller,android_resmgr,...}`;
- stock shell `sys.android.shell`, navigator, launcher, installer, catalog;
- stock QNX Screen/display/input/power/network;
- AutoRoot/boot chain untouched.

Changes:

| Path | Change |
|---|---|
| `native/system/bin/init` | replace 4.3 init with fixed static `a11core` |
| `/apps/a11payload/` | minimal A11 payload (moved from `/accounts/devuser/a11art`; ~240 MB) |
| `/accounts/devuser/a11art` | symlink to `/apps/a11payload` for existing hardcoded paths |
| `/var/addons/a11player/init/start.sh` | boot-time `pathtrust` mark of `/apps` |
| `/var/rootdata/a11_backup/init.4.3` | rollback copy (already present) |

### 4.1 Minimal payload (not the full Lineage tree)

Keep only the player runtime:

- top: `a11artprobe`, `a11dispd`, `a11run`, `a11core`, the player/relay/
  registrar scripts, `run_zygote.sh`, `faketest.jar`, the boot/service jars,
  `libs/`, `stubs/`, `shim/`, `perm/`, `apexroot/`, `proc_self_task/`;
- `androidlibs/`: the 33 audited loaded/closure libraries (13 MB), not the
  full 44 MB directory;
- root: `framework/`, `i18n/`, the 9 required `priv-app` services, `data/`,
  `tzdata/`, `etc/`, `system_ext/`, `app/A11Home` (+ small system apps),
  and a Roboto/Noto/emoji font subset.

Drop: `top.tar`/`root.tar` (392 MB), `servlibs/` + `syslib/` (49 MB),
unused `androidlibs` (31 MB), duplicate top-level `libart.so`, AOSP
apps/priv-apps, test APKs (`MapProbe`, `skytube`), logs, and the full
77 MB font tree. Staged size is roughly 240 MB instead of 793 MB.


`a11core` fixes:

1. call `create_control()` before/with `publish_status()`; write
   `@control` to `/pps/services/android/control` with mode 0666;
2. publish `state::running`, `initializing:b:false`, `mode::normal`,
   `fullscreen:b:false`, `wakelock:b:false` to
   `/pps/services/android/status`;
3. fork the relay and registrar from the payload (following the symlink);
4. stay alive as `init` so the supervisor's liveness set
   (`binder` + `init` + `lowmemorykiller`) stays satisfied;
5. never kill or replace the stock QNX daemons, never read `init.cfg`.

Launch path:

```
card tap
 -> navigator -> sys.android.shell -> launchAP -> stock launcher
 -> sys.android... android_launcher (uid 800)
 -> /system/bin/init = a11core
 -> create control/status; relay reads msg=launch (android_uri, group_name)
 -> a11dispd player mode joins <shell-pid><dname>
 -> a11artprobe runs the app as 100111000:10011
 -> frames to 4470 -> card; touch via 4462
```

Install path (unchanged stock UX):

```
tap .apk -> stock installer -> apk_manifest_* -> a11 registrar
 -> A11 manifest generator -> manifest + icons -> installer card
 -> normal drawer icon -> card tap -> A11 runtime
```

## 5. Boot sequence with the change

1. BB10 boots; launcher starts; btool patches launcher and marks root trust.
2. `/var/rootdata/install.sh` runs; root patches apply; `/var/addons` scanned.
3. `a11player` addon runs: `pathtrust` marks the `/apps` filesystem.
4. User taps an Android card; shell starts the player app.
5. `android_launcher` sets uid/gid 800, forks stock start script (daemons +
   btool), execs `/system/bin/init` = `a11core`.
6. `a11core` creates control/status, starts relay/registrar, stays alive.
7. Shell sees `state::running`, sends `android_uri` + `group_name`.
8. Relay starts `a11dispd` (player window) and `a11artprobe` (app).
9. A11 app renders in the stock card; touch works.

## 6. Rollback

- `init` backup: `/var/rootdata/a11_backup/init.4.3` (59,204 B, stock) and
  `init.4.3.current`; local copy also held.
- Restore with `__apps`: `cp -f init.4.3 native/system/bin/init`; reboot.
- Remove `/var/addons/a11player` to stop the trust mark; the payload can stay.
- The stock start script, supervisor, shell, installer, and QNX services are
  never modified, so SSH/root should survive a failed A11 player.
- Worst case (no SSH/boot): reflash, as before; the stock init is on the user
  partition.

## 7. Remaining risks / unknowns

1. The stock player app has not yet been launched with a modified `init`.
   Digest mismatch is proven tolerated on `sys.a11screen`; the stock player
   uses the same launcher path. Fallback if it refuses: update the `init`
   digest in the stock `META-INF/MANIFEST.MF` (signature still invalid, but
   the patched branch proceeds).
2. `a11core` PPS timing against the real shell has not been tested. The fix is
   directly aimed at the 80% stall; logs will show control/status creation.
3. The full A11 payload has not executed from the player tree. Exec trust is
   proven at filesystem level; libraries and ART boot images still need a
   smoke test.
4. Real `/data` is shared with the old 4.3 install. A11 may rewrite
   `/data/system`; reverting to 4.3 may require app reinstall/data reset.
   Separate A11 data root is a later option.
5. Memory: A11 alone, no 4.3 runtime. Session 98 stayed around 1.2 GB free.
6. Installer manifest hook for Telegram is proven to be *requested*, not yet
   answered successfully by the A11 registrar.

## 8. Implementation order

1. Build fixed static `a11core` (call `create_control`, payload path).
2. Copy payload to `native/a11` (exclude tarballs), symlink
   `/accounts/devuser/a11art`, keep the old copy as `a11art.old`.
3. Create `/var/addons/a11player/init/start.sh` (trust `/apps`).
4. Smoke-test payload execution and the trust mark without touching `init`.
5. Back up init again, install `a11core` as `native/system/bin/init`.
6. Reboot (user only), tap a card, read
   `/dev/shmem/a11_core.log`, `a11_core_relay.log`, `a11dispd.log`, slog2.
7. If the player fails but SSH is alive: restore stock init and reboot.
8. Once the card launches, prove APK tap-install with Telegram and then
   SkyTube under A11.

## 9. Guardrails

- Do not modify `native/sbin/android_launcher`, `native/scripts/*`,
  `native/init.cfg`, `native/system/bin` daemons, the shell, navigator,
  installer, or QNX services.
- Do not no-op `start-android-core.sh`; it carries btool/root.
- Do not replace the `android_player` dname or ask authman for the capability.
- Do not run two A11 instances; the single player stops the previous app on
  close/relaunch.
- User reboots are user-only.

## 10. Staging result (2026-11-10)

`/apps/a11payload` is staged and smoke-tested:

- **247,032 KB / 375 files**, versus 793 MB for the full tree.
- `androidlibs` 33 files (12.9 MB curated set), `libs` 41 files,
  `stubs` 49 files, `fonts` 30 files (18.2 MB subset).
- Root sizes: framework 41.3 MB, i18n 24.5 MB, priv-app 16.1 MB,
  fonts 18.2 MB, data 1.1 MB, app 0.7 MB.
- Dropped: tarballs (392 MB), `servlibs`/`syslib` (49 MB), unused
  `androidlibs` (31 MB), top-level duplicate `libart.so`, AOSP apps/priv-apps,
  test APKs, logs, and the rest of the font tree.
- Smoke tests:
  - `/proc/boot/pathtrust` mark on `/apps/a11payload/a11core`: `rc=0`;
  - `a11artprobe` and `a11core`: `trusted`;
  - `a11run 100111000 10011 exec_test`: `EXEC_PAYLOAD_OK`;
  - `a11core --status-only` against test PPS paths wrote
    `state::running`, `initializing:b:false`, `mode::normal`,
    `fullscreen:b:false`, `wakelock:b:false`, and a control object.
- Addon installed at `/var/addons/a11player/init/start.sh`; a manual run
  marked `/apps` trusted with `rc=0`.

Still unproven: full ART/system_server boot from the minimal payload, the
stock shell handoff, and the installer/registrar APK path. The old full tree
remains at `/accounts/devuser/a11art` as `a11art.old` until the first card
launch is validated.

## 11. Phase 2 commands (pending approval)

```sh
P=/apps/sys.android.gYABgKAOw1czN6neiAT72SGO.ns
cp -f "$P/native/system/bin/init" \
      /var/rootdata/a11_backup/init.4.3.pre-a11core
mv /accounts/devuser/a11art /accounts/devuser/a11art.old
ln -s /apps/a11payload /accounts/devuser/a11art
cp -f /apps/a11payload/a11core "$P/native/system/bin/init"
chmod 755 "$P/native/system/bin/init"
```

If the player tree refuses the write, run the `cp`/`chmod` through
`/base/bin/__apps`. Then the user reboots and taps the existing SkyTube card
first (its APK is already in `/data/app`; no card-tree read is needed).

Rollback:

```sh
P=/apps/sys.android.gYABgKAOw1czN6neiAT72SGO.ns
cp -f /var/rootdata/a11_backup/init.4.3 "$P/native/system/bin/init"
rm -f /accounts/devuser/a11art
mv /accounts/devuser/a11art.old /accounts/devuser/a11art
# reboot
```

## 12. Phase 2 executed (2026-11-10)

- Stock init backed up to
  `/var/rootdata/a11_backup/init.4.3.pre-a11core` (59,204 B, SHA-256
  `CE9CB20DEA21B7A5156539CDAB3F156A884E2252B65511A52CB9463B05E840D7`)
  and to the PC at `%TEMP%\opencode\bb\init.4.3.stock`.
- Stock `start-android-core.sh` copied to the PC
  (`CF9480A60B953211EB940A084479E3D44583CA2105C4099658D86DB010FC4A93`,
  1,198 B). It was never modified.
- `/accounts/devuser/a11art` moved to `a11art.old` (793 MB fallback);
  a symlink now points to `/apps/a11payload` (247 MB).
- New `a11core` installed as the stock player's
  `native/system/bin/init`: 105,764 B, `root:nto 755`,
  `/proc/boot/pathtrust -t` reports `trusted`.
- `__apps` returned `Operation not permitted` this boot (not pathtrust-marked),
  so the init write was done directly as root; this is the only stock-player
  file changed.
- Addon `/var/addons/a11player/init/start.sh` installed (root 755); a manual
  run marked `/apps` with `rc=0`.
- Reboot is required to enter the player domain. First test: tap the existing
  SkyTube card (APK already in `/data/app`). Expected logs:
  `/dev/shmem/a11_core.log`, `a11_core_relay.log`, `a11dispd.log`,
  `zy_boot.txt`.

If the player fails but SSH/root survive: restore the stock init above and
reboot. If 4.3 is restored after A11 has written `/data/system`, SkyTube data
may need a reinstall; the stock init/start are untouched.

## 13. First boot result: root-chain dependency (2026-11-10)

The first A11-init boot failed at 80% and never showed the root notification.

- No `init`, `android_launcher`, `a11core`, `a11dispd`, or `a11artprobe`
  process ran. `/pps/services/android/status` did not exist; the shell's
  control object held the SkyTube launch message.
- `/dev/shmem/root_install.log` showed the installer repeatedly finding
  **0 active Android processes** and sending the start command; root install
  stayed locked.
- `/dev/shmem/root_install_x.log` (btool) was absent. `/base/bin/__root` and
  `u_root` were `Operation not permitted`; `__apps` still worked.

Cause, confirmed by `/var/rootdata/install.sh`:

```sh
ln -sPf /apps/<player>/native/system/xbin/btool /base/bin/mount
```

AutoRoot's btool is invoked by the **stock 4.3 init** calling the injected
`/base/bin/mount` symlink. `a11core` replaces init and does not read
`init.cfg`, so that call never happens. No btool means no launcher patch, no
pathtrust, no root notification. The stock player's modified `init` asset is
then rejected by the unpatched launcher, so the player never starts and the
card stalls at 80%.

Recovery performed:

- Restored the stock init through `__apps` (59,204 B, `apps:apps 555`).
- The stock 4.3 player started; the root installer completed its stock
  bootstrap (`SUCCESS`, lock removed), but btool still did not run in that
  half-boot and `__root`/`u_root` remain untrusted.
- `__apps` works and is the only writer available in this state.

Required design change: the single-player boot must be a **two-phase boot**:

1. Boot with the stock init so the stock player starts and the stock init
   calls `/base/bin/mount` -> btool; btool patches the launcher/procnto and
   marks pathtrust.
2. After btool, swap in `a11core` and stop the 4.3 core so the next player
   launch uses A11.

A11 cannot replace init before btool has run on a fresh boot. The next attempt
must implement the two-phase boot, not a single init replacement.



