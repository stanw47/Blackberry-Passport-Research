# Post-reflash container runbook (2026-11-06)

The Passport's AutoRoot notification appeared, but the root channel remained
unavailable (`/base/bin/__root: Operation not permitted`, and the `g_nto` /
`__apps` / `__android_root` wrappers did not execute).  A reflash is the
recovery path.  This note preserves the A11 work so the reflashed device can
be returned to the container state without repeating the dead ends.

## Preserved host artifacts

All paths are under
`C:\Users\Stanley Williamson\Desktop\Blackberry-Passport-Research\tools\a11-player\art`.

| artifact | size | notes |
|---|---:|---|
| `out/a11artprobe` | 134,212 | known-good 2026-11-05 probe, SHA-256 `E406EA71C3A651D6...` |
| `out/a11artprobe.bad720` | 134,212 | 720p rebuild that crashed in `ZygoteInit`; never deploy |
| `out/faketest_bridge.jar` | 45,523 | A11 bridge with index-based APK lookup + synthetic fallback |
| `out/a11dispd` | 17,708 | 720p->1440 upscale, dual URI write, `/dev/shmem/a11_group_name` fallback |
| `out/a11player_top/shim/liba11compat.so` | 81,324 | known-good compat shim |
| `out/cards/skytube/` | - | untouched SkyTube APK + BAR manifest + 144x144 icon |
| `out/cards/mapprobe.bar` | 7,729 | card-registration test BAR (`action::install`) |
| `out/root_backup.tar` | - | A11 root tree used by the staging script |
| `out/a11player_top.tar` | - | top tree re-created by `stage_a11_player.ps1` |

`stage_a11_player.ps1` now explicitly copies the 2026-11-05 probe and shim, so
a future rebuild of the bad 720p probe cannot silently replace them.

## After the reflash

1. Reinstall **AutoRoot v4** and verify root before any container work:
   - the root notification must appear and be approved;
   - `/base/bin/__root` must execute a script successfully.
   Do not proceed if the root channel is denied.

2. Enable Dev Mode, set the device password, connect USB, and re-establish
   SSH with a **fresh key** (the qconn 4455 enrollment must be repeated):
   - `java -jar Connect.jar 169.254.0.1 -password <devpass> -sshPublicKey <fresh.pub>`
   - run it twice;
   - verify with `BB_KEY=<fresh> python bb.py run "echo ALIVE"`.
   Use `BB_HOST=169.254.0.1`; the Passport `169.254.0.1:5555` adb link should
   also come online once the 4.3 player is running.

3. `out/root_backup.tar` is the host-side **A11 root tree** consumed by the
   staging script, not a stock-player backup; it survives the reflash.  Make a
   separate backup of the stock player only if you intend to modify it.  Do not
   modify `start-android-core.sh`, `system/bin/init`, btool, or the AutoRoot
   start chain.

4. Stage A11:

   ```powershell
   $env:BB_HOST = '169.254.0.1'
   $env:BB_KEY  = "$env:TEMP\opencode\bb\<fresh-key>"
   $env:BB_TIMEOUT = '900'
   powershell -NoProfile -ExecutionPolicy Bypass `
     -File tools\a11-player\art\stage_a11_player.ps1 -Deploy
   ```

   The script re-tars `out/a11player_top` after copying the known-good probe
   and shim, then deploys `root.tar` and `top.tar`.

5. Verify on the device:

   ```text
   /accounts/devuser/a11art/a11artprobe          134,212
   /accounts/devuser/a11art/a11dispd              17,708
   /accounts/devuser/a11art/faketest.jar          45,523
   /accounts/devuser/a11art/shim/liba11compat.so  81,324
   ```

6. Reinstall SkyTube through the 4.3 factory path if a card is needed, then
   verify `/pps/system/installer/registeredapps/applications` and
   `/pps/system/navigator/applications/applications` contain the dname.

## Next architecture step (do not repeat the side-load path)

The current `A11Bridge` direct-launch/index parser is a bring-up fallback.  The
container must mirror the 4.3 runtime:

1. **Install the APK into A11's PackageManager** (copy to A11 `/data/app`,
   extract native libs, create the data dir, then invoke the PM scan path:
   `PackageManagerService.scanPackageTracedLI`/`scanPackageLI`).
2. **Register the BB10 card through the QNX installer/catalog path**, using
   the APK's package label/icon/launcher activity, exactly like
   `Apk2Bar`/`QNXInstallerService` does.  `action::install` on a normal
   `Qnx/Android` BAR is the candidate; direct catalog registration is the
   fallback.
3. **Launch through ActivityManager** using the card's
   `android://pkg?activity-name=...` URI; no direct parse/`handleLaunchActivity`
   side-load.

The `build_apk_card.py`, `install_bar.py`, and `install_card.py` tools are
preserved for the card-registration tests.  The MapProbe BAR is the safe test
artifact.

## Safety rules

- Do not run the full 4.3 and A11 runtimes simultaneously.
- Do not modify stock `start-android-core.sh`/`init`/AutoRoot until the PM
  install and card-registration path is verified.
- Do not reuse the old SSH key after a reflash; enroll a fresh key through
  qconn 4455 every session.
- Keep the official Telegram APK untouched; it is a valid ZIP even though
  `aapt2` rejects its layout.
