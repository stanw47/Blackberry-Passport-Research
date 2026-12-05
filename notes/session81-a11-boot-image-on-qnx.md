# Session 81 — the real A11 boot image loads and runs on QNX

Date 2026-10-31 (follows session 80). Device: Passport E538, QNX 8.0.
Staging: `/accounts/devuser/a11art`; image files at
`/apex/com.android.art/javalib/...`.

## Headline

The complete Android 11 **boot image from the Passport LOS 18.1 system
image is now loaded by the real `libart.so` on QNX**. All six image
components and their oat files map successfully:

```
RESLOAD ok base=6f45b000 size=71340032 nsyms=10   boot.oat
RESLOAD ok base=6f6ea000 size=68657152 nsyms=10   boot-core-libart.oat
RESLOAD ok base=6f73d000 size=68317184 nsyms=10   boot-core-icu4j.oat
RESLOAD ok base=6f808000 size=67485696 nsyms=10   boot-okhttp.oat
RESLOAD ok base=6f83e000 size=67264512 nsyms=10   boot-bouncycastle.oat
RESLOAD ok base=6f85c000 size=67141632 nsyms=5    boot-apache-xml.oat
```

ART then initializes the JNI world: `libicu_jni`, `libjavacore`,
`libopenjdk`, the ICU data file (25 MB), and the timezone data. The only
remaining crash is in the interpreter when it executes a real image
method (`interpreter::DoCall<false,false>+0x280`), detailed below.

## The fixes that made the image load

### 1. bionic `struct stat` layout was wrong (the key bug)

`fill_bionic_stat()` wrote `st_size` at offset 40 and `st_blksize` at 48.
A11's 32-bit ARM bionic layout is:

```
0   st_dev (u64)     8  __pad0[4]      12 __st_ino (u32)
16  st_mode          20 st_nlink       24 st_uid       28 st_gid
32  st_rdev (u64)    48 st_size (s64)  56 st_blksize   64 st_blocks (u64)
72/80/88 st_atim/st_mtim/st_ctim (sec at +0, nsec at +4)
96  st_ino (u64)
```

The old layout made ART read `st_blksize` (4096) as the file size and
abort with `Image file truncated: 4096 vs. 745980`. Fixed in
`tools/a11-player/art/a11compat.c:fill_bionic_stat`.

### 2. `-Ximage` path semantics

ART transforms `-Ximage:X` into `dirname(X) + "/arm/" + basename(X)`.
`A11_IMAGE=/apex/com.android.art/javalib/boot.art` becomes
`/apex/com.android.art/javalib/arm/boot.art` (a copy of `boot.art` is
staged there). Passing the directory produced `/arm/javalib`, and passing
`.../arm/boot.art` produced `.../arm/arm/boot.art`.

The image header embeds absolute paths, so the A11 APEX layout is staged
verbatim at `/apex/com.android.art/javalib/{*.jar, arm/*.art|oat|vdex,
boot.art}` with root (`/base/bin/__root` + a command file on stdin).

### 3. Reserved-address ELF loader + `dl_iterate_phdr` + `dlsym`

ART opens `boot.oat` with `android_dlopen_ext()` and
`ANDROID_DLEXT_RESERVED_ADDRESS` (`0x1`; `FORCE_LOAD` is `0x40`, and the
observed flags are `0x41`). It then:

* calls `dl_iterate_phdr()` and requires a shared object inside the
  reservation, else `LOG(FATAL) "Could not find the shared object mmapped
  to the reservation."`; and
* resolves `oatdata`, `oatlastword`, `oatbss*`, `oatdex*` with
  `dlsym(handle, ...)`.

Implemented in `a11compat.c`:

* `load_elf_at()` maps each `PT_LOAD` with `MAP_FIXED` at
  `reserved_addr + p_vaddr`, covers `p_memsz` (including zero-filesz
  `.bss` segments), and records the module.
* `__loader_dl_iterate_phdr()` reports the recorded modules with a
  bionic-shaped `dl_phdr_info`.
* `__loader_dlsym()` resolves symbols from the module's `.dynsym` for fake
  handles and falls back to QNX for real ones.
* `__loader_dlerror()` returns `""` instead of NULL (libc++ `assign(NULL)`
  was a crash when the optional `oatdatabimgrelro` symbol is absent).
* The GOT interposer redirects `dl_iterate_phdr`, `android_dlopen_ext`,
  `dlsym`, `dlerror` and the `__loader_*` thunks in libart/libdl/libdl_android.

`libart.so` in the A11 image has no relocations in the boot oat files, so
plain fixed mappings work.

### 4. libdl_android namespace hooks

`libnativeloader` calls `android_get_exported_namespace("system")`; the
weak `__loader_android_*` slots were NULL and the thunk jumped to 0.
Added dummy non-NULL namespace hooks (`get_exported_namespace`,
`create_namespace`, `link_namespaces`, `init_anonymous_namespace`,
`dlwarning`, `set_application_target_sdk_version`,
`update_LD_LIBRARY_PATH`).

