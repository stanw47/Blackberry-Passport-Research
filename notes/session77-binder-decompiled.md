# Session 77 â€” the binder driver, decompiled

Date 2026-10-31. Goal: recover the exact semantics of BB10's binder so an A11
replacement can implement it.

Toolchain: **Ghidra 12.2** (public build) headless, **JDK 25** side-by-side,
scripts in `tools/ghidra-scripts/` (`DecompileToFile.java`,
`ExportCallGraph.java`, `decompile_targets.ps1`).

Artifacts (decompiled C, Ghidra output): `system/bin/binder` (118 KB, 46
functions), `libbionic.so` (352 KB, 293 functions), plus the graphics glue and
HALs.

---

## 1. Driver skeleton â€” `main()` @0x116dc

DECOMPILED:

```c
iVar2 = slog2_register(...); slog2_set_default_buffer(...);
iVar3 = setgroups(0, NULL);
if (iVar3 == 0) {
    setregid(1000,1000);
    setreuid(1000,1000);
    FUN_00015318();                 /* ChannelCreate + pthread (monitor) */
    iVar3 = dispatch_create();
    ...
    local_c0 = iVar3;               /* dispatch */
    iVar6 = thread_pool_create(&local_c0, 2);   /* 2 threads */
    ...
    iofunc_func_init(8, ...); iofunc_attr_init(attr, 0x51b0, 0, 0);
    uVar7 = getAndroidPlayerGid();
    *(u32*)(attr+0x3c) = uVar7;     /* gid on the node */
    iVar2 = resmgr_attach(dispatch, &attr, "/dev/binder", 0,0, iofuncs, ...);
    retainBinderSystemCapabilities();
    thread_pool_start(iVar6);
    thread_pool_destroy(iVar6);
}
```

Facts:

| property | value |
|---|---|
| runs as | `setgroups(0)`, `setregid(1000,1000)`, `setreuid(1000,1000)` â€” uid/gid 1000 |
| attach path | **`/dev/binder`** |
| mode | `0x51b0` (S_IFNAM? + `0660`) â€” matches the observed `nrw-rw---- 1000 10011` |
| dispatch | `dispatch_create()` + `thread_pool_create(_, 2)` + `thread_pool_start` |
| abilities | `retainBinderSystemCapabilities()` â†’ `procmgr_ability(getpid(), â€¦)` |
| logging | slog2 buffer, verbosity 5 |

`getAndroidPlayerGid()` (libbionic @0x1f630) is a `pthread_once` cached lookup;
`getAccountGid()` returns 1000.

## 2. Client gate â€” `isAndroidClient()` (libbionic @0x1f740)

DECOMPILED (abridged):

```c
iVar1 = getAndroidPlayerGid();
iVar2 = iofunc_client_info_ext(coid, 0, &info, 1);
uVar5 = *(u32*)(info + 0x14);            /* client type */
ok = (uVar5 <= 1) || (uVar5 == 800);
if (!ok && *(int*)(info+0x20) != 800 && *(int*)(info+0x20) != iVar1) {
    for (i = 0; i < *(int*)(info+0x28); i++)
        if (*(int*)(info + 0x2c + 4*i) == iVar1) goto accept;
    return 0;
}
accept: return 1;
```

â‡’ The driver only serves clients whose **effective uid is 800 or the Android
player gid**, or who carry that gid in their supplementary groups (or whose
client type is â‰¤1 / 800). `binder_devctl` calls this first and returns EACCES
otherwise.

## 3. Protocol dispatch â€” `binder_devctl()` @0x14128 (3,132 B)

DECOMPILED (core):

```c
if (isAndroidClient(coid) != 1) return EACCES;
iofunc_devctl_verify(...);
dcmd = *(u32*)(msg + 4);
...
case VERSION:
    if (((dcmd & 0xfffffff) >> 16) != 4) return EINVAL;
    *(u32*)(msg + 0x10) = 7;        /* BINDER_CURRENT_PROTOCOL_VERSION */
    return 4;                        /* <-- version 7, exactly as measured */
case WRITE_READ:  iVar19 = binder_thread_write(proc, thread, ...);
case CFG:         ... shm setup (see Â§4)
case TXN:         ... transaction-memory info (see Â§4)
default:          iofunc_devctl_default(...)
```

The dcmd constants live in `.bss` and are compared through `DAT_` globals; the
VERSION branch is unambiguous because it writes **7** and returns 4 bytes.

