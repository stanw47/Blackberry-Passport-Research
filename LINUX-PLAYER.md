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

- Real Linux boot: Alpine 3.20.10 riscv64, Xorg fbdev, Tk.
- Native Screen proof: `linuxview` posts `/dev/shmem/linuxfb` to a 1440x1440
  QNX Screen window. Screenshot: `C:\bb\src\linux-player\shot-after5.png`.
- Real Store catalog generated from the Alpine 3.20 riscv64 index:
  **51 curated apps / 569 packages / 675 MiB**, with category/search/details
  UI and on-demand install from the offline cache.
- The Store UI is currently Tk inside the VM (prototype). The BB10 Store card
  and per-app launcher cards are the production surface.
- The Linux player sources/scripts are in `tools/linux-player`; TinyEMU
  source is in `tools/linux-player/tinyemu`.
- Current VM base still has a few demo X apps; they are being removed so the
  image is runtime-only. Launcher BAR generation and input are next.

## Next steps

1. Clean the image: remove the demo X apps, keep only Xorg/Tk/fonts/runtime.
2. Generate **per-app launcher BARs** (visible drawer icon, unique app ID,
   name/icon, launch request) and install one when the Store installs the app.
3. Store flow: download/install -> create launcher -> drawer icon -> tap ->
   player launches the app in the launcher card.
4. Input: Store/launcher touch -> 9P input file -> `xdotool`/XTEST in the
   guest (already proven with the category buttons), then keyboard.
5. Small root-side launcher watcher (part of the public installer) to submit
   launcher BARs through the installer PPS path.
6. Lifecycle: one Linux app at a time, 384 MB guest, clean shutdown/sync.
7. Later: non-Alpine apps, online downloads, security/Kali tools, hardware.
8. Use the stock 4.3 window/group contract in `analysis/stock-player` as
   reference — not A11.

## Rules

- Do not press Start Android / the custom service.
- Do not modify the stock 4.3 player.
- Do not commit the local A11 deletions with Linux work; stage Linux paths
  explicitly.
- A11 stays in GitHub for later.
