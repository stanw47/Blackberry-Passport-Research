# Linux player runtime bring-up — 2026-12-11

**Goal:** a real Linux runtime with its own install/launch model, coexisting
with BB10 and the stock 4.3 Android player. Not a console app, not a launcher.

## 1. Connection

- Phone: `BLACKBERRY-E538`, BB10 10.3.3.3216, MSM8974AA.
- Fresh 4096-bit RSA key enrolled through `Connect.jar` (4455); SSH as
  `devuser`; root through `/base/bin/__root`.
- Connect.jar left running. No `go_request`; `/var/addons/passport` idle.

## 2. Berrycore finding

See `notes/berrycore-runtime-audit-2026-12-11.md`.

- Berrycore is a **QNX Extended Userland** (`ldqnx.so.2`, `libc.so.3`), not
  Linux. Its only Linux is `bb10-linux` = `mini-rv32ima` + a 6.6 MB RISC-V
  kernel/BusyBox initramfs, console-only (`ttyS0`), 256 MB, no display, no
  persistent rootfs, no package manager.
- X11 libs and `xeyes` exist but no X server.
- No hypervisor-enabled `procnto`; `/bin/hyperm` is present but unused.

**Consequence:** a real Linux runtime needs a full-system emulator. The
existing `mini-rv32ima` is the seed, but it lacks display, block, network and
input devices.

## 3. TinyEMU port to QNX (new runtime)

Source: `C:\bb\src\linux-player\tinyemu-2019-12-21` (TinyEMU 2019-12-21, MIT).

Build: BB10 NDK QNX GCC (4.6.3), Android NDK `make`, QNX sysroot.

QNX changes (all in the TinyEMU tree):

- `temu.c`: no Linux TAP; console initialized even when a display is present;
  EOF on the input pipe does not kill the VM.
- `cutils.h`: QNX `bswap_32` via `__builtin_bswap32`; local `CONFIG_VERSION`.
- `Makefile`: no `-DCONFIG_VERSION` shell quoting; `CONFIG_QNX` uses a 9P-disk
  stub instead of the not-yet-ported `fs_disk.c`.
- `fs_disk_qnx_stub.c`: link-time stub; 9P disk is a later port.
- `sdl.c` replaced by a **QNX framebuffer backend**: it copies TinyEMU’s
  simple-framebuffer dirty rectangles into `/dev/shmem/linuxfb` with a header
  `{magic, width, height, stride, seq}`. The original SDL driver is kept as
  `sdl.c.orig`.

Build flags:

```sh
make CC=/c/bb/src/linux-player/qnx-gcc \
  CONFIG_QNX=y CONFIG_SDL=y CONFIG_FS_NET= CONFIG_INT128= \
  CONFIG_X86EMU= CONFIG_SLIRP= EMU_LIBS="-lm"
```

Result: `temu` (~549 KB), ELF32 ARM, `PT_INTERP /usr/lib/ldqnx.so.2`,
NEEDED `libm.so.2`, `libc.so.3`.

## 4. First Linux boots (measured on the Passport)

Using TinyEMU’s official RISC-V image:

- `bbl32.bin` (53,730 B), `kernel-riscv32.bin` (3,253,116 B),
  `root-riscv32.bin` (4,194,304 B).
- Config: `machine=riscv32`, 128 MB, `console=hvc0 root=/dev/vda rw`,
  `drive0` rootfs.
- Guest: **Linux 4.15.0 riscv32**, BusyBox 1.36.1, shell prompt.
- Measured guest kernel boot: ~0.8 s; `poweroff -f` at ~2.7 s guest time.
- `free` reports **56 MB** total (open issue: the 128 MB config is not fully
  visible; likely the boot loader/kernel memory limit).
- Rootfs: 4 MB ext2, 2.6 MB used; no package manager.

Installed at `/accounts/devuser/haret/linux-player` on the phone.

## 5. Display path (proved end to end)

Config adds:

```json
"display0": { "device": "simplefb", "width": 720, "height": 720 }
```

Guest results:

- `/dev/fb0` exists: `crw------- root root 29,0`.
- `/proc/fb`: `0 simple`.
- `dd if=/dev/urandom of=/dev/fb0 bs=4096 count=512` wrote 2,097,152 bytes
  at ~1.1 MB/s.
- `/dev/shmem/linuxfb` header: magic `0x4c464258`, 720x720, stride 2880,
  `seq=212`, 99.58% nonzero pixels. Captured frame confirms the path.
- Preview: `C:\bb\src\linux-player\linuxfb-preview.png`.

This is the frame source the QNX Screen player will blit.

## 6. Network

TinyEMU SLIRP compiled for QNX (`-lsocket`) and runs.

- Guest virtio NIC `eth0` appears; `ifconfig eth0 up`, static
  `10.0.2.15/24`, gateway `10.0.2.2`.
- `ping 10.0.2.2` succeeds (3 ms).
- DNS not configured (`bad address 'example.com'`); set
  `nameserver 10.0.2.3` or use a local package feed.
- No inbound host forwarding yet; no Wi-Fi monitor mode pass-through.

## 7. Next steps (in order)

1. **Lean distro.** Recommended: Alpine **riscv64** (musl, `apk`, large
   lightweight package set), booting the official 64-bit TinyEMU kernel/bbl.
   Fallback: Buildroot **riscv32** with a curated package feed if RV64
   emulation is too slow.
2. **Persistent disk + app install.** Create a writable ext2 image on the
   phone/SD, boot Alpine from it, and use `apk` (local feed or SLIRP).
   Port TinyEMU’s 9P disk (`fs_disk.c`) so the PC/BB10 side can stage
   packages into the guest.
3. **BB10 Screen player.** Use the stock 4.3 player contract in
   `analysis/stock-player` and the Linux player sources in
   `tools/linux-player` (`linuxview.c`, `screencap.c`):
   - Screen window/card creation;
   - `/dev/shmem/linuxfb` blit;
   - keyboard/touch input -> TinyEMU virtio-input;
   - status/control, close/back lifecycle.
4. **App catalog / launch model.** Each Linux app gets a BB10 card/icon
   (like the 4.3 player); the player launches the app in the guest and binds
   its window. One app at a time first.
5. **Security tools.** `nmap`, `tcpdump`, `tshark`, Python, etc. Inside the
   guest; hardware limits (Wi-Fi monitor, USB host, modem) remain separate.

## 8. Risks

- **Performance:** TinyEMU is an interpreter; RV64 + Alpine + X may be slow.
  Benchmark before committing the GUI stack.
- **Memory:** 56 MB visible in the RV32 guest; need the full 128/256 MB for a
  desktop.
- **No GPU:** all rendering is CPU/framebuffer; no Adreno acceleration.
- **RAM coexistence:** one Linux VM + the 4.3 player on 3 GB needs a small
  guest (256-512 MB) and careful lifecycle.
- **Input/UX:** Screen input mapping, soft keyboard, and per-app cards are
  real work; the stock 4.3 player analysis in `analysis/stock-player` is the
  starting point.
