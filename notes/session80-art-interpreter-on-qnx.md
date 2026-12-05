# Session 80 — ART reaches the Java interpreter on QNX

Date 2026-10-31 (follows session 79). Device: Passport E538, QNX 8.0,
`/accounts/devuser/a11art`.

## Headline

The A11 `libart.so` now runs **far past JNI_CreateJavaVM's early checks**:
it parses the 42 MB boot classpath, initializes the class linker without a
boot image, and **executes Java bytecode** in the switch/mterp interpreter
(`EnterInterpreterFromInvoke` → `MterpInvokeStatic` → `interpreter::DoCall`).
The remaining crash is a stack-frame accounting bug in my TLS trampolines,
not an ART/QNX incompatibility.

## What was fixed (in order)

### 1. bionic TLS: TPIDRURO → per-thread block (the hard one)

ART reads `Thread::Current()` with:

```
mrc p15, 0, rX, c13, c0, 3    @ TPIDRURO
ldr rX, [rX, #0x1c]           @ TLS_SLOT_ART_THREAD_SELF (7)
```

On QNX:

- `TPIDRURO` is kernel-owned; it reads **0** on the main thread and a small
  **thread id** (1, 2, …) on worker threads.
- Writing it (`mcr ... c13,c0,3`) raises SIGILL — it is read-only at EL0.
- `TPIDRURW` (`c13,c0,2`) *is* user-writable and reads back immediately, but
  **QNX resets it to 0 on the next context switch** (verified with a 1 s
  `sleep`), so it cannot hold a TLS pointer.
- QNX's own `__tls()` does **not** use TPIDRURW; its result differs from a
  block written there, and `pthread_self()` still works. Its struct
  (`sys/storage.h`) has `__reserved3` at offset `0x38` — usable by us.
- Writing `TPIDRURO` from user mode is impossible, so ART's `mrc` has to be
  redirected in code.

Working design (`a11artprobe.c: patch_art_tls`, `a11compat.c`):

1. `a11_install_tls()` mallocs a 128-byte bionic-layout TLS block and stores
   its pointer in `__tls()->__reserved3` (offset 0x38).
2. A private RWX page is mmap'd **within ±16 MB of libart** (currently
   `libart_base + 0x600000`) for helper + stubs.
3. Helper: `push {r4,lr}; ldr r4,=__tls; blx r4; ldr r0,[r0,#0x38]; pop {r4,pc}`.
4. One stub per target register r0–r11:
   `push.w {r0-r12,lr}; mrs ip,apsr; sub sp,#8; str ip,[sp]; bl helper;
    ldr ip,[sp]; msr apsr_nzcvq,ip; add sp,#8; str r0,[sp,#rt*4];
    pop.w {r0-r12,lr}; bx lr`
   — preserves every register except the TLS destination, plus APSR (the
   original `mrc` does not touch flags; clobbering them corrupted ART).
5. Each of the 3,189 `mrc p15,0,rX,c13,c0,3` sites is rewritten to
   `BL stub[rX]` (3,170 patched). 18 sites inside **leaf functions** (no
   calls, LR live) and 1 with r15 are skipped; those fall back to the
   SIGSEGV TLS emulation in `tls_fixup()`.

Confirmed on device: `tls=… s7=<valid Thread*>` in the fault dump.

### 2. Missing bionic surface found by the WS1MISS reporter

`resolver_dbg.c` (in `shim_dbg/`) now records the slot index in
`ws1_last_idx` from the resolver trampoline and prints `WS1MISS <name>` at
`__ws1_unimplemented`. This turned the silent spins into named symbols:

- `syscall` (281 = socket!) → dispatcher in `a11_syscall`
- `__strlcpy_chk`, `__strlcat_chk`
- `pthread_getattr_np` (QNX has no equivalent)
- `android_fdsan_*`
- `__fread_chk`, `__umask_chk`
- `SetSpecialSignalHandlerFn` (libsigchain looks it up via `dlsym`)

Implemented in `a11compat.c`:

- bionic `pthread_attr_t` (24 bytes) family + `pthread_getattr_np` using the
  `{stack}` rows of `/proc/self/mappings`; translating `pthread_create`.
- fdsan tag helpers.
- bionic `stat/lstat/fstat` (mode at 16, not QNX's 44; bionic stat is 104
  bytes), `mmap/mmap64/mprotect` prot/flag translation, `sysconf(40)=4096`,
  `prctl`, `madvise`, `sigaction` (QNX↔bionic struct + signal-number map),
  `access`, `posix_memalign`/`aligned_alloc` on QNX `memalign`.
- `libsigchain.so` replaced by an ABI-compatible no-op stub
  (`libsigchain_stub.c`) because the real one cannot find the runtime hook
  through QNX's `dlsym(RTLD_DEFAULT)`.

### 3. Runtime files

- `/accounts/devuser/a11art/root/etc/public.libraries.txt`:
  **must not be empty**. `base::Split("", ":")` yields one empty library
  name and ART aborts with `Error preloading public library : …`. It now
  contains `libm.so` (a loadable entry) for bring-up.
- `sanitizer.libraries.txt`, `vndkcorevariant.libraries.txt` staged.
- JNI libraries `libicu_jni.so`, `libjavacore.so` + closure staged and
  relocation-fixed: `libandroidio`, `libcrypto`, `libexpat`, `libicui18n`,
  `libicuuc`, `libnativehelper` (4.2 MB tar, `out/fixed_extra`).