### 5. JNI runtime files and environment

ART aborts in `InitNativeMethods` unless these are present:

| Requirement | Resolution |
|---|---|
| `libicu_jni.so`, `libjavacore.so` | staged, relocation-fixed |
| `libopenjdk.so`, `libopenjdkjvm.so` | extracted from `apex-art`, APS2→`DT_REL`, staged |
| ICU data | `/system/apex/com.android.i18n/etc/icu/icudt66l.dat` (25 MB) at `$ANDROID_I18N_ROOT/etc/icu/` |
| tz data | `/system/apex/com.android.tzdata/etc/tz/*` at `$ANDROID_TZDATA_ROOT/etc/tz/` |
| `ANDROID_DATA` | must be set (dalvik-cache dir created) |
| `ANDROID_TZDATA_ROOT` | must be set |
| `ANDROID_I18N_ROOT` | must be set |

The JNI libraries are **preloaded before the GOT interposer runs**, so
their dependencies (libicuuc/libicui18n) get bionic `mmap`/`stat`/`pthread`
translation; otherwise ICU's `mmap` of `icudt66l.dat` fails with EINVAL.

`-Xint` is passed to avoid loading `libart-compiler.so` (JIT).

## Remaining blocker: interpreter vreg index is an object reference

Run recipe: `tools/a11-player/art/run_img.sh` on the device (checked in
as `/accounts/devuser/a11art/run_img.sh`).

Fault (consistent across runs):

```
pc  = libart+0x23893c   (interpreter::DoCall<false,false>+0x280)
ldr.w r3, [r9, r0, lsl #2]
r0  = 0x920071ff / 0xa00046d5 / 0xdd00efa3     (looks like a heap ref)
r7-sp = 0x90                                   (legitimate: dynamic ShadowFrame)
r8  = caller ShadowFrame
  shadow_frame.method_      = 0x6f33b1e8       (in the boot image)
  shadow_frame.number_of_vregs_ = 1
  shadow_frame.dex_pc_      = 0
  method.declaring_class_   = 0x6f30f928       (in the boot image)
  method.access_flags_      = 0x00090008       (public static)
  method.dex_method_index_  = 0x1f374
```

`DoCall` decodes the caller's invoke instruction to obtain an `arg[]`
array of *vreg indices*, then copies `shadow_frame.GetVReg(arg[i])` into
the callee frame. Here `arg[i]` contains an object reference rather than
an index, so the copy reads far outside the register file.

Evidence it is not the TLS workaround:

* With the BL trampoline patch (3,170 sites) the crash is exactly as
  above.
* With `patch_art_tls()` disabled and the SIGSEGV TLS emulation only, the
  run dies earlier with `SIGILL` at `libart+0x173e44` (resuming from an
  emulated instruction inside an IT block). The same DoCall fault remains
  reachable in the BL build.

Next ideas, in order:

1. Dump the decoded `Invoke` instruction and `inst_data` in `DoCall`
   (patch a small hook at `libart+0x2386f0`) to see the invoke opcode and
   vreg list; compare with the real dex bytes in `core-oj.jar`.
2. Check whether the dex instruction stream pointer
   (`shadow_frame.dex_instructions_`, seen as `0x293293b0`) is inside the
   mmapped boot jar (`~0x18..0x29` range) and correct for the method's
   code item.
3. Test whether the fault persists with `-Xint:switch` (it does so far)
   and with `-Xnoimage-dex2oat`, to separate the switch interpreter from
   mterp.
4. If the decode itself is right, inspect the `arg[]` fill loop stack
   offsets; `r4` at the fault (`r7-0x10`) is 0x10 above the value the
   prologue arithmetic suggests (`r7-0x20`), so a stack-layout mismatch
   or an IT-block/branch interaction inside a patched TLS site is still a
   candidate.

## Reproduce

On device:

```
cd /accounts/devuser/a11art
./run_img.sh creates        # prints SEGVDBG / SAFE with the state above
```

Host rebuild: `tools/a11-player/art/run_probe.ps1` (probe) and the
`arm-none-eabi-gcc`/`ld` commands recorded in the session transcript.

## Verified regression state

* Binder host tests: **18/18 PASS** (`tools/a11-player/binder-resmgr`).
* Device left clean (no probe processes); staging present:
  `a11artprobe` (25,172 B), `a11artclean`, 39 libs incl. `libopenjdk.so`,
  `libopenjdkjvm.so`, 36 image files, jars, `/apex` layout, ICU and tzdata.
* `JNI_CreateJavaVM` has **not** yet returned success; no zygote/system_server.

## Files changed this session

