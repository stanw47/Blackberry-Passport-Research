# Linux player: UI + native Screen window — 2026-12-11

A11 is paused and kept in GitHub; phone A11 was removed. This note is
Linux-only; any A11 references below are historical and are not the active
path.

## What now works

- **Real Linux runtime:** Alpine 3.20.10 riscv64 under TinyEMU on QNX.
- **GUI stack:** Xorg (fbdev), Tk, xterm, twm, fonts; 89 Alpine packages,
  ~45 MiB installed on a 256 MiB ext2 image.
- **Native player window:** `linuxview` creates a 1440x1440
  **window-manager-context** Screen window, reads `/dev/shmem/linuxfb`,
  scales 720x720 -> 1440x1440, and posts it. It is composited over the BB10
  home screen (the screen goes black when the window is up).
- **Screenshot proof:** `C:\bb\src\linux-player\shot-after5.png` shows the
  full-screen Linux App Store UI on the Passport display. The guest-side
  frame is `C:\bb\src\linux-player\linuxfb-ui4.bin` (seq 1191, 66% non-black).
- **App Store UI:** `installer.tk` + `apps.tcl`, Tk 8.6, local/offline.
  Rows: X Terminal (319 KiB), X Eyes (11 KiB), X Calculator (20 KiB),
  X Font Selector (20 KiB), X Message (9 KiB), Process Monitor (130 KiB).
  Each row has Install/Launch; installed-state is read from
  `/lib/apk/db/installed`; installs run
  `apk add --allow-untrusted /mnt/apk/<file> [deps]`.

## Local package repository

- Built with `tools/linux-player/apk_repo.py`; Alpine 3.20 riscv64 indexes
  resolved on the PC, packages downloaded to
  `C:\bb\src\linux-player\apk-repo`.
- Base GUI closure: 79 packages, 15.5 MiB download / 40 MiB installed.
- Added small installable apps: `xcalc-1.1.2-r0.apk`, `xfontsel-1.1.1-r0.apk`,
  `xmessage-1.0.6-r0.apk`, plus `libintl-0.22.5-r0.apk`; all staged in
  `/accounts/devuser/haret/linux-share/apk`.
- `apk` 2.14 on the 4.15 guest kernel does **not** accept a local directory
  as a repository (`opening /opt/apk: No such file or directory`), so install
  direct `.apk` files. The UI does this.
- The repo is copied to `/mnt/apk` via 9P, not `/opt/apk`.

## Native window contract

- `linuxview.c` uses `SCREEN_WINDOW_MANAGER_CONTEXT`, `SCREEN_FORMAT_RGBA8888`,
  size 1440x1440, zorder 30000, `SCREEN_SENSITIVITY_ALWAYS`,
  `SCREEN_IDLE_MODE_KEEP_AWAKE`, and re-asserts visible/zorder every 60 frames.
- Runs as root from `/var/rootdata/linuxplayer/linuxview`, after
  `/proc/boot/pathtrust "!..."`; running from the devuser-owned directory
  gave `Operation not permitted`.
- `screencap` (WM context) captured the display; `shot-after5.ppm` is
  1440x1440 P6.
- Full per-app BB10 cards should follow the stock 4.3 player window/group
  contract in `analysis/stock-player` (reference only; A11 is paused).
  The current `linuxview` is a full-screen overlay, not yet a card.

## Current blocker (image fragility)

Repeated killing of the VM while `apk`/Xorg had dirty page cache produced
zero-filled installed files (Xorg/xterm headers became `00 00 00 00`).
`apk fix` could not repair untracked files; a full reinstall plus `sync`
restored valid ELF. The image is now unreliable after the last un-synced
kills; Xorg no longer starts in it. **A clean rebuild is required** before
showing the updated catalog (title/status fixes + new apps).

## Clean rebuild recipe

1. On the phone: `dd if=/dev/zero of=alpine.img bs=1048576 count=256`.
2. Boot the official TinyEMU RV64 Buildroot image with `alpine.img` as
   `drive1` and the 9P share at `/mnt`; in the guest:
   `mke2fs /dev/vdb`, `mount /dev/vdb /target`,
   `tar -xzf /mnt/alpine-minirootfs.tar.gz -C /target`,
   `echo nameserver 10.0.2.3 > /target/etc/resolv.conf`,
   `sync`, `umount`, `poweroff`.
3. Boot Alpine (`tinyemu-alpine.cfg`, `-rw`, 384 MB); mount `/proc`, `/sys`,
   `/mnt`; `apk add --allow-untrusted /mnt/apk/*.apk`; **`sync`**; wait for
   triggers; `poweroff`. Never kill the VM before `sync`.
4. Start `startx.sh` (no `-s 0`; that variant exited), wait ~30 s; run
   `startui.sh`; wait; verify `/dev/shmem/linuxfb` is non-black.
5. Run `linuxview` as root; capture with `screencap`.

## Remaining work

1. Clean image rebuild + updated UI screenshot (title, installed states,
   Install buttons for xcalc/xfontsel/xmessage).
2. Input: add `xf86-input-libinput` (+ deps), set TinyEMU
   `"input_device": "virtio"`, add a QNX input bridge fed by Screen touch/
   keyboard events (use the stock 4.3 input contract in
   `analysis/stock-player`); then the Install/Launch buttons are usable on
   the phone.
3. Per-app BB10 cards: shell group integration / a Linux player service,
   not a single overlay window.
4. Security tools: resolve and stage `nmap`, `tcpdump`, `tshark` CLI,
   `sqlmap`, `hydra`, `john`, `socat`, `python3`; keep the catalog sizes small.
   Outbound guest networking (TinyEMU SLIRP) still has a QNX host-socket/
   DNS issue; local installs do not depend on it.
5. Resource/lifecycle: 384 MB guest, one Linux app at a time, clean
   shutdown/sync, keep the 4.3 player untouched.
