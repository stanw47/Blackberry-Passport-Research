# Linux player — current focus

A11 is paused and kept in GitHub (see `A11-IN-GITHUB.md`). A11 was removed
from the phone; the stock 4.3 player is untouched. We are now building the
**Linux player** only.

## Goal

A real Linux player on the Passport:

- one Linux VM at a time (TinyEMU + Alpine riscv64);
- **Store card** is the only visible Linux app in the BB10 drawer;
- the **player is a silent system `.bar`** (like the stock 4.3 player) and
  renders Linux apps inside the Store card;
- Linux apps install and launch from the Store;
- local/offline APK repository; no guest Internet required;
- keep BB10 and the stock 4.3 player intact; no boot-time Linux, no A11.

## Current state

- Real Linux boot: Alpine 3.20.10 riscv64, Xorg fbdev, Tk.
- Native Screen proof: `linuxview` posts `/dev/shmem/linuxfb` to a 1440x1440
  QNX Screen window. Screenshot: `C:\bb\src\linux-player\shot-after5.png`.
- Prototype App Store UI: Tk catalog inside the VM with Install/Launch;
  local APK repo. The production Store will be the BB10 drawer card.
  Apps: X Terminal (319 KiB), X Eyes (11 KiB), X Calculator (20 KiB),
  X Font Selector (20 KiB), X Message (9 KiB), Process Monitor (130 KiB).
- The Linux player sources/scripts are in `tools/linux-player`; TinyEMU
  source is in `tools/linux-player/tinyemu`.
- Clean Alpine image rebuilt; the package install is running now. Input is
  not wired yet; the current `linuxview` is a full-screen overlay. The silent
  player `.bar` and the Store card are the next implementation step.

## Next steps

1. Clean Alpine image rebuild (recipe in
   `notes/linux-player-ui-and-screen-2026-12-11.md`).
2. Build the **silent player `.bar`** (no drawer icon; starts/stops `temu`,
   reads the shared framebuffer) and the **Store card** (normal BB10 app;
   the only visible Linux card). The player joins the Store's Screen group.
3. Input: add `xf86-input-libinput`, TinyEMU `input_device: "virtio"`, and a
   QNX input bridge from the app window to the VM.
4. App Store: install/launch from the local APK repo; add security tools
   (`nmap`, `tcpdump`, `tshark` CLI, `sqlmap`, `hydra`, `john`, `socat`).
5. Keep the drawer model: only the Store is a visible card; the player stays
   a silent system `.bar`. Per-app drawer cards are an optional later
   extension, not the current model. Use the stock 4.3 window/group contract
   in `analysis/stock-player` as reference — not A11.
6. Lifecycle: one Linux app at a time, 384 MB guest, clean shutdown/sync.

## Rules

- Do not press Start Android / the custom service.
- Do not modify the stock 4.3 player.
- Do not commit the local A11 deletions with Linux work; stage Linux paths
  explicitly.
- A11 stays in GitHub for later.
