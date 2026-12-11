# Linux player — current focus

A11 is paused and kept in GitHub (see `A11-IN-GITHUB.md`). A11 was removed
from the phone; the stock 4.3 player is untouched. We are now building the
**Linux player** only.

## Goal

A real Linux player on the Passport:

- one Linux VM at a time (TinyEMU + Alpine riscv64);
- shown in a **normal BB10 app/card**, side-by-side with the stock 4.3 player;
- Linux apps install and launch from an in-player App Store/catalog;
- local/offline APK repository; no guest Internet required;
- keep BB10 and the stock 4.3 player intact; no boot-time Linux, no A11.

## Current state

- Real Linux boot: Alpine 3.20.10 riscv64, Xorg fbdev, Tk.
- Native Screen proof: `linuxview` posts `/dev/shmem/linuxfb` to a 1440x1440
  QNX Screen window. Screenshot: `C:\bb\src\linux-player\shot-after5.png`.
- App Store UI: Tk catalog with Install/Launch; local APK repo.
  Apps: X Terminal (319 KiB), X Eyes (11 KiB), X Calculator (20 KiB),
  X Font Selector (20 KiB), X Message (9 KiB), Process Monitor (130 KiB).
- The Linux player sources/scripts are in `tools/linux-player`; TinyEMU
  source is in `tools/linux-player/tinyemu`.
- Known issue: the Alpine image became unreliable after killing the VM
  mid-write; a clean rebuild with `sync` is required. Input is not wired yet;
  the current `linuxview` is a full-screen overlay, not a normal BB10 card.

## Next steps

1. Clean Alpine image rebuild (recipe in
   `notes/linux-player-ui-and-screen-2026-12-11.md`).
2. Package the player as a **normal BB10 app/card**: application-context
   window, app starts/stops `temu`, reads the shared framebuffer; no root WM
   overlay. The shell manages it as a card.
3. Input: add `xf86-input-libinput`, TinyEMU `input_device: "virtio"`, and a
   QNX input bridge from the app window to the VM.
4. App Store: install/launch from the local APK repo; add security tools
   (`nmap`, `tcpdump`, `tshark` CLI, `sqlmap`, `hydra`, `john`, `socat`).
5. Per-app BB10 cards later, using the stock 4.3 window/group contract in
   `analysis/stock-player` as reference — not A11.
6. Lifecycle: one Linux app at a time, 384 MB guest, clean shutdown/sync.

## Rules

- Do not press Start Android / the custom service.
- Do not modify the stock 4.3 player.
- Do not commit the local A11 deletions with Linux work; stage Linux paths
  explicitly.
- A11 stays in GitHub for later.
