# Passport microSD chain-load assessment (2026-12-07)

Goal: boot LineageOS 18.1 / Android 11 on the retail Passport from microSD using a
HaRET-style chain-load from rooted BB10, leaving the eMMC and bootloader untouched.

## Sources

- Reddit Q20 microSD project (`u/EducationalPeanut866`, December 2026): BB10 boots
  first, a root loader stops QNX, jumps to Linux, Android runs from microSD, and a
  reboot returns to BB10. Code not released yet; the post says GitHub around Dec 9.
- Public Q20 project `github.com/giannoccarol/blackberry-classic-android`: same
  takeover technique, but LineageOS 18.1 on internal eMMC, not microSD. Phase 1
  only: the loader works up to the jump; Linux never reaches `map_io`; the AP
  watchdog resets the phone. Useful loader source, not a working SD recipe.
- Passport LineageOS 18.1 build on the Ventoy drive (`FLASH-AFTER-REPAIR`).
- `BBAndroids/android_device_blackberry_wseries` and
  `BBAndroids/android_kernel_blackberry_msm8974`.

## Passport boot.img layout

`lineage-18.1-20250101-UNOFFICIAL-wseries.zip` contains `boot.img`:

- zImage: 5,341,064 B
- ramdisk: 869,998 B (single `init`, empty dirs)
- six concatenated DTBs: 1,255,424 B total
- page size 2048; header load addresses: kernel `0x00008000`,
  ramdisk `0x01000000`, tags `0x00000100`
- header cmdline uses `androidboot.bootdevice=msm_sdcc.1`; the Passport's
  microSD is on `msm_sdcc.2` (confirmed by the DTB fstab and the system fstab)

DTB selection:

| # | compatible | note |
|---|---|---|
| 0 | `qcom,msm8974-wolverine` | older wolverine |
| 1 | `qcom,msm8974-wolverine` | **WOLVERINE V5+**, retail E538 Rev 05 |
| 2 | `qcom,msm8974-wichita` | |
| 3-5 | `qcom,msm8974-oslo` | prototype variants; #5 has wolverine product tags |