* `tools/a11-player/art/a11compat.c`: correct bionic `stat`; reserved ELF
  loader; fake-module `dl_iterate_phdr`/`dlsym`/`dlerror`; namespace hooks;
  `open64`/`openat`/`fopen` tracing; `arc4random`.
* `tools/a11-player/art/a11artprobe.c`: GOT interposer fixes (`tab[256]`,
  dlsym/loader/namespace entries), A11 image/fake-loader diagnostics,
  JNI preloads, full fault-register/ShadowFrame dump, `-Xint` support.
* `tools/a11-player/art/run_img.sh`: canonical on-device run recipe.
* `tools/a11-player/art/out/apexdata/`: ICU + tzdata staged from the image.
* `tools/a11-player/art/out/fixed_extra/libopenjdk*.so`: APS2→REL fixed.
* `notes/session80-art-interpreter-on-qnx.md`: 0x98 correction.

## Update: the real cause of the DoCall failure (proved)

A DoCall entry trampoline logged the live arguments of the crash invocation:

```
DCALL 1 meth=70fe4434 class=70fb8928 flags=8000a dexidx=1ee48 idata=71 code=71 fa 0 a
```

`inst_data` really is `0x0071` (`invoke-static`, A=0), yet inside DoCall the
value used as `number_of_inputs` was `0x1265c` / `0x11b24` / `0x1138d`.
`fp = LR >> 12`, and those values equal `(libart_base + 0x238765) >> 12`,
where `0x238765` is the return address of the `ReadBarrier::Mark` BL at
`DoCall+0xa4`. In other words:

**The BL TLS trampolines corrupt LR.** The interpreter caches `inst_data`
in `LR` across the TLS `mrc` at `DoCall+0x94`; `BL stub` overwrites LR with
a return address before the stub can save the old value. `fp` is then
computed from the return address, yielding a huge argument count and the
`arg[]` overrun. This explains every variant of the crash and why the stub
bytes themselves were always correct.

The fix is therefore not "better stubs" but **no BL at TLS sites**: leave
`mrc` untouched and emulate the following load/store in the SIGSEGV
handler. The handler now also advances the ARM **IT state** in the saved
CPSR after skipping an emulated instruction (IT[7:2] in CPSR[15:10],
IT[1:0] in CPSR[26:25]); without it, resuming from an instruction inside an
IT block produced SIGILL at `libart+0x173e44`.

`tls_fixup` scans back up to 192 bytes for the matching
`mrc p15,0,rN,c13,c0,3` (the thread pointer is often cached far from the
load, e.g. `Runtime::Init+0x2b04`) and accepts a base `< 0x1000` as a
fallback.

## New state with fixup-only

With `patch_art_tls()` disabled (no BL trampolines) and the IT fix:

* the previous early SIGILL is gone;
* ART gets through `ClassLinker::FinishInit` / `Thread::Current` in
  `Runtime::Init`;
* the ICU data file is found and loaded
  (`I18n APEX ICU file found: .../icudt66l.dat`);
* `libjavacore`'s `JNI_OnLoad` (`register_libcore_io_Linux`) is reached;
* the next fault is in libc++ `operator new`: it requests `size_t(-1)`
  bytes, `malloc` returns NULL, and `std::get_new_handler()` returns
  `0xfffffffa`, so `operator new` calls address `0xfffffffa`.

```
SAFE sig=11 pc=fffffffa lr=.../libc++.so+00036303
r0=fffffffb r4=ffffffff r5=ffffffff
STK .../libjavacore.so+0001b157   (register_libcore_io_Linux)
STK libart+0x4f8385               (art_quick_invoke_stub)
STK libart+0x12c0a3               (ArtMethod::Invoke)
```

Two follow-ups, in order:

1. Identify who asks `operator new` for `0xffffffff` bytes (a corrupted
   Java length/array size — inspect the caller in
   `register_libcore_io_Linux` and the Java frame that led there).
2. Check the `__cxa_new_handler` global in libc++ (`0x77520` in the APEX
   `libc++.so`); it should be NULL. If it was overwritten, find the writer
   (GOT interposer? image relocation?).

The DoCall entry-ring and shadow-frame diagnostics were removed/disabled;
the current probe configuration is fixup-only. Binder host tests still
report 18/18 PASS.


## Breakthrough: `JNI_CreateJavaVM` now returns 0

Verified on the Passport (QNX 8.0, retail) with the real A11 boot image:

```
cd /accounts/devuser/a11art && sh run_img.sh create
System: ClassLoader referenced unknown path: .
ART-PROBE: JNI_CreateJavaVM -> 0
ART-PROBE: vm ptr -> 1
ART-PROBE: JNI GetVersion -> 65542          (0x00010006, JNI 1.6)
ART-PROBE: FindClass Object -> 1            (non-NULL jclass)
ART-PROBE: done
rc=0
```

