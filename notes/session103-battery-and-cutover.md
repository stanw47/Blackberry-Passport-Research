# Session 103 - Battery impact, documentation, and the exact BAR cutover

## 1. Documentation status

Already written and kept in `notes/`:

- `session101-unsigned-player-method.md`
  - installer `module=unsigned`, decompiled `unsigned.py` overrides
  - btool launcher patch (in-memory), live patch log
  - launcher `verify_package`/`verify_assets` behavior
  - authman `android_player` by dname
  - permanent-app replacement and the `update_app_metadata` method
  - full unsigned BAR recipe and live `sys.a11check` install proof

- `session102-permanent-root.md`
  - AppWorld `libslog2` proxy -> `/var/rootdata/install.sh` -> btool root chain
  - root sshd on 2222, live root login proof
  - `install.sh` backup and appended boot block
  - `/var/rootdata/btool` copy, limits (wipe/reflash)

This note adds the battery analysis and the final cutover checklist.

## 2. Battery impact

### Root permanence additions

- **Root sshd (port 2222)**: one process, one thread, state `SIGWAITINFO`.
  It does no polling and no periodic timer; it wakes only on an incoming
  connection. Negligible runtime battery cost. It is a security listener, so
  keep the private key safe and stop it when not developing.
- **btool / install.sh / AppWorld `libslog2` proxy**: run once per boot and
  exit. No ongoing battery cost.
- **Launcher patch**: a one-time in-memory write at boot. No ongoing cost.
- **pathtrust marks**: metadata, no runtime cost.
- **NVRAM backup**: btool writes a timestamped backup under
  `/accounts/1000/shared/downloads/nvram` every boot. This is boot-time CPU,
  storage I/O, and flash wear, not runtime battery. It can be disabled in
  btool/install.sh if boot time/flash writes matter.

### A11 player (the real variable)

The 4.3 player uses the GPU/hwcomposer path. The current A11 path is
software-composited:

- `a11dispd` owns a 1440x1440 RGBA window; `a11shell` receives and draws
  1440x1440 frames on the CPU.
- One frame is `1440 * 1440 * 4 = 8.29 MB`.
- At 30 fps that is ~249 MB/s of copy traffic; at 60 fps ~498 MB/s, plus
  scaling and screen composition. Animated/video content will be CPU-heavy
  and can warm the device/drain the battery.
- Static UI is cheap: `a11dispd`/`a11shell` send/draw only when the frame
  checksum changes.

Current live battery state:

```text
BatteryState: READY
StateOfCharge: 100
StateOfHealth: 89
ChargerInfo: PLUGGED
TimeToEmpty: 6143
```

Recommendations before daily use:

1. Render at 720x720 or the card's actual size, not 1440x1440, until the
   display path is GPU-backed.
2. Send only damaged rectangles, not the full frame.
3. Stop `a11dispd`/the player when the card is closed or idle.
4. Measure with `BattMgr` `TimeToEmpty` over a fixed static-UI and video run;
   the root/sshd additions are below measurement noise compared with the
   display path.

## 3. Exact cutover: unsigned player BAR + launcher bypass

### 3.1 Why the signature does not block it

Two independent mechanisms:

1. **Installer**: `/base/etc/system/config/sud.cfg` has
   `[installer] module = unsigned`; `deckard/installer/unsigned.py` calls
   `allow_unsigned_bars()`, which no-ops signature and digest verification at
   install time.
2. **Launcher**: AutoRoot v4 `btool` patches `/base/sbin/launcher` in memory at
   every boot (`Patch launcher`; live `Current byte at 0x1073D838: 2`).  The
   patch changes the bad-signature branch to proceed even on
   `SecureDevice:true`.  The address varies per boot; btool pattern-searches.

The launcher still verifies asset **SHA-512 digests** (`verify_assets`), so the
unsigned BAR must have a complete, self-consistent `META-INF/MANIFEST.MF`.

### 3.2 Keep the root/boot chain

Do not break the only root path:

- Keep `sys.appworld` and its `native/lib/libslog2.so.1` proxy.
- Keep `/var/rootdata/install.sh` (backup `.bak`), `/var/rootdata/btool`,
  `/var/rootdata/backup/start-android-core.sh`.
- Keep `/var/etc/ssh/authorized_keys2` and the root sshd on 2222 as the
  recovery channel.
- In the A11 BAR, preserve `native/system/xbin/btool` at the stock path (or
  retarget the bootstrap to `/var/rootdata/btool`).  Without btool there is no
  launcher patch.

### 3.3 BAR identity (must match the stock dname)

```text
Package-Name: sys.android
Package-Id: gYABgKAOw1czN6neiAT72SGO-ns
dname: sys.android.gYABgKAOw1czN6neiAT72SGO.ns
Package-Author: <any; own values are fine>
Package-Author-Id: <any>
Application-Development-Mode: false
Entry-Point: app/native/sbin/android_launcher
Entry-Point-Type: Qnx/Elf
Entry-Point-User-Actions: access_shared,android_player
Entry-Point-System-Actions: _sys_use_consumer_push,run_native,permanent,hidden,run_native
```

`android_player` is granted by dname in `/base/etc/authman/sys.res`; live:

```text
authctl getcap sys.android.gYABgKAOw1czN6neiAT72SGO.ns \
                 sys.android.gYABgKAOw1czN6neiAT72SGO.ns android_player
Allow android_player
```

### 3.4 Manifest

- List every asset under `native/` (launcher, btool if included, icon,
  descriptor).
- Compute SHA-512 for each and write base64 URL-safe digests in the stock
  format (no `=` padding), e.g.:

  ```text
  Archive-Asset-Name: native/sbin/android_launcher
  Archive-Asset-SHA-512-Digest: <base64url(sha512(file))>
  ```

- No `RDK.SF` / `RDK.EC` is required.
- Regenerate the manifest after the final tree is staged; never edit files
  after hashing.

### 3.5 Install

1. Optional, if the permanent flag blocks the update:

   ```text
   action::update_app_metadata
   package_id::gYABgKAOw1czN6neiAT72SGO-ns
   metadata:json:{"permanent":""}
   ```

   Wait for `result::success`.

2. Install:

   ```text
   action::install
   package_location::/var/tmp/sys.android.a11.bar
   extras::
   ```

   Job file: `/pps/system/installer/upd/current/job.<name>`, root:upd 664.

3. Verify:

   ```text
   result::success
   actual_fingerprint::None
   actual_dname::sys.android.gYABgKAOw1czN6neiAT72SGO.ns
   ```

   Optionally restore permanent:

   ```text
   metadata:json:{"permanent":"1"}
   ```

### 3.6 Boot / cutover

1. Boot stock chain far enough for the AppWorld proxy/install.sh and btool to
   run (launcher patch, pathtrust marks, root sshd).
2. btool marks `/apps`; the A11 launcher/payload are trusted.
3. The launcher starts the unsigned `sys.android` A11 launcher; the missing
   RDK signature is tolerated by the patched launcher; the manifest digests
   pass; authman grants `android_player`.
4. The A11 shell/card starts the single A11 runtime (two-phase if the stock
   player init was needed for btool).
5. If the stock player's start script/btool bootstrap is removed, use the
   `/var/rootdata/btool` copy or log in on root sshd 2222 and repair.

### 3.7 Rollback

- Root sshd 2222 (root key) is the recovery channel.
- `/var/rootdata/install.sh.bak`, `/var/rootdata/backup/start-android-core.sh`,
  `/var/rootdata/btool`.
- Keep the stock player package backup/reflash image.
- Security wipe/reflash restores stock but removes root; re-run AutoRoot v4.
