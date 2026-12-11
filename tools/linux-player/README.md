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
- `screencap.c` — WM-context display capture to PPM.
- `installer.tk` — Tk App Store UI (Install/Launch).
- `apps.tcl` — app catalog with package names/files, sizes and dependencies.
- `startx.sh` — start Xorg on `/dev/fb0` (do not add `-s 0`; that variant
  exited on this build).
- `startui.sh` — start the App Store on `DISPLAY=:0`.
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

## Alpha app set

- X Terminal (`xterm`, 319 KiB)
- X Eyes (`xeyes`, 11 KiB)
- X Calculator (`xcalc`, 20 KiB)
- X Font Selector (`xfontsel`, 20 KiB + `libintl`, 33 KiB)
- X Message (`xmessage`, 9 KiB)
- Process Monitor (`htop`, 130 KiB)

## Known issues

- Alpine image must be rebuilt cleanly after a mid-write VM kill; always
  `sync` and shut down before killing `temu`. Recipe in
  `notes/linux-player-ui-and-screen-2026-12-11.md`.
- Xorg currently has no input driver; touch/keyboard forwarding is not wired.
- `apk` 2.14 on the 4.15 guest kernel does not accept a local directory
  repository; install direct `.apk` files.
- TinyEMU SLIRP has a QNX host-socket/DNS issue; local installs do not need it.
- The current player window is a full-screen overlay; the silent player `.bar`
  plus the Store card are the next work. Per-app drawer cards are optional
  later, not the current model.