## 4. Transaction memory â€” the CFG branch

DECOMPILED (verbatim, abridged):

```c
param2 = ClockCycles();
sprintf(buf, "/dev/shmem/binder_%lld", param2);
iVar7 = shm_open(buf, 0x702, 0x180);
shm_unlink(buf);
shm_ctl(iVar7, 0x401, 0, 0, *(u32*)(msg + 0x114), 0);
pvVar13 = mmap64(NULL, *(size_t*)(msg + 0x114), 0x300, 1, iVar7, 0);
*(void**)(thread + 0x444) = pvVar13;                 /* server mapping */
pvVar13 = mmap_peer(*(u32*)(coid + 0xc), 0, *(u32*)(msg + 0x114), 0x300, 1, iVar7, 0, 0);
*(void**)(msg + 0x110) = pvVar13;                    /* client VA returned */
*(u32*)(thread + 0x448) = *(u32*)(msg + 0x110);
close(iVar7);
*(u32*)(thread + 0x468) = *(u32*)(msg + 0x114);      /* size */
*(int*)(thread + 0x44c) = clientVA - serverVA;       /* VA delta */
*(u32*)(thread + 0x460) = size >> 1;                 /* split point */
```

Facts for the reimplementation:

- shared object name: **`/dev/shmem/binder_%lld`** (ClockCycles), immediately
  unlinked â†’ anonymous.
- size comes from the client's CFG struct at **+0x114**; the client VA is
  returned at **+0x110**.
- `mmap_peer(coid, â€¦)` maps the *same* memory into the client's address space â€”
  this is the QNX trick that replaces a Linux `mmap` on `/dev/binder`.
- the driver keeps `client_va - server_va` as the pointer delta and treats
  buffers as offsets into this region (consistent with session 52).

## 5. Client side â€” `ioctl_binder()` (libbionic @0x1f228, 496 B)

DECOMPILED (WRITE_READ path):

```c
local_b0 = 0x106;                       /* _IO_DEVCTL message type */
local_ac = dcmd;                        /* 0xC0186201 */
local_c8 = bwr.write_size;  local_c4 = bwr.write_consumed;
local_c0 = bwr.write_buffer; local_bc = bwr.read_size;
local_b8 = bwr.read_consumed; local_b4 = bwr.read_buffer;
...
puVar10 = offsets + round_up(write_size);
for (puVar5 = flat_objects; puVar5 < puVar10; ...) {
    uVar3  = puVar5[7];                 /* object offset */
    puVar5[9]  = uVar7;                 /* rewrite: buffer offset  */
    puVar5[10] = uVar7 + uVar3;         /* rewrite: offsets offset */
    uVar7 += uVar3 + puVar5[8];
}
MsgSendv_r(fd, &msg, nparts, &reply, 2);
```

â‡’ RIM's client rewritten pointer fields into **offsets inside one devctl
message** before sending; the server (`resmgr_msgread`) copies them out. This is
the exact mechanism session 52 inferred from the server side â€” now proven on the
client side too.

`FUN_00013fd8` shows the fd/handle path: `ConnectServerInfo` + `ConnectAttach` +
`MsgKeyData(...)` with message type `0x115`, i.e. file descriptors are passed as
QNX connection IDs (`_IO_CONNECT`-style), then converted to Android fds.

## 6. What an A11 replacement resmgr must implement

1. **Attach `/dev/binder`** from the player context (uid 1000 / `android_player`
   gid), mode `0660`, group = player gid.
2. **Gate clients** by `iofunc_client_info_ext` exactly as `isAndroidClient`.
3. **Protocol 7** for `BINDER_VERSION`, and the four dcmds:
   `0xC0046209` VERSION, `0xC0186201` WRITE_READ (24-byte bwr),
   `0xC108620C` CFG (transaction memory), `0xC03C620B` TXN (60-byte info).
4. **Transaction memory**: `shm_open("/dev/shmem/binder_%lld")` â†’ `shm_unlink`
   â†’ `shm_ctl(size)` â†’ `mmap64` (server) + **`mmap_peer`** (client) â†’ return the
   client VA at cfg+0x110; keep the VA delta and size/2 split.
5. **Message-offset semantics**: treat `bwr.write_buffer/read_buffer` and every
   `flat_binder_object` pointer as offsets into the single devctl message; use
   `resmgr_msgread`/`resmgr_msgwrite` accordingly.
