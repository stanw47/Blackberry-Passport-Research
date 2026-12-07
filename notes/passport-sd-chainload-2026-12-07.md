# Passport microSD chain-load assessment (2026-12-07)

Goal: boot LineageOS 18.1 / Android 11 on the retail Passport from microSD using a
HaRET-style chain-load from rooted BB10, leaving the eMMC and bootloader untouched.

## Sources

- Reddit Q20 microSD project (`u/EducationalPeanut866`, December 2026): BB10 boots
  first, a root loader stops QNX, jumps to Linux 3.4, Android runs from microSD,
  reboot returns to BB10. Code not released yet; the post says GitHub around Dec 9.
- Public Q20 project `github.com/giannoccarol/blackberry-classic-android`: same
  takeover technique, but **LineageOS 18.1 on internal eMMC**, not microSD. Phase 1
  only: the loader works up to the jump; Linux never reaches `map_io`; the AP
  watchdog resets the phone. Useful loader source, not a working SD recipe.
- Passport LineageOS 18.1 build on the Ventoy drive (`FLASH-AFTER-REPAIR`).
- `BBAndroids/android_device_blackberry_wseries` and
  `BBAndroids/android_kernel_blackberry_msm8974`.

## Passport boot.img layout

`lineage-18.1-20250101-UNOFFICIAL-wseries.zip` contains `boot.img`:

- zImage: 5,341,064 B
- ramdisk: 869,998 B (single `init`, empty dirs)
- six concatenated DTBs: 1,255,424 B total, 208,896 B each
- page size 2048; load addresses from the header: kernel 0x00008000,
  ramdisk 0x01000000

DTB selection:

| # | compatible | note |
|---|---|---|
| 0 | `qcom,msm8974-wolverine` | older wolverine |
| 1 | `qcom,msm8974-wolverine` | **WOLVERINE V5+** — retail E538 Rev 05 |
| 2 | `qcom,msm8974-wichita` | |
| 3-5 | `qcom,msm8974-oslo` | prototype variants; #5 has wolverine product tags |

The Passport E538 is `WINDERMEREEMEA_Rev:05`, so DTB 1 is the target.

The DTB carries an `android,fstab` node with the first-stage `/system` entry:
`/dev/block/platform/msm_sdcc.1/by-name/system`. The full fstab is in
`/system/vendor/etc/fstab.qcom` (2,376 B) and also uses `msm_sdcc.1`.

## MicroSD current state

The card is 32 GB, but Windows sees **one MBR partition of type 16-bit FAT
covering the whole card**, while the FAT32 filesystem inside is only 512 MB. The
root contains only the BB10 folder skeleton (`music`, `photos`, ...). There are no
Android files. The Linux flash did not produce a usable Android layout.

## Prepared patched images

`tools/passport-sd-chainload/patch_sd_images.py` builds into
`F:\Passport-SD-Build`:

- `zImage` (5,341,064 B)
- `ramdisk.gz` (869,998 B)
- `dtb-wolverine-v5-sd.dtb` (208,896 B; DTB 1, fstab patched)
- `system-sd.img` (2 GiB; `/system/vendor/etc/fstab.qcom` patched)
- `bootargs.txt`

Patches: all fstab paths `msm_sdcc.1` → `msm_sdcc.2`; bootargs
`androidboot.bootdevice=msm_sdcc.2`. The DTB still needs `chosen/bootargs`,
`linux,initrd-start` and `linux,initrd-end` added with `dtc`/`fdtput`.

## Intended SD layout (GPT)

| Partition | Size | FS | Name |
|---|---:|---|---|
| 1 | 128 MiB | FAT32 | `boot` — zImage, ramdisk, DTB |
| 2 | 2 GiB | ext4 | `system` — `system-sd.img` |
| 3 | 640 MiB | ext4/f2fs | `cache` |
| 4 | rest | f2fs/ext4 | `userdata` |
| 5 | 32 MiB | ext4 | `persist` (optional) |
| 6 | 64 MiB | vfat | `modem` (optional, no radio) |

The Android `by-name` symlinks come from the GPT partition names; the fstab uses
`/dev/block/platform/msm_sdcc.2/by-name/...`.

## HaRET loader port

The Q20 public `tools/loader/takeover.S` is the reference:

1. A root process attaches an interrupt handler to the QNX clock IRQ; the handler
   runs in SVC mode.
2. Core 0 masks interrupts, switches to a 1:1 page table, points a spare GIC IRQ
   at core 1 and makes it pending.
3. Core 1 parks with its MMU off.
4. Core 0 completes the clock IRQ, turns the GIC distributor off, cleans and
   invalidates L1/L2, turns its MMU off, copies the images, checks their sums,
   and jumps.

Passport differences:

- The kernel is **DT-based**: pass `r0=0`, `r1=0`, `r2=<DTB physical>`; do not
  build ATAGS/RAM banks. The wolverine DTB already describes the 3 GB RAM and
  carve-outs.
- Patch the DTB `chosen` with the cmdline and ramdisk range; the `boot.img`
  bootloader normally does this.
- The eMMC controller must stay disabled; the microSD controller (msm_sdcc.2)
  must be enabled. Patch the DTB/fstab accordingly.
- Takeover constants to verify/adapt: GIC 0x02000000 / 0x02002000, PSHOLD
  0x00800820, AP watchdog 0x0208A038, clock IRQ 18, spare park IRQ 47.
  The Q20 values are the first guess; a wrong IRQ aborts safely.
- The Passport kernel already has display, touch, keyboard, Wi-Fi and Adreno
  drivers, so the Q20 `simplefb`/board-file work is not needed.

## Blockers

- Public Q20 code has not booted Linux and is eMMC-based; the Reddit microSD code
  is not released.
- Passport qconn 4455 is currently down; SSH 22 answers but rejects our key.
  Dev Mode is on, so a reboot should restore qconn 4455 and allow key enrollment.
- The microSD must be repartitioned on Linux (ext4/f2fs/GPT names); the current
  layout is not usable.

## Fallback

The Balika011 eMMC conversion kit on the Ventoy drive is the only known working
Android-on-Passport path. It writes boot0/user partitions; the SD chain-load does
not, and is still experimental.