### 4. ART patches needed to proceed

- `Runtime::Abort` → `a11_runtime_abort` prints `ART-FATAL: <msg>`.
- `FaultManager::Init` → return 1 (its self-test re-enters on QNX signals).
- `ScopedThreadStateChange::ScopedThreadChangeDestructorCheck` → `bx lr`.
- `Runtime::SetSentinel`: with no image, ART tries `InitFromBootImage` first
  and then falls back, so the sentinel CHECK fires. `patch_sentinel_check`
  turns the `cbnz` into a nop; `patch_skip_init_from_image` makes
  `ClassLinker::InitFromBootImage` return false immediately.
- `libnativeloader`'s preload loop is avoided by the non-empty library list.

## Current blocker

**Update (session 81): the 0x98 frame delta is legitimate.** `DoCall`
allocates a dynamic `ShadowFrame` on the stack
(`sub.w r5, sp, r1 ; mov sp, r5` at `libart+0x238878`), so
`r7 - sp = 0x60 + frame_size` is expected. With the real boot image the
measured delta is `0x90`. There is no stub frame leak.

The interpreter crash itself is still open. Session 81 reproduced it with
the *real A11 boot image* loaded (all six components) and captured the
caller state: the failing method is a real image `ArtMethod`
(`dex_method_index=0x1f374`, access flags `0x90008`) and the value used as
a vreg index is an object reference (`0x920071ff`, `0xa00046d5`, …), not
an index. Both the BL trampoline path and the SIGSEGV-fixup-only path
crash the same way, so it is not caused by the TLS trampolines. See
`notes/session81-a11-boot-image-on-qnx.md`.

The original diagnosis follows for the record.

Diagnostics show `r7 - sp = 0x98` inside `DoCall`, while the prologue
(`push {r4-r9,sl,fp,lr}` = 36, `add r7,sp,#12`, `sub sp,#84`) implies
`0x60`. The 0x38 delta equals one stub frame. However, the generated stub
bytes were dumped from the device and decode exactly as intended:

```
e92d5fff f3ef8c00 b082 f8cdc000 bf00 f7ffffd6
f8ddc000 f38c8800 b002 9000 e8bd5fff 4770
push.w {r0-r12,lr}; mrs ip,apsr; sub sp,#8; str ip,[sp]; nop;
bl helper; ldr ip,[sp]; msr apsr_nzcvq,ip; add sp,#8;
str r0,[sp,#0]; pop.w {r0-r12,lr}; bx lr
```

and the BL decodes to the helper at the page base. Stack words at `sp+0x60`
are small integers (`0x22, 2, 2`), more consistent with DoCall's local
argument array than with a leaked stub frame, so the next step is to verify
the exact expected `r7/sp` relationship (dump the saved return address
offset) before changing the trampoline again.

The TLS value itself is correct (`s7` is a valid `Thread*`), and ART has
already executed interpreted Java code.

## Boot image (next after the stub fix)

The full Android 11 boot image set is only **19.5 MB** and is split:

- `/system/apex/com.android.art.release/javalib/arm/`:
  `boot.art`, `boot.oat`, `boot.vdex`, `boot-core-libart.*`,
  `boot-core-icu4j.*`, `boot-okhttp.*`, `boot-bouncycastle.*`,
  `boot-apache-xml.*`
- `/system/framework/arm/`: `boot-framework.*`, `boot-ext.*`,
  `boot-telephony-common.*`, `boot-voip-common.*`, `boot-ims-common.*`,
  `boot-framework-atb-backward-compatibility.*`

`boot.art` embeds absolute `/apex/...` paths. On the device `/apex` does not
exist, and `/system` is a **symlink to the stock 4.3 Android runtime**
(`/apps/sys.android.gYABgKAOw1czN6neiAT72SGO.ns/native/system`) that must not
be touched (the stock player start path depends on it). Hence the image path
needs either a chroot (`/base/bin/__root` is setuid-root, not yet confirmed
usable) or an image-free workaround.

## Reproduce

```
cd /accounts/devuser/a11art
export LD_LIBRARY_PATH=$PWD/shim:$PWD/libs
export ANDROID_ROOT=$PWD/root
export A11_BOOTCLASSPATH=<colon list in README>
./a11artprobe creates     # 10 s sample; prints SAFE sig=… tls=… s7=…
./a11artclean create      # no timer
```

Host reproduce of the device build: `tools/a11-player/art/run_probe.ps1`.

## Files added/changed this session

- `a11artprobe.c`: TLS stub generator + mmap'd trampoline page, TLS fault
  emulation, sentinel/image/skip patches, SEGV diagnostics, A11_EXTRA opts.
- `a11compat.c`: pthread_attr family, getattr_np, fdsan, fortified stdio,
  bionic stat/mmap/sysconf/sigaction/syscall, per-thread TLS install.
- `shim_dbg/` (resolver with `WS1MISS`/`ws1_last_idx`), `libsigchain_stub.c`,
  `run_probe.ps1`, `mon.sh`, `out/fixed_extra/` staged JNI libs.
- `notes/session80-art-interpreter-on-qnx.md` (this file).