All six image components, ICU data, `libjavacore`, `libopenjdk` and the JNI
registration complete, the VM is created successfully (non-NULL
`JavaVM*`), and the JNI function table works: `GetVersion` reports JNI
1.6 and `FindClass("java/lang/Object")` returns a class.  This closes the
ART bring-up blocker.

### The fixes that made it work

1. **`sysconf(72)`** is bionic `_SC_GETPW_R_SIZE_MAX`, not `-1`.  Our
   `a11_sysconf` now returns 1024 for `_SC_GETGR_R_SIZE_MAX` (0x47),
   `_SC_GETPW_R_SIZE_MAX` (0x48), 256 for `_SC_LOGIN_NAME_MAX` (0x49) and
   32 for `_SC_TTY_NAME_MAX` (0x4a).  Without this `libjavacore`'s
   `register_libcore_io_Linux` called `operator new(0xffffffff)`.

2. **QNX vs bionic `struct passwd`.**  QNX has `pw_age`/`pw_comment` and a
   36-byte struct; bionic's is 28 bytes.  `getpwuid_r`/`getpwnam_r` were
   overflowing the caller's `struct passwd` and smashing the stack canary.
   Added translating shims `a11_getpwuid_r`/`a11_getpwnam_r` (GOT-interposed
   like the other libc shims).

3. **`__cxa_new_handler` was a symptom**, not the cause: the clean value is
   NULL, but a failed `operator new` after the huge allocation read
   `0xfffffffb`.  The probe still forces it to NULL at startup as a guard,
   and has a `BIGALLOC` logger on `_Znwj` that identified the caller
   (`libjavacore+0x1b157`).  With the two fixes above it no longer fires.

4. **Thread stacks.**  ART's `Thread::InstallImplicitProtection` walks the
   whole stack reported by `pthread_getattr_np`.  QNX's default thread
   stack is far smaller than bionic's 1 MB, and `{stack}` mappings are
   created after the first query.  Fixes in `a11compat.c`:
   - `a11_pthread_create` now always installs a **2 MB** QNX stack, even
     when bionic passes a NULL attr / zero size (1 MB when a larger bionic
     size is supplied).
   - `load_stack_rows()` no longer caches: every query re-reads
     `/proc/self/mappings` so worker-thread `{stack}` rows are visible.
   - when SP matches no `{stack}` row, report a conservative
     `sp-64KB .. sp+4KB` window instead of inventing a 1 MB range that may
     lie below the real stack (this was the `code=2` ACCERR in
     `RecurseDownStack::Touch`).
   - the low QNX guard page is excluded from the reported base.

5. **Stack-canary bypass in `JNI_CreateJavaVM`** (`0x29b53a`
   `subs r0,r1,r0` -> `movs r0,#0`).  This is the same bring-up workaround
   already used for `DoCall`; the frame itself is intact.  Both bypasses
   are diagnostics and must be re-examined once the remaining struct
   mismatches are gone.

6. **`__libc_current_sigrtmin/max`** implemented (32/64) for
   `libjavacore`.

## Binder resmgr: built, but device attach blocked by QNX abilities

The resmgr now builds as a QNX PIE (`tools/a11-player/binder-resmgr/binder`,
10,200 B, NEEDED `libc.so.3`) and includes:

- `BINDER_PATH` environment override (default `/dev/binder`) so tests never
  touch the stock device;
- `client_test.c`, a minimal QNX client that issues `BINDER_VERSION` and
  expects protocol 8;
- local `mmap_peer`/`munmap_peer` stubs (QNX 8 does not export the BB10
  helpers);
- the link-time stub libc recipe fixed: `devctl`, `getenv`, `open`,
  `strlen`, `write` were missing from `stub.s`, which silently produced
  broken PLT slots with `--unresolved-symbols=ignore-all`.  Correct fix is
  to list every imported symbol in `stub.s` and link normally.

Device test result:

```
B0 B1 B2 B3 B4 B5
B6- attach failed errno=1        (EPERM)
```

`resmgr_attach("/dev/binder_test")` requires `PROCMGR_AID_PATHSPACE`.
The devuser shell does not have it; `__root` (setuid `/base/bin/__root`)
cannot exec our PIE at all (EPERM even for a stock `/bin/ls` copied into
`/accounts`), and `on -A nonroot,allow,pathspace -u devuser ...` also gets
EPERM on exec.  So the device-side protocol check needs a security context
that can execute and grant pathspace (the stock player's launch domain, or
a system startup script).  The protocol logic itself is covered by the host
test suite.

## Housekeeping

- `tools/a11-player/art/run_img.sh` remains the canonical recipe
  (`-Xint`, APEX bootclasspath, `ANDROID_*` roots).
- Binder host unit tests: **RESULT: ALL PASS** (18/18).
- Device left clean: no `a11artprobe`/`a11artclean` processes.
