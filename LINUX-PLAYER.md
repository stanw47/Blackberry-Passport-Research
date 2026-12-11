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
- **Silent player `.bar` 1.0.0.6** owns the VM and guest control. Cards append
  `launch`/`show-store`/`tap`/`key`/`scroll`/`raw` lines to `guest.cmd`; the
  player translates them to the VM serial console. `store.cmd` drives the Tk
  `wm withdraw`/`deiconify`; `app.launch` + `app-launch.sh` starts one app at
  a time with the previous app's PID verified before killing it.
- **No guest window manager.** TWM was the black-screen cause: after the
  Store withdrew, TWM grabbed the X server while managing the first app window
  and never released it, so xeyes/xcalc never mapped and every later X client
  hung. Removing TWM made xeyes render and kept touch/keys responsive. The
  Store Tk maps itself at `680x640+20+20`.
- **Verified frames** (`/dev/shmem/linuxfb`, 720x720): Store `63.5%`,
  app-only xeyes `1.41%` (two eyes), after `show-store` `63.7%`.
- **Startup** is no longer a black wait: the installed APK DB is read once
  (was re-read for every row), and the Store maps before the catalog scan.
  Cold UI ready is ~11s (was ~40s). Store/app cards draw a Tux splash until
  the guest framebuffer has real content.
- **Installed**: player `1.0.0.6`, Store `1.0.0.8`, xcalc/xeyes launchers
  `1.0.0.6`; the Store icon is the shopping-bag PNG.
- **Input**: Store/launcher card -> `guest.cmd` -> player -> guest
  `input-once.sh` with `timeout 5 xdotool`; a wedged app can no longer block
  the guest serial shell. Keyboard and gesture scroll use the same path.
- **Boot**: watcher added to the 4.3 root addon
  `/var/addons/passport/init/start.sh` (backup
  `/var/rootdata/passport_start.sh.bak-linux`); player runs as root from
  `/var/rootdata/linuxplayer` after `pathtrust "!..."` (the 4.3 method).
  The guest `/start.sh` now starts only Xorg, the log watchdog, and the Store
  Tk (the old tail-based `launchd.sh`/`inputd.sh` are retired).
- Sources/scripts are in `tools/linux-player`; TinyEMU source in
  `tools/linux-player/tinyemu`. Stock 4.3 remains untouched.

## Next steps

1. **Physical card test**: launch the Store bag icon, verify the Tux splash ->
   Store UI, then open the xeyes drawer card and verify the Store disappears
   and only the eyes are shown; return to the Store. This is the remaining
   hardware/touch validation (the QNX cards are not running right now).
2. **Live download-on-demand** (host-side downloader or shipped cache), with
   update/uninstall/rollback and launcher-BAR cleanup.
3. **Phone reboot validation** of the 4.3 addon watcher -> Store -> player
   start; the VM has been rebooted repeatedly, the phone itself has not.
4. **App startup/geometry**: xcalc still spends minutes in core-font/fontset
   enumeration (`LC_ALL=C` and/or the X font packages are the likely fix);
   most modern toolkit apps should render like the Store. Decide whether app
   windows should be forced to fill the 720x720 guest screen.
5. **Native Store card** to replace the slow Tk UI; extract real package icons
   and app metadata for the drawer launchers.
6. Non-Alpine backends (portable bundles, Debian riscv64 compat), security/
   Kali tools, hardware research.
7. Lifecycle: one app at a time, app-disk budget, clean sync/poweroff.
8. Keep using the stock 4.3 root/pathtrust and window/group contracts in
   `analysis/stock-player` as reference — not A11.

## Rules

- Do not press Start Android / the custom service.
- Do not modify the stock 4.3 player.
- Do not commit the local A11 deletions with Linux work; stage Linux paths
  explicitly.
- A11 stays in GitHub for later.
