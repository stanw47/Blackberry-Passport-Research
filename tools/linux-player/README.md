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
- The 2 GB app disk currently fails to appear as `/dev/vdb` in the clean
  `init=/bin/sh` boot (root image still boots); the player/app-disk switch is
  being fixed. The root image is runtime-only and limited to small test apps.
- Store-card touch forwarding is implemented in C but still needs a rebuilt
  Store BAR and a real-touch validation.
- The player `start-player` path copies the installed player to `/dev/shmem`
  and runs it; the app-disk mount issue must be fixed before the production VM.
- `apk` 2.14 on the 4.15 guest kernel does not accept a local directory
  repository; install direct `.apk` files.
- TinyEMU SLIRP has a QNX host-socket/DNS issue; current installs use the
  staged local cache, not live downloads.
- Tk initialization is slow under emulation (~30-45 s); the production Store
  should become a native BB10 card.
- Per-app launcher BARs are generated and installed, but uninstall/update
  cleanup of the launcher BAR is not wired yet.
