# Linux player — current focus

A11 is paused and kept in GitHub (see `A11-IN-GITHUB.md`). A11 was removed
from the phone; the stock 4.3 player is untouched. We are now building the
**Linux player** only.

## Goal

A real Linux player on the Passport:

- one Linux VM at a time (TinyEMU + Alpine riscv64), started **clean**;
- **Store card** downloads and installs Linux apps on demand;
- the **player is a silent system `.bar`** (like the stock 4.3 player);
- every installed Linux app gets its own **BB10 drawer icon** and opens like a
  BB10/Android app;
- local/offline APK repository first; online/guest Internet later;
- keep BB10 and the stock 4.3 player intact; no boot-time Linux, no A11.

## Current state

- Real Linux boot: Alpine 3.20.10 riscv64, Xorg fbdev, Tk, 384 MB guest.
- **Silent player `.bar`** runs the VM from the 2 GB app disk (`/dev/vdb`
  mounted at `/usr`); OS image is runtime-only, apps live on the app disk.
- **Real Store catalog**: 51 curated Alpine apps / 569 packages / 675 MiB,
  with category/search/details and on-demand install from the offline cache.
- **Generated per-app launcher `.bar`s**: unique BB10 app ID/name/icon. Store
  install requested the launcher and the watcher installed it. X Eyes proof
  (`com.linuxplayer.app.xeyes...`); the xcalc launcher card is running from the
  drawer and launched `xcalc`; xeyes launched via the same request.
- **Touch** works: Store/launcher card -> `input.events` -> guest
  `xdotool`/XTEST; category, row, details and Install were driven.
- **Boot**: watcher added to the 4.3 root addon
  `/var/addons/passport/init/start.sh` (backup
  `/var/rootdata/passport_start.sh.bak-linux`); player runs as root from
  `/var/rootdata/linuxplayer` after `pathtrust "!..."` (the 4.3 method).
- Sources/scripts are in `tools/linux-player`; TinyEMU source in
  `tools/linux-player/tinyemu`. Stock 4.3 remains untouched.

## Next steps

1. **Live download-on-demand** (host-side downloader or shipped cache), with
   update/uninstall/rollback and launcher-BAR cleanup.
2. **Reboot validation** of the 4.3 addon watcher -> Store -> player start;
   the phone has not been rebooted yet.
3. **Native Store card** to replace the slow Tk UI; extract real package icons
   and app metadata for the drawer launchers.
4. Non-Alpine backends (portable bundles, Debian riscv64 compat), security/
   Kali tools, hardware research.
5. Lifecycle: one app at a time, app-disk budget, clean sync/poweroff.
6. Keep using the stock 4.3 root/pathtrust and window/group contracts in
   `analysis/stock-player` as reference — not A11.

## Rules

- Do not press Start Android / the custom service.
- Do not modify the stock 4.3 player.
- Do not commit the local A11 deletions with Linux work; stage Linux paths
  explicitly.
- A11 stays in GitHub for later.
