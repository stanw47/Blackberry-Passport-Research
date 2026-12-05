# Session 101 - Replacing the 4.3 player BAR with an unsigned A11 BAR

## Answer

The signature check does **not** need to be forged, and the signed BAR does not
need to be preserved.  Two independent, already-present mechanisms remove it:

1. **Installer: `module = unsigned`.**
   `/base/etc/system/config/sud.cfg` contains:

   ```ini
   [installer]
   module = unsigned
   ```

   The selected installer is `deckard/installer/unsigned.py`.  Decompiled it
   calls `deckard.bar.unsigned.allow_unsigned_bars()`, which replaces:

   - `AbstractBar.checksigs` -> no-op (no CMS/RDK/AUTHOR signature check)
   - `BarManifest.getdigests` -> empty digests if an asset is absent
   - `Digests.verify` -> no-op (no asset hash verification)

   and overrides `CoreOS._verify` to always succeed.  Unsigned BARs are the
   supported path, not an exploit.

2. **Launcher: AutoRoot v4 `btool` patches it in memory at every boot.**
   `btool` (37,080 B, `/apps/sys.android.../native/system/xbin/btool`) contains
   `Patch launcher`, `/base/sbin/launcher`, `patch_process_memory`,
   `find_pid_by_name`, `isDeviceSecure`, and a pattern table.  It mmaps the
   launcher, finds the signature-check pattern in its executable segment, and
   writes the replacement into `/proc/<launcher-pid>/as`.

   Live proof from this boot (`/tmp/root_install_x.log`):

   ```text
   2026-11-11 01:50:42 Patch launcher
   2026-11-11 01:50:42 Current byte at 0x1073D838: 2
   2026-11-11 01:50:42 Patch procnto
   ```

   The address varies with the launcher load base (session99 saw
   `0x10DD0838`); `btool` searches for the pattern, so it adapts.  The patch
   changes the launcher's bad-signature branch to *proceed*.  Session99's
   behavioral proof: a modified stock player (a11core `init`) launched and
   showed the green card under the same patch.

The retail unit is genuinely secure:

```text
/pps/system/nvram/deviceinfo
SecureDevice:b:true
SecureProcessor:b:true
```

So dev mode alone is **not** the bypass.  `btool`'s in-memory launcher patch is
what overrides the secure-device signature denial.  `mmnvram` only exposes
`AC3_codec_enabled`; there is no need (and no proven tool) to flip
`SecureDevice` in NVRAM.

## What the launcher still checks

Decompiled `/base/sbin/launcher`:

- `FUN_00024f18` reads `META-INF/RDK.SF` / `RDK.EC` and verifies the RDK
  signature.
- `FUN_00024e30` verifies `SHA-512-Digest-Manifest` (manifest hash).
- `FUN_00025524` (`verify_assets`) verifies every asset's SHA-512 digest
  against `MANIFEST.MF`.
- `FUN_000257e4` (`verify_package`) handles a bad signature:
  - `device is running secure` -> launch denied
  - `device is running insecure` -> launch proceeding
- `FUN_0002e528` reads `/dev/nvram` (`device_secure`); `FUN_0002e698` returns
  the secure/insecure state.

**Consequence:** the unsigned BAR must still carry a complete, self-consistent
`META-INF/MANIFEST.MF` with correct SHA-512 digests for every asset.  The
installer's unsigned path skips the digest check at install time, but the
launcher rechecks at launch.  A tree changed without regenerating the manifest
is exactly what fails the launcher's `verify_assets` ("manifest file failed
hash check" / "digest mismatch").

## Permanent-app and dname facts

- `android_player` in `/base/etc/authman/sys.res`:

  ```text
  android_player
      deny *
      allow sys.android.gYABgKAOw1czN6neiAT72SGO.ns
  ```

  It is a **dname allowlist**, not an author/signature rule.  Live test:

  ```text
  authctl getcap sys.android.gYABgKAOw1czN6neiAT72SGO.ns \
                   sys.android.gYABgKAOw1czN6neiAT72SGO.ns android_player
  Allow android_player
  ```

  Therefore any unsigned BAR that keeps the stock Package-Name/Package-Id and
  thus the same dname gets `android_player`.

- The stock player manifest:

  ```text
  Package-Name: sys.android
  Package-Id: gYABgKAOw1czN6neiAT72SGO-ns
  Package-Author: Research In Motion Limited
  Package-Author-Id: gYAAgNpMbwE-hW4khx0h8BidUeI
  Application-Development-Mode: false
  Entry-Point: app/native/sbin/android_launcher
  Entry-Point-Type: Qnx/Elf
  Entry-Point-User-Actions: access_shared,android_player
  Entry-Point-System-Actions: _sys_use_consumer_push,run_native,permanent,hidden,run_native
  ```

  dname = `sys.android.gYABgKAOw1czN6neiAT72SGO.ns`.

