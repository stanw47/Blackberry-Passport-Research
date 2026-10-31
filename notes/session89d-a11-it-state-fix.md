# Session 89d — the real cause of the null-self crashes: ITSTATE corruption

## Headline

Two of the most persistent ART crashes were caused by a single bug in the
SIGSEGV TLS emulation: the IT-state advance after resuming a faulting
conditional instruction used the wrong bit layout.

Symptoms it produced:

- `Monitor::InflateThinLocked` called with `self == NULL` while the bionic
  TLS self slot actually held a valid `Thread*`.
- `DoCall` crashing with a huge vreg index, after a TLS load returned the
  correct pointer but the following conditional `moveq r0, #0` executed
  anyway and zeroed it.
- Sporadic misbehaviour after any faulting `mrc`-based TLS access inside an
  `it` / `ite` block.

## The bug

`Thread::Current()` in ART 11 is compiled as:

```
ldrb.w r0, [sl]          ; is_started_
cmp    r0, #0
ite    ne
ldrne.w r0, [lr, #0x1c]  ; TLS_SLOT_ART_THREAD_SELF
moveq  r0, #0
```

The `ldrne` faults on QNX (TPIDRURO is 0 or a tiny thread id), so the
handler emulates the load and must advance ITSTATE before resuming at
`pc + 4`.

The old code reconstructed ITSTATE with the two low bits in the wrong
place and then shifted all eight bits:

```c
it = ((spsr >> 10) & 0x3F) | (((spsr >> 25) & 0x3) << 6);
if (it & 7) it = (it << 1) & 0xFF;
else it = 0;
```

Correct layout (ARM ARM / Linux `it_advance`):

- IT[7:2] live in CPSR[15:10]
- IT[1:0] live in CPSR[26:25]
- advance: `it = (it & 0xE0) | ((it << 1) & 0x1F)` when `it & 7`,
  else `it = 0`

Fixed version in `a11artprobe.c`:

```c
unsigned it = (((spsr >> 10) & 0x3F) << 2) | ((spsr >> 25) & 0x3);
if (it & 7)
    it = (it & 0xE0) | ((it << 1) & 0x1F);
else
    it = 0;
spsr = (spsr & ~((0x3F << 10) | (0x3 << 25)))
     | (((it >> 2) & 0x3F) << 10) | ((it & 0x3) << 25);
```

## Result

After the fix the boot runs past PackageManagerService without any
SIGSEGV. The failure is now a clean Java exception:

```
PackageManager: Failed to parse .../framework-res.apk:
    Failed to read manifest from .../framework-res.apk
java.lang.IllegalStateException: Failed to load frameworks package
```

## TLS investigation notes

- `mrc p15, 0, rX, c13, c0, 3` (TPIDRURO) returns 0 on the main thread
  and a tiny thread id on workers.
- `mprotect(0, 0x1000, PROT_NONE)` is refused, so page 0 cannot be revoked
  to force these loads to fault.
- `a11_install_tls` is now idempotent (reuses the block from the pthread
  key) and publishes it at QNX `__tls()->__reserved3` (offset 0x38), which
  is what the `patch_art_tls` stubs expect.
- A blind linear byte scan for `mrc` sites (`patch_art_tls`) rewrites
  3170 sites but also hits literal pools; enabling it broke the first
  interpreted call in the parent (`DoCall+0x280`). It is reverted to
  fixup-only.
- The SIGSEGV path is now only used for genuine faults; with the ITSTATE
  fix it is reliable.

## Diagnostic infrastructure added

- `AssetTest` (in `faketest.jar`) runs inside the zygote child after all
  native registrations and tries
  `new AssetManager()`, `openXmlResourceParser`, `new Resources`, and
  `PackageParser.parsePackage`. It prints full Java stack traces.
- `FakeServiceManager` logs `permissionmgr` add/get calls.
- `A11_ASSETTEST[_ASYNC]` hooks up the test; the async variant waits for
  `ActivityThread.getPermissionManager()` to become non-null.

## Next

1. Get the real cause of "Failed to read manifest" from PMS. The
   standalone `parsePackage` reproduces it only before the permission
   service exists (NPE in `getSplitPermissions`), which is not the PMS
   case: PMS registers `permissionmgr` before scanning.
2. The async `AssetTest` run (A11_ASSETTEST_ASYNC=1) will print the exact
   exception from inside the live system_server process once the tunnel is
   restored.