The Passport E538 reports `WINDERMEREEMEA_Rev:05` in BB10, but the Android kernel
board name is `wolverine`. DTB 1 is the target: root model
`MSM 8974 WOLVERINE V5+`, `qcom,msm8974-wolverine`, a 1440x1440 Panorama panel
(the Passport's square display), and
`/firmware/android/fstab/system` already pointing at
`/dev/block/platform/msm_sdcc.2/by-name/system`.

## DTB memory map

The DTB's `/memory` node is a placeholder:

```
reg = <0x0 0x0>;
```

The bootloader normally fills it from the DDR map. HaRET passes the DTB directly
to the kernel, so `tools/passport-sd-chainload/fdt_patch.py` now sets it from the
BB10 syspage (`pidin syspage=asinfo`):

```
0x00000000-0x5fffffff  ram
0x80000000-0xdfffffff  ram
```

That is 3 GiB in two banks with a 512 MiB hole at `0x60000000-0x7fffffff`; the
kernel receives `reg = <0x0 0x60000000 0x80000000 0x60000000>`. The `/memory/*`
reserved-region children (modem, peripheral, tz_apps, secure/adsp/qsee/audio)
are preserved. Without this patch the kernel gets a zero-sized memory bank and
panics even when it is loaded at the correct address.

`fdt_patch.py` also writes the `chosen` node:

- `bootargs` with `androidboot.bootdevice=msm_sdcc.2`,
  `androidboot.selinux=permissive`, `console=tty0`, `loglevel=8`,
  `ignore_loglevel`
- `linux,initrd-start = 0x01000000`
- `linux,initrd-end = 0x010d466e` (ramdisk end)

## HaRET loader port

`tools/passport-sd-chainload/haret/` contains the Passport port:

- `takeover_passport.S` / `takeover.bin`: 4-core takeover, 2688 bytes
- `plan.py`: Passport constants and layout
- `loader.py`: device-tree loader; copies zImage, ramdisk and DTB; three park
  attaches
- `takeover.json`: entry offsets (core 0 `0x40`, core 1 `0x480`)

How it works:

1. A root process attaches an interrupt handler to the QNX clock IRQ (`40` from
   `pidin syspage=qtime`, core 0); the handler runs in SVC mode.
2. Core 0 masks interrupts, switches to a 1:1 page table, targets GIC SPIs
   `47/48/49` at cores 1/2/3 and makes them pending.
3. Cores 1-3 enter the same handler, switch to the 1:1 table, turn their MMUs
   off and park. Core 0 waits for all three.
4. Core 0 completes the clock IRQ, disables the GIC distributor, cleans and
   invalidates L1/L2, turns its MMU off, copies the images, kicks the AP
   watchdog and jumps.

Passport constants verified on the device:

- clock IRQ `40` (`pidin syspage=qtime`), GIC `0x02000000` / `0x02002000`
- park SPIs `47/48/49` (unused in `pidin irq`)
- PSHOLD `0x00800820`, AP watchdog `0x0208A038`
- the work area can land below `0x80000000`; `plan.first_level_table` maps the
  code's physical MiB 1:1 as well as its alias, because the takeover jumps to
  the physical address after the table switch
- loader runs as devuser `100:100` through root-launched
  `on -u 100:100 -A io,allow,nonroot -A interrupt,allow,nonroot
  -A mem_lock,allow,nonroot -A mem_phys,allow,nonroot`

Image layout:

| image | load address | entry |
|---|---:|---:|
| zImage | `0x00008000` | `0x00008000` (8 NOPs, branch at `0x20` to code at `0x30`) |
| ramdisk | `0x01000000` | |
| DTB | `0x02000000` | passed in `r2` |

The jump uses `r0=0`, `r1=0`, `r2=0x02000000`, the device-tree boot convention.
The Q20 `0x82000000` zImage address is wrong for the Passport; the boot.img
header value is `0x8000`.

## Test history

- First HaRET go with zImage at `0x82000000`: screen froze, went black, phone
  rebooted. eMMC/bootloader untouched.
- Diagnostic go with `--reset-at 0x109` (the pre-jump step): screen paused during
  a swipe, went black, phone rebooted. `go.log` mtime `16:21:32`, reset
  `16:21:41`, boot `16:21:46`; reset cause `trustzone initiated`,
  `err_fatal__krait_wd`. This proves the takeover reached `0x109`; the
  reset-at marker fired deliberately, not the 55 s AP watchdog.
- The first two runs still had zImage at `0x82000000` and an empty DTB memory
  node, so they could not have reached a useful kernel.
- Current go (armed): zImage at `0x00008000`, 4-core park, DTB with the 3 GiB
  memory map. The microSD is still in the PC, so even if the kernel starts it
  cannot reach Android setup yet; this run tests the handoff.

## MicroSD current state

The card is 32 GB, but Windows sees **one MBR partition of type 16-bit FAT
covering the whole card**, while the FAT32 filesystem inside is only 512 MB. The
root contains only the BB10 folder skeleton (`music`, `photos`, ...). There are no
Android files, and the card is not in the Passport. Repartitioning and writing
ext4/f2fs need Linux (or device-side tools); this Windows host has no WSL.

## Intended SD layout (GPT)

| Partition | Size | FS | Name |
|---|---:|---|---|
| 1 | 128 MiB | FAT32 | `boot` - zImage, ramdisk, DTB |
| 2 | 2 GiB | ext4 | `system` - `system-sd.img` |
| 3 | 640 MiB | ext4/f2fs | `cache` |
| 4 | rest | f2fs/ext4 | `userdata` |
| 5 | 32 MiB | ext4 | `persist` (optional) |
| 6 | 64 MiB | vfat | `modem` (optional, no radio) |

The Android `by-name` symlinks come from the GPT partition names; the fstab uses
`/dev/block/platform/msm_sdcc.2/by-name/...`.

## Next steps

1. Observe the current go: kernel output/logo/boot animation means the handoff
   worked; a reset means read `go.log`, the reset cause and timing, then debug
   the early kernel (memory map, DTB, decompressor).
2. Once the kernel starts, prepare the microSD GPT layout and write
   `system-sd.img`, then insert the card and boot to setup.
3. Keep the stock eMMC/BB10 path untouched; a reboot must return to BB10.

## Fallback

The Balika011 eMMC conversion kit on the Ventoy drive is the only known working
Android-on-Passport path. It writes boot0/user partitions; the SD chain-load does
not, and is still experimental.
