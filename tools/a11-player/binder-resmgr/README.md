# A11 binder resmgr (start)

Replacement for BB10's `/dev/binder` that speaks the **Android 11 64-bit binder
ABI** (`BINDER_WRITE_READ = 0xC0306201`), which is what the Passport's LOS 18.1
`libbinder.so` actually issues (verified in session 78).

| file | state |
|---|---|
| `binder_abi.h` | 64-bit ABI: structs, ioctl encoding, BC_/BR_ words, protocol 8 |
| `binder_core.c` | portable command-stream walker; **compiles** (560 B .text) |
| `resmgr_qnx.c` | QNX binding modelled on RIM's decompiled `main`/`binder_devctl` |

## What is implemented

- `BINDER_VERSION` → **8**
- `BINDER_WRITE_READ` framing: 48-byte `binder_write_read` whose buffer fields are
  **offsets into the devctl message** (RIM's semantics)
- command decode for looper commands, refcount ops, `BC_FREE_BUFFER`,
  `BC_TRANSACTION`/`BC_REPLY` (payload parsed; routing is the TODO)
- `CFG` transaction memory: `/dev/shmem/binder_<ClockCycles>` →
  `shm_unlink` → `shm_ctl(size)` → `mmap64` (server) + **`mmap_peer`** (client) →
  return client VA
- client gate and uid/gid drop to 1000, attach `/dev/binder` mode `0660`

## Build

Portable core (proven):

```
arm-none-eabi-gcc -c -marm -mcpu=cortex-a7 -O2 -std=gnu99 -ffreestanding \
  -fno-builtin -I . binder_core.c -o binder_core.o
```

QNX binding needs the QNX 6.6 headers + the session-29 stub-libc recipe
(`stub.s`, `start_min.S`, `PT_INTERP=/usr/lib/ldqnx.so.2`); it is written but not
yet compiled here because the headers are not on this host.

## Next

1. Resolve transaction routing (handle → node → owner thread), then
   servicemanager can start.
2. Add `BC_REQUEST_DEATH_NOTIFICATION` / `BC_CLEAR_DEATH_NOTIFICATION`.
3. Compile the QNX binding and test `VERSION`/`CFG` in the player context.

## Device test status (session 81)

The resmgr builds as a QNX PIE (`binder`, NEEDED `libc.so.3`) and starts
on device, but `resmgr_attach()` fails with `EPERM` because the devuser
shell lacks `PROCMGR_AID_PATHSPACE`.  The `__root` shell cannot exec our
PIE at all (EPERM even for a stock binary copied out of `/bin`), and
`on -A nonroot,allow,pathspace -u devuser ...` also gets EPERM on exec.

`BINDER_PATH` (default `/dev/binder`) lets tests target a non-stock name;
never attach over the stock `/dev/binder`.

`client_test.c` issues `BINDER_VERSION` and expects protocol 8.  The same
protocol is covered by the host suite (`test_binder.c`, 18/18 PASS).

The stub recipe also needed every imported libc symbol in `stub.s`
(`devctl`, `getenv`, `open`, `strlen`, `write` were missing; with
`--unresolved-symbols=ignore-all` that silently produced broken PLT
slots).

