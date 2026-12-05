# Stock 4.3 one-time root bootstrap

The final runtime is Android 11. The factory-signed stock 4.3 player is used only
as the one-time root/launcher key: its `start-android-core.sh` is injected with a
`mount` symlink to `btool_root`, then the card is launched so the stock player
runs the injected script under uid/gid 800.

## Current state (2026-12-01)

- The Passport is **not enumerated on USB** and `169.254.0.1` is unreachable.
  Only the PC-side BlackBerry services/VPN adapter remain. Reconnect the device
  and select the USB mode that exposes the network interface.
- Before the device was lost, the factory stock BAR was installed successfully
  (`result::success`, version `10.3.3.213`, fingerprint `lleGx5k1...`) and the
  probe-injected `start-android-core.sh` was deployed to the stock player tree.
  The probe has not been observed yet.
- The A11 tree was replaced by the factory stock tree. A11 fixed files are backed
  up at `/var/android/a11fixed/`; fixed META is at `/var/android/META.NEW/`; the
  A11 reinstall source is `/accounts/devuser/sys.android.a11.signed.bar`.

## Key stock-player facts

- `native/sbin/android_launcher` runs as uid/gid **800** (`android_root`).
- It creates `/data` and `/system`, forks
  `native/scripts/restart-android-core-wrapper.sh`, then execs
  `/system/bin/init`.
- `start-android-core.sh` is mode `0777` in the factory tree and starts
  `lowmemorykiller` first, then `android_resmgr`, `epolld`, `logd`, `binder`,
  `shrimp`.
- `/dev/android` is absent after boot; the stock start script's
  `waitfor /dev/android/lowmemorykiller 20` under `set -e` aborts the player if
  `lowmemorykiller` never attaches.
- The factory BAR has exactly **1,084 manifest assets**. Extra files
  (`native/system/xbin/btool`, `native/system/bin/r`,
  `native/system/build.prop`, `public/native/*`) cause installer error 880.
  `build.prop` must be copied into the installed tree after the BAR install.
- Installer job dir `/pps/system/installer/upd/current` rejects new devuser
  files; overwrite an existing devuser-owned `job.*` (e.g. `job.skytube6`).
- `__root` is EPERM until btool patches procnto. `__android_root` is uid
  `android_root`; `g_nto` is setgid `nto`.

## Files

- `build.py` — regenerates `install_stock.sh` and `start_probe.sh` from the
  repo's factory install script and stock start script.
- `install_stock.sh` — AutoRoot install script with the btool path redirected to
  `/var/rootdata/btool_root` and `mkdir -p /dev/android` in the injected payload.
- `start_probe.sh` — stock start script with a probe prefix that logs uid/gid,
  tries `mkdir -p /dev/android`, tests a harmless `/base/bin` symlink, then
  installs `/base/bin/mount -> /var/rootdata/btool_root`.
- `deploy_probe.sh` — backs up the installed start script, copies the probe into
  the stock player tree, sets mode 777, and clears the restart marker.
- `btool_root.sh` — the 615-byte root wrapper used as `/base/bin/mount`; runs
  `r`, `launcher_patcher`, root sshd on 2222, then `mount.real`.
- `qconn-node/` — persistent Node/qconn helpers (`qexec.js`, `qupload.js`,
  `qread.js`). `qconn` is installed in `qconn-node/node_modules`.

## Resume sequence (after USB network is back)

1. Verify qconn:

   ```powershell
   java -jar <Connect.jar> 169.254.0.1 -password <device-password> -sshPublicKey <key.clean.pub>
   ```

   Keep `Connect.jar` running. Ports 4455/8000 and SSH 22 should answer.

2. Deploy the probe (if not already deployed):

   ```powershell
   cd tools\stock-player-root-bootstrap\qconn-node
   node qupload.js ..\start_probe.sh /var/android/start_probe.sh
   node qexec.js ..\deploy_probe.sh /var/android/deploy_probe.sh /var/android/deploy_probe.log 12000
   ```

3. Tap any Android card (SkyTube). Wait ~60 s, then read:

   ```powershell
   node qread.js /var/android/start_probe.log
   ```

4. Interpret:

   - `mount_ln_rc=0` and `/base/bin/mount -> /var/rootdata/btool_root`: the next
     `mount` call runs btool. Check `/var/android/a11root/btool.log`,
     `/tmp/launcher_patcher.log`, `/base/bin/__root`, and SSH 2222.
   - `mkdir_rc`/`mount_ln_rc` nonzero: uid 800 lacks the needed permission;
     fall back to the full `install_stock.sh` run while the card is tapped.
   - No `/var/android/start_probe.log` at all: the stock start script did not
     run. Check the stock player's `restart-android-core-wrapper.sh` execution,
     file modes, and `android_launcher` data migration.

5. After root:

   - Reinstall A11 from `/accounts/devuser/sys.android.a11.signed.bar`.
   - Restore `/var/android/a11fixed/*` and `/var/android/META.NEW/*`.
   - Run the A11 manifest check (expect 543/543), then
     `action::update_app_metadata_2` with the fixed fingerprint.
   - Launch the A11 card and verify the actual app frame.
