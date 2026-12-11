# Linux player — sources and tools

Active target: a real Linux VM (TinyEMU + Alpine riscv64) in a BB10
app/card, side-by-side with the stock 4.3 player. A11 is paused and kept in
GitHub; the phone A11 runtime was removed.

## Layout

- `tinyemu/` — TinyEMU 2019-12-21 source with the QNX port:
  - QNX framebuffer backend (`sdl.c`) publishing to `/dev/shmem/linuxfb`;
  - QNX 9P disk, checksum, serial TAP, and socket fixes;
  - `Makefile` with `CONFIG_QNX`.
- `linuxview.c` — native QNX Screen window; maps `/dev/shmem/linuxfb` and
  posts it. Current prototype is a 1440x1440 WM-context overlay.
- `linuxstore.c` — visible BB10 Store card; writes `start-player` and forwards
  touch taps to the VM.
- `linuxapp.c` — generic visible BB10 launcher card; reads `share/app.conf`,
  requests the app launch, renders the VM frame, forwards taps.
- `screencap.c` — WM-context display capture to PPM.
- `installer.tk` — real catalog UI inside the VM (categories/search/details,
  install from the offline cache).
- `apps.tcl`, `store-catalog.json` — generated from the real Alpine 3.20
  riscv64 index.
- `build_catalog.py` — curated 51-app catalog + dependency closures.
- `build_launchers.py`, `build_bar.py` — generate one visible launcher `.bar`
  per installed app (letter icon, unique IDs, `share/app.conf`).
- `launcherd.sh` — root-side watcher: installs launcher BARs via the stock
  installer and starts the silent player from `/dev/shmem`.
- `launchd.sh`, `inputd.sh` — guest daemons: launch requested apps and inject
  taps/keys with XTEST.
- `startx.sh`, `startui.sh`, `start.sh` — guest Xorg/Store/daemon startup.
- `xorg.conf` — fbdev Xorg config, 720x720.
- `apk_repo.py` — resolve/download an Alpine riscv64 package set and build
  `catalog.json` for the UI.

## Build

TinyEMU (from this directory):

```sh
make -C tinyemu CC=/c/bb/src/linux-player/qnx-gcc \
  CONFIG_QNX=y CONFIG_SDL=y CONFIG_FS_NET= CONFIG_INT128= \
  CONFIG_X86EMU= CONFIG_SLIRP=y LDFLAGS="-lsocket" EMU_LIBS="-lm"
```

Player/screencap (BB10 QNX GCC):

```sh
qnx-gcc -O2 linuxview.c -o linuxview -lscreen
qnx-gcc -O2 screencap.c -o screencap -lscreen
```

## Runtime on the phone

- Player tools live under `/accounts/devuser/haret`; root-run binaries are
  copied to `/var/rootdata/linuxplayer` and trusted with
  `/proc/boot/pathtrust "!<path>"`.
- `temu` runs the Alpine image from
  `/accounts/devuser/haret/linux-player/alpine.img` with `-rw`.
- The guest mounts the phone share at `/mnt` (9P) and installs packages from
  `/mnt/apk` with `apk add --allow-untrusted <files>`.
- The App Store UI is Tk; the framebuffer is `/dev/shmem/linuxfb`.
- `linuxview` is the current display prototype; the next step is the silent
  player `.bar` joining the Store card's Screen group, instead of a WM overlay.

## Store and drawer model

- The VM boots **clean**: runtime, Store, player, Xorg/Tk, fonts. No Linux
  apps are pre-installed.
- The Store lists **real Alpine 3.20 riscv64 apps** (currently 51 curated
  apps with full dependency closures, 569 staged packages). Install downloads
  from the cache and runs `apk add`.
- After an app installs, the Store writes `install <pkg>` to
  `/mnt/launcher.request`. The root watcher installs the generated launcher
  BAR; the app then appears in the BB10 drawer with its own name/icon.
- Tapping a launcher opens its card: it writes `launch <pkg> <cmd>` to
  `app.request`, the guest `launchd.sh` runs the app, and the launcher card
  renders `/dev/shmem/linuxfb`.
- The player stays a silent system `.bar`; it owns the VM, framebuffer and
  lifecycle. Only the Store and installed-app launchers are visible cards.
- Touch/keyboard: cards write `tap x y`/`key ...` to `input.events`; the guest
  `inputd.sh` injects them with `xdotool`/XTEST.

## Proven on the Passport (2026-12-12)

- The silent player `.bar` runs the guest from the 2 GB app disk (`/dev/vdb`
  mounted at `/usr`); the app disk holds the runtime + installed apps only.
- The real Store UI is visible and interactive; 51 real Alpine apps.
- Store install -> generated launcher BAR -> BB10 drawer icon:
  **X Eyes** installed, and
  `/apps/com.linuxplayer.app.xeyes.gYABgL000050000000000000.ns` appeared.
- Drawer launcher -> app: the **xcalc** launcher card is running and the guest
  runs `xcalc`; the same request path launched **xeyes**.
- Touch: Store card writes `tap x y`; guest `inputd.sh` injects with
  `xdotool`/XTEST; category, row, details and Install were driven successfully.
- Boot: the watcher is added to the 4.3 root addon
  `/var/addons/passport/init/start.sh` (backup
  `/var/rootdata/passport_start.sh.bak-linux`). The player runs as root from
  `/var/rootdata/linuxplayer` after `pathtrust "!..."` (the 4.3 method).

## Catalog examples

- Internet: Dillo, Epiphany/WebKit, Claws Mail, Transmission, Remmina.
- Office: AbiWord, Gnumeric, LibreOffice Writer/Calc, Osmo.
- Graphics: GIMP, Inkscape, Evince, Xpdf, GPicView.
- Security: Nmap, tshark, Wireshark, Aircrack-ng, Hydra, John, Nikto.
- Development: GCC, Python 3, Git, Geany, Vim.
- Desktop/system: PCManFM, Mousepad, Galculator, tmux, htop, X utilities.

## Known issues

- Alpine image must be rebuilt cleanly after a mid-write VM kill; always
  `sync` and shut down before killing `temu`. Recipe in
  `notes/linux-player-ui-and-screen-2026-12-11.md`.
- Live **download-on-demand** is not wired yet; the Store installs from the
  staged 675 MiB local Alpine cache. Guest SLIRP is still unresolved, so the
  next step is a host-side downloader or a shipped cache.
- **Uninstall/update** cleanup of the generated launcher BAR and the VM package
  is not wired yet.
- The boot watcher is installed in the 4.3 root addon but has **not been
  reboot-tested** (the phone has not been rebooted).
- Tk initialization is slow under emulation (~30-45 s); the production Store
  should become a native BB10 card.
- `apk` 2.14 on the 4.15 guest kernel does not accept a local directory
  repository; install direct `.apk` files.
- The app disk is 2 GB; the full 51-app catalog (1.78 GiB installed) nearly
  fills it. A larger data disk or per-app install budget is needed before
  shipping the full catalog.
