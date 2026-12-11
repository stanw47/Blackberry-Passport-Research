# Berrycore runtime audit — 2026-12-11

**Phone:** BLACKBERRY-E538, BB10 10.3.3.3216, MSM8974AA.
**Connection:** fresh 4096-bit RSA key enrolled through `Connect.jar` (port 4455);
SSH as `devuser`; root through `/base/bin/__root`. Connect.jar left running.
No `go_request`; `/var/addons/passport/init/start.sh` is running its idle loop.

## What is installed

- **Term49:** `/apps/com.example.Term49.gYABgFEqMSpja5S6kL.DWpWmq50`
  (root-only `native/`: `Term49`, SDL12, TouchControlOverlay, mksh/ssh/scp/sftp,
  terminfo).
- **Berrycore:** `/accounts/1000/shared/misc/berrycore`, version **v0.90.0**
  ("QNX Extended Userland"). Environment in `env.sh`.
  Packages include bash 5.0, coreutils, tmux, python3 (QNX), curl, wget,
  ffmpeg, gcc 9.3, make, git, ssh, nmap data dir, etc.

## Runtime type (measured, not assumed)

`berrycore/bin/bash` is **ELF32 ARM with `PT_INTERP /usr/lib/ldqnx.so.2`** and
NEEDED `libc.so.3`, `libncursesw.so.1`, `libiconv.so.1` — a **QNX Neutrino
native binary**, not a Linux ELF.

`env.sh` confirms it:

- `QNX_TARGET=$NATIVE_TOOLS/target_10_3_1_995/qnx6`
- `LD_LIBRARY_PATH=...:$QNX_TARGET/armle-v7/usr/lib:$NATIVE_TOOLS/lib`
- `MAKEFLAGS="-I$QNX_TARGET/usr/include"`
- `QNX_HOST=$NATIVE_TOOLS`
- `python` → `/base/usr/bin/python3.2` (QNX)

**Berrycore is a Linux-like QNX userland.** It does not provide Linux syscalls
or a Linux ELF loader.

## The only actual Linux runtime: `bb10-linux`

- Package `bb10-linux-1.0` is installed.
- `bin/linux` launches `bin/mini-rv32ima-clean` (27,240 B, QNX binary) with
  `share/bb10-linux/Image` (6,607,152 B):
  `-m 268435456` (256 MB), `-k "console=ttyS0"`.
- The kernel `Image` contains a **BusyBox 1.36.1 initramfs**; visible kernel
  strings are `console=ttyS0`, `rdinit=`, `init=`. No framebuffer, DRM, or
  virtio-gpu strings.
- `bin/qnx-bridge-wget` is a narrow QNX socket helper that executes `wget` on
  the QNX side for the guest; it is not a general network stack.
- There is no persistent rootfs, package manager, or display device.
  This is a **console-only RISC-V demo**, not a workspace.

## GUI / X11

Berrycore ships `libX11.so.6`, libxcb, `bin/xeyes`, `bin/run_xeyes.sh`.
`run_xeyes.sh` sets `DISPLAY=:0` and says "Make sure an X server is running",
but **no X server is installed** (no `Xvfb`, `Xorg`, `Xqnx`, `Xphoton` in
Berrycore or `/proc/boot`). The X11 binaries are QNX-compiled clients with no
display server.

## Hypervisor

`/bin/hyperm` exists (14,436 B, root-only), but the running kernel image is
`procnto-smp-instr`; no `qvm`/`hyperm` process is running. The current BB10
image is **not hypervisor-enabled**, so a QNX-hosted Linux VM is not available
as-is.

## Consequence for the Linux player

A BB10 card can host a QNX Screen window and QNX processes (the stock 4.3
player contract; A11 is paused and kept in GitHub). It **cannot load unmodified Linux ELF binaries**, because QNX is not
Linux. Therefore an unmodified Linux GUI app (Wireshark, Burp, GQRX, etc.)
cannot run in a BB10 card on the current runtime.

The possible routes are:

1. **Real Linux VM/emulator with a virtual display and a practical rootfs.**
   The installed RV32 emulator is console-only and slow; QEMU system-mode does
   not exist for QNX; the hypervisor is not enabled. This is a major build.
2. **Port the GUI apps to QNX** (X11/Wayland/GTK/Qt): no longer "Linux apps",
   and very large.
3. **Build a Linux syscall compatibility layer for QNX**: research-scale.
4. **Practical now:** a "Linux tools" player card that runs QNX-native
   Berrycore CLI tools (nmap, tcpdump, tshark CLI, python, etc.) side-by-side
   with the Android 4.3 player. Fast, uses what is already installed; not a
   GUI Linux app player.

## Recommendation

Use route 4 now, and treat route 1 as a separate research project with a hard
gate: prove a Linux kernel + display device + Screen viewer before any UI work.
The Android 4.3 player remains the GUI app player; Term49/Berrycore covers the
Linux-style CLI and security tooling.