- `installer/application.py` `_install` replaces the current app directory via
  `.new`/`.old` renames.  Only `do_uninstall` refuses a permanent package.
  `update_app_metadata` can remove the permanent flag; `btool` itself uses:

  ```text
  action::update_app_metadata
  package_id::<id>
  metadata:json:{"permanent":""}
  ```

  for the `sys.data.roottrigger` package (`andrBQmFqbGZkZzhyYjA1Nzk3NTI`).

## Live installer proof (safe test app, not the player)

An unsigned `sys.a11check` BAR was built with:
- `Package-Author` / `Package-Author-Id` present
- `Application-Development-Mode: false`
- `run_native,permanent,hidden` + `access_shared`
- complete SHA-512 manifest, no RDK/AUTHOR signature files

Installed through the stock SUD job (`action::install`):

```text
actual_fingerprint::None
actual_dname::sys.a11check.gYABgA11CHECK00000000000.ns
result::success
```

The installer log shows `_caps=['run_native', 'hidden', 'permanent',
'access_shared']`, and the app was registered by the navigator.  It was then
removed with the same supported `update_app_metadata` path
(`result::success`; `/apps/sys.a11check*` gone).  The player was never touched.

## Precise recipe for the A11 player BAR

1. **Build the unsigned BAR** with the stock identity:
   - `Package-Name: sys.android`
   - `Package-Id: gYABgKAOw1czN6neiAT72SGO-ns`
   - dname must resolve to `sys.android.gYABgKAOw1czN6neiAT72SGO.ns`
   - `Package-Author` / `Package-Author-Id` present (own values are fine; the
     test app proves this)
   - `Application-Development-Mode: false`
   - `Entry-Point-Type: Qnx/Elf`
   - `Entry-Point: app/native/sbin/android_launcher` (minimal A11 launcher that
     execs `/apps/a11payload/...`; keep the A11 runtime in `/apps/a11payload`)
   - `Entry-Point-User-Actions: access_shared,android_player`
   - `Entry-Point-System-Actions: _sys_use_consumer_push,run_native,permanent,hidden,run_native`
   - **Preserve the AutoRoot v4 boot trigger inside the package**:
     `native/system/xbin/btool` (37,080 B) and the `libslog2.so.1` hijack in
     `sys.appworld` must remain.  Without btool/its trigger there is no launcher
     patch and no root.
   - Include every asset in `META-INF/MANIFEST.MF` with the correct
     **SHA-512** digest (base64 URL-safe, stock format).  No `RDK.SF`/`RDK.EC`
     needed.
2. **Install** via the SUD job:

   ```text
   action::install
   package_location::/var/tmp/sys.android.a11.bar
   extras::
   ```

   If the permanent/system package refuses the update, first issue:

   ```text
   action::update_app_metadata
   package_id::gYABgKAOw1czN6neiAT72SGO-ns
   metadata:json:{"permanent":""}
   ```

   then retry `action::install`; or add `permanent::add` to the install
   transaction to restore the flag.
3. **Verify**: `result::success`, `actual_fingerprint::None`, the app directory
   is `sys.android.gYABgKAOw1czN6neiAT72SGO.ns`, and

   ```text
   authctl getcap sys.android.gYABgKAOw1czN6neiAT72SGO.ns \
                    sys.android.gYABgKAOw1czN6neiAT72SGO.ns android_player
   Allow android_player
   ```

4. **Boot order**: `btool` must run before the player launch so it applies the
   launcher patch and pathtrust marks.  Keep the stock root/boot trigger
   (`btool`, `libslog2` hijack, `/var/addons`); the A11 core starts after root
   (two-phase) or via the A11 launcher once the patched launcher starts it.
   Mark `/apps`/the payload with pathtrust; do not replace `btool`/`__root`.
5. **Shell/card**: keep the shell dname
   `sys.android.shell.gYABgCWpLq.7ipa6NFYT0JaLpt8` (its
   `access_android_runtime` allow is by dname).  Replace only
   `native/navigatorshell` with the A11 shell after root/pathtrust; the same
   unsigned/patched-launcher path applies.

## Caveats

- The launcher patch is **in-memory per boot**; `btool` must keep running.  The
  patch address changes per boot (`0x1073D838` now, `0x10DD0838` in session99);
  never hard-code it.
- The manifest digests are the remaining **tree-integrity** check.  Regenerate
  the manifest from the final staged tree; do not edit files after hashing.
- Dev mode alone is not the bypass; the unit is `SecureDevice:true`.  The btool
  launcher patch is the bypass.  Do not remove/overwrite btool or its boot
  trigger.
- A full player BAR replacement also removes the stock 4.3 `init`/start script;
  the two-phase boot (stock chain first for btool, A11 after root) is safer
  than replacing the whole package in one shot.  The signature method itself is
  solved either way.