6. **Command words**: RIM's encoding (`BC_TRANSACTION 0x80286300`, etc.), or
   speak AOSP's natively if we ship our own client libbinder.
7. **Abilities**: call `procmgr_ability()` at startup
   (`retainBinderSystemCapabilities`) or the attach/peer-map will be denied.

## 7. Graphics glue (decompiled)

The Screen bridge is three small libraries; together they are what a modern
A11 gralloc/HWC must replace or wrap.

| library | functions | QNX API used |
|---|---|---|
| `libgralloc_screen.so` | 4 (`gralloc_alloc_screen_buffer`, `gralloc_free_screen_buffer`, `gralloc_register_screen_buffer`, `gralloc_from_native_usage`) | `screen_create_context`, `screen_create_window`, `screen_create_window_buffers`, `screen_get_buffer_property_*`, `screen_get_window_property_*`, `screen_set_window_property_iv` |
| `libhwcwindow.so` | 17 (`getHWCWindow`, `find_l`, `nextWindow_l`, `prepare`, `commit`, `screenWindowCreated/Destroyed`) | `screen_flush_context`, `screen_get_window_property_cv/pv`, `screen_set_window_property_iv` |
| `libframebuffer_screen.so` | 6 (`fb_create_main_window_and_show_splash`, `mapFrameBufferLocked`, `fb_lock`, `fb_get_context`) | `screen_create_session_type`, `screen_create_window_group/type`, `screen_create_window_buffers`, `screen_get_display_property_*`, `screen_post_window`, `screen_set_session_property_*` |

Usage translation is a 50-byte bit-mask function (decompiled verbatim):

```c
uint gralloc_from_native_usage(int native) {
    uint out = native & 2;
    if (native << 29 < 0) out |= 0x20;        /* bit 31 */
    if (native & 0x38)     out |= 0x100;
    if (native << 24 < 0)  out |= 0x100;
    if (native << 23 < 0)  out |= 0x60000;
    if (native << 21 < 0)  out |= 0x20000000;
    return out;
}
```

â‡’ For A11: a gralloc4/HWC2 implementation can sit on the same Screen API; the
mapping is small and fully recovered. `libframebuffer_screen` shows the
framebuffer target is a **Screen window** created inside a Screen session and
posted with `screen_post_window` â€” that is what SurfaceFlinger's primary display
must become.

## 8. HAL surface (decompiled, complete)

All 17 targets finished; the C is in `recon/decompiled/` (2.32 MB).

| binary | functions | QNX API it drives |
|---|---|---|
| `hw/camera.default.so` | **857** | `camera_open/close`, `camera_config_*`, `camera_enable_viewfinder_event` (libcamapi) |
| `hw/bluetooth.default.so` | 332 | libbtapi + PPS |
| `hw/gralloc.Adreno.so` | 30 | libgralloc_screen -> Screen buffers |
| `hw/audio_policy.default.so` | 21 | libaudio_manager |
| `hw/audio.primary.default.so` | 15 | libasound (`snd_pcm_*`, `snd_mixer_*`) |
| `hw/gps.default.so` | 10 | liblocation_manager + PPS |
| `hw/hwcomposer.default.so` | 7 | libhwcwindow |
| `hw/sensors.default.so` | 4 | PPS |
| `hw/power.default.so` | 4 | none (thin) |
| `system/bin/android_resmgr` | 75 | QNX resmgr + /proc emulation |
| `system/bin/app_process` | 28 | ART/zygote boot |
| `system/lib/libbionic.so` | 293 | bionic->QNX shim, ioctl_binder, uid/gid maps |
| `system/bin/binder` | 45 | the binder driver (sections 1-6) |
| `libgralloc_screen`/`libhwcwindow`/`libframebuffer_screen` | 14/32/23 | Screen bridge (section 7) |
| `system/bin/servicemanager` | 38 | binder service registry |

The HALs are thin adapters: a few hundred lines of glue over one QNX library,
with the Android HAL entry points at the top.

## 9. What this changes for the A11 port

- Binder is no longer a black box: attach path, client gate, dcmd handling,
  shared memory with mmap_peer, and the message-offset protocol are known on
  both sides.
- Graphics bottoms out in screen_* calls; gralloc_from_native_usage is 50 bytes.
- HALs are small (camera is the only large one at 857 functions).
- What remains is engineering: ART on QNX pthreads, SurfaceFlinger over Screen,
  HAL bridges.
