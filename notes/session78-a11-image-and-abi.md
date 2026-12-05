# Session 78 — the A11 image, its ABI, and the resmgr contract

Date 2026-10-31. Follows session 77 (binder decompiled).

## 1. Reconstructing the A11 image

`lineage-18.1-20250101-UNOFFICIAL-wseries.zip` is a **block-based OTA**:

```
system.new.dat.br   518.8 MB   (brotli)
system.transfer.list   6,259 B
boot.img             7.1 MB
```

`tools/player-map/sdat2img.py` (new) decompresses the brotli stream and applies
the transfer list. The list's range syntax in this build is **comma-separated,
half-open**:

```
new  4,0,287,516,1253     ->  [0,287) + [516,1253)
zero 6,287,516,32771,...  ->  [287,516) + [32771,33284) + ...
erase 4,310840,...        ->  ...
```

Proof of the semantics: the ext4 inode for `/` stores its extent at block 516,
and the directory block `02 00 00 00 0c 00 01 02 ".".` appears in the dat at
stream block 287 — exactly `[0,287)` = 287 blocks, so dat 287 → dest 516.

Result: `system.img`, 2 GiB, **524,288 blocks**, of which **305,483 carry data**
(the rest is `zero` ranges). Verified by reading the ext4 metadata.

`tools/player-map/ext4read.py` (new) is a minimal read-only ext4 extractor
(superblock, group descriptors, extents, directories) used to pull files out.

## 2. What the image says about the ABI

| fact | evidence |
|---|---|
| the whole userspace is **ELF32 ARM** | `readelf -h /system/lib/libbinder.so` → `ELF32`, `ARM` |
| **libbinder uses the 64-bit binder ABI** | disassembly of `IPCThreadState::talkWithDriver`: `movw r6,#0x6201; movt r6,#0xc030` → ioctl `0xC0306201` |
| bionic is in an **APEX** | `/system/lib/libc.so` is a symlink to `/apex/com.android.runtime/lib/bionic/libc.so`; the apex is unpacked at `/system/apex/com.android.runtime/` |
| bionic binaries | `libc.so` 1,087,032 B, `libm.so` 124,224 B, `libdl.so` 5,696 B (all ELF32); `ld-android.so` → `/system/lib/ld-android.so` |

⇒ **Do not** rely on the 32-bit ABI. The prebuilt libbinder speaks the Android 8+
64-bit wire format (`0xC0306201`, 48-byte `binder_write_read`, 32-byte
`flat_binder_object`). A replacement resmgr must implement that ABI — or we
rebuild the userspace with `TARGET_USES_64_BIT_BINDER := false`.

`/system/apex/com.android.runtime/lib/bionic/`: `libc.so`, `libdl.so`,
`libdl_android.so`, `libm.so`; `lib/`: `ld-android.so`, `libc++.so`,
`libbase.so`, `libdexfile_support.so`.

## 3. Consequences for the player port

1. **Resmgr ABI**: implement the 64-bit binder ABI and report
   **BINDER_CURRENT_PROTOCOL_VERSION = 8** (A11), not 7 (RIM's 4.3 driver).
2. **APEX**: for a QNX player we should build a **non-APEX** image (or flatten
   the apex into `/system/lib`), because APEX mounting is an Android-kernel
   feature we do not have.
3. **Bionic**: the WS1 shim must interpose on this exact `libc.so`
   (1,087,032 B, Android 11), not the 4.3 one.

## 4. Next artifact

`tools/a11-player/binder-resmgr/` — a QNX resmgr skeleton implementing
VERSION(8), CFG (shm + `mmap_peer`), WRITE_READ framing with the 64-bit ABI, and
the client gate, built against the QNX stub-libc recipe.
