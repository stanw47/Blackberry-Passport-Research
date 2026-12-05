# Session 75 — AutoRoot v4 replan: v4 as the persistent trigger for the QNX→Linux handoff

Date: 2026-10-25. Device: retail Passport **BLACKBERRY-E538**, BB10 **10.3.3.3216**
(`/base/etc/os.version`), MSM8974AA. Root: **AutoRoot v4** (DL-library hijack +
C `btool`; install log dated 2026-10-23 / re-run 2026-10-25). Follows session 59/60
(ring0 + kexec) and supersedes the v2 `pathtrust`/`switchzone` ritual as the
persistence layer.

Goal (unchanged): boot **LineageOS 18.1 / Android 11 (Linux kernel)** on the retail
Passport with the **signed RIMBOOT/QNX boot chain untouched** — no `boot0`/`boot1`
write, no CMD6/WP, no desolder — by handing off from QNX userland at the end of the
BB10 boot. v4 supplies what v2 lacked: a **deterministic, reboot-persistent,
root boot hook**.

---

## 0. TL;DR

- **v4 is a better trigger, not a bootloader exploit.** It gives root in BB10
  userland at every boot; the handoff still happens via the session-59 ring0
  primitive + kexec trampoline.
- **New finding: `btool` v4 runs `/var/addons/<name>/init/start.sh` in the
  background as root at boot** (strings: `/var/addons`, `Processing addon at`,
  `Found startup script: %s. Launching in background...`). This is the clean
  persistence/trigger point — no need to touch AppWorld internals or `switchzone`.
- **The session-59/60 kernel addresses are still valid on the v4 device.**
  Re-derived offline from the live `procnto` dump (md5 `4f467a6b…`, 696,320 B):
  - dispatch `ldr pc,[r2,ip,lsl #2]` = `0xE792F10C` @ `0xfe1aab5c`
  - call table `0xfe211378` (106 entries, all in code)
  - slot **#105** (`__KER_POWER_SPARE4`) → `0xfe1e057c`
  - RW data segment `0xfe208000`–`0xfe21b870`
- **Connection procedure is re-established** (see §2): Dev Mode →
  `blackberry-connect` (public key must have **no trailing comment**) →
  `devuser@169.254.0.1` SSH → root by piping a script to `/base/bin/__root`.
- **Storage decision:** Android rootfs goes on **microSD** (29 GB free). BB10
  boots every time, so Android must **coexist** with it; never overwrite BB10's
  user-area partitions.
- **Dual-boot policy:** default boot = BB10 (hidden); the addon checks a flag
  (`/var/rootdata/boot.android`) and only then runs the handoff. Crash/reboot →
  BB10 again.

---

## 1. What v4 changes vs the v2 root

| area | v2 | v4 |
|---|---|---|
| persistence | `btool` shell script re-run via launcher/`switchzone`; reboot before root breaks it | AppWorld DL hijack (`native/lib/libslog2.so.1`) → C `btool` at every boot; survives reboot |
| root helpers | `__root`, `pathtrust` patch | `use.root` → `__root` + `u_root`; `use.sshd` → root sshd; `use.berrycore` optional |
| SSH | Dev Mode + `blackberry-connect`, `devuser` only | same plus `/var/etc/ssh/authorized_keys2` + `sshd_config` (`AllowUsers=root`, `PermitRootLogin=yes`) |
| tooling | shell `btool`, `launcher_patcher`, `mod_nvram` | C `btool`: pathtrust patcher, launcher patcher, **procnto patch**, NVRAM backup, addon runner |
| boot hooks | launcher chain | **`/var/addons/<name>/init/start.sh` launched as root in background** |
| delivery | pre-rooted autoloader | `bb10mt batch` system patch installer (`data/{perms,links,patch,trusted}`, `init/start.sh`) |

Hard rule from the v4 release notes: **do not remove `sys.appworld`** — it is the
DL-hijack anchor and therefore the boot trigger.

The v4 install (verified on device):
- `/var/rootdata/use.root`, `/var/rootdata/use.sshd` present.
- `/base/bin/__root` and `/base/bin/u_root` are setuid (4488 B).
- `/var/rootdata/install.sh` completed successfully (`/tmp/root_install.log`).
- old `/accounts/devuser/*` tools are gone (reflash/user-area reset) — re-push
  everything.

---

## 2. Verified connection procedure (2026-10-25)

Prereqs: **Development Mode ON** (Settings → Security and Privacy → Development
Mode), USB connected, device password (prior notes: `61482501`).

```powershell
# 1) fresh key; strip the trailing comment or blackberry-connect fails
ssh-keygen -t rsa -b 4096 -N "" -C bb_key -f "$env:TEMP\opencode\bb\bb_key7"
$p = (Get-Content "$env:TEMP\opencode\bb\bb_key7.pub" -Raw).Trim() -split '\s+'
"$($p[0]) $($p[1])" | Set-Content -NoNewline "$env:TEMP\opencode\bb\bb_key7.clean.pub"

# 2) enroll the key (BB NDK Connect.jar; Java 21 works)
java -jar "C:\Users\Stanley Williamson\Desktop\Apps for BB10\.sdk\bbndk\host_10_3_1_12\win32\x86\usr\lib\Connect.jar" `
  169.254.0.1 -password 61482501 -sshPublicKey "$env:TEMP\opencode\bb\bb_key7.clean.pub"

# 3) SSH (BB10 sshd is old: force ssh-rsa / hmac-sha1 / group14-sha1)
ssh -o HostKeyAlgorithms=+ssh-rsa -o PubkeyAcceptedAlgorithms=+ssh-rsa `
    -o MACs=+hmac-sha1 -o KexAlgorithms=+diffie-hellman-group14-sha1 `
    -o UserKnownHostsFile=NUL -i "$env:TEMP\opencode\bb\bb_key7" devuser@169.254.0.1

# 4) root: pipe a ksh script to __root (TRAILING NEWLINE REQUIRED)
Get-Content -Raw script.sh | ssh <same opts> devuser@169.254.0.1 /base/bin/__root
```

Notes / gotchas:
- `id` does not exist on this QNX userland (`sh: id: cannot execute`); use `uname`,
  `ls`, `/proc`, and file ownership to prove context.
- `blackberry-connect` error **"Invalid contents after ssh key"** = the `.pub`
  comment was not stripped.
- The published `https://bb10.root.sx/downloads/id_rsa4x` is **404**; enroll your
  own key via `blackberry-connect` instead.
- We also appended our key to `/var/etc/ssh/authorized_keys2` (root-owned, `/etc/ssh`
  → `/var/etc/ssh`), but **root SSH still returns `Permission denied`** on this
  build. Use `__root` as the root channel; do not rely on root login.
- `bbx.py` / `bbssh.py` in `tools/session73-prototype/bb10-live/` still point at
  the old key path; update `KEY` and keep the legacy-algorithm shim.

Root channel proof (this session): a multi-line ksh script piped to `__root`
created `/var/rootdata/root_marker` as `root:nto`; `cp` into `/var/etc/ssh/`
succeeded.

---

## 3. Ground truth on the v4 device

| item | value |
|---|---|
| `uname -a` | `QNX BLACKBERRY-E538 8.0.0 2018/02/21-10:54:19EST MSM8974AA_ES1.1_PVS14SB1_WINDERMEREEMEA_Rev:05 armle` |
| OS build | `10.3.3.3216` (`/base/etc/os.version`) |
| kernel file | `/proc/boot/procnto-smp-instr`, 696,320 B, md5 **4f467a6bd7a17de5bd0dc9d7b9a63325** |
| ELF segments | code `0xfe173000`–`0xfe207ac8`; data `0xfe208000`–`0xfe21b870` |
| dispatch | `0xE792F10C` @ `0xfe1aab5c` (`ldr pc,[r2,ip,lsl #2]`) |
| call table | `0xfe211378`, 106 entries, all in code |
| slot #105 | `0xfe1e057c` (matches session 60) |
| `/proc/1/as` | root-only; readable/writable as root (btool uses the same primitive) |
| addons | `/var/addons` does not exist yet; `btool` scans it if present |
| SD card | `/dev/emmc/sd0` 29 G, 29 G free, mounted under `/accounts/1000/removable/sdcard` |
| internal user area | `/dev/emmc/user0` 28 G, 25 G free |
| old tools | `/accounts/devuser` contains only `.ssh` — rebuild/re-push |

The kernel md5 differs from the session-36 dump (`af654bcb…`), but the **ELF
layout and all session-59/60 targets are byte-identical**, so the ring0 recipe
stands. Always re-check slot #105 before firing.

---

## 4. New plan

### Phase 0 — Rebuild the host/device toolchain (no device changes)

1. Recreate `asrw`, `asdump`, `memphys`, `phase1full` (sources were not committed;
   only session notes survived). Build with the **BB NDK qcc** path: the earlier
   `EINVAL` on `mmap_device_memory` was a stub-libc symbol-resolution bug, and the
   qcc-built binary with `procmgr_ability(ADN_ROOT…, MEM_PHYS)` maps phys and
   executes (`session60` §3c).
2. Update `bbx.py`/`bbssh.py` for the new key + legacy algorithms; add a
   `ROOT ` prefix that pipes a script file to `/base/bin/__root`.
3. Gate: read 8 bytes at `0xfe208000` via `/proc/1/as` as root.

### Phase 1 — Validate the v4 addon boot hook (benign, reversible)

1. As root, create:
   ```
   /var/addons/kexecboot/init/start.sh   (0755)
   ```
   Script: append `date` + `uname -a` to `/var/rootdata/kexecboot.log`, then exit.
   Keep it fast and background-safe (btool sends stdout to `/dev/null`).
2. **User reboot** (reboots are user-performed on this unit).
3. Gate: a fresh log line exists and BB10 still boots normally / root notification
   appears. If not, the addon scanner is not reached in this build — fall back to
   the AppWorld `libslog2.so.1` hook or a `use.root`-trusted wrapper.

Do **not** enable `use.berrycore`, do not remove AppWorld, and do not run the
system patch installer yet.

### Phase 2 — Re-prove ring0 under v4 (reversible)

1. Save slot #105 (`0xfe21151c`) and the target cell `0xfe218000`.
2. Point slot #105 at a payload in our own `.text` (payload: write `0x0BADF00D`
   to `0xfe218000`, return).
3. `mov r12,#105; svc #0x51`; verify the cell; restore the pointer.
4. Gate: device alive, pointer restored, cell written.

### Phase 3 — Physical map + trampoline dry run

1. qcc tool: `mmap_device_memory(MAP_PHYS)` for an identity-mapped, `PROT_EXEC`
   page; confirm exec from it.
2. Trampoline v0 (no return): `cpsid if` → cache flush → `SCTLR.M=0` → branch to
   a harmless reset stub. Expected outcome: the unit reboots into BB10.
3. Gate: clean reboot, BB10 intact. This proves the no-return path before any
   Linux image is involved.

### Phase 4 — Linux handoff

1. Load targets (already on `F:\FLASH-AFTER-REPAIR\`):
   - LOS 18.1 `boot.img` kernel `Image` → phys `0x8000` (size `0x517F88`)
   - ramdisk → phys `0x1000000`
   - `qcom,msm8974-oslo` QCDT; tags `0x100`
   - safe high physical placement; **never clobber QNX page tables** at
     `0x01412000` / `0x00e1c000`
2. Set `/chosen/bootargs` (`androidboot.hardware=qcom`, `selinux=permissive`,
   `buildvariant=userdebug`, dm-verity off for bring-up).
3. `r0=0 r1=0 r2=DTB`, branch to `0x8000`.
4. Gate: Linux banner / initramfs shell. If there is no usable UART, use the LOS
   ramdisk framebuffer console or adb-over-USB.

### Phase 5 — Android rootfs on microSD (coexistence)

Since BB10 boots first on every power-on, Android cannot own the BB10 user-area
partitions. Use the 29 GB SD card:

- preferred: one FAT32 partition for BB10 + one **ext4** partition for Android
  (`system`/`vendor`/`data`), or
- image files (`system.img`, `userdata.img`) on the SD, loop-mounted by the Linux
  initramfs.

Do **not** write `system`/`userdata` into the eMMC user area — that destroys the
BB10 install the handoff depends on. Gate: launcher + touch/display; then radio,
Wi-Fi, audio.

### Phase 6 — Dual-boot policy / packaging

- `start.sh` checks `/var/rootdata/boot.android`:
  - absent → log and exit (BB10 boots normally, nothing visible);
  - present → quiesce and run the handoff.
- Provide a simple trigger (root shell command, launcher app, or a key combo
  checked early) to create/remove the flag.
- Optional delivery: package the addon with the v4 system package spec
  (`data/`, `init/`, `perms`, `links`, `patch`, `trusted`) via `bb10mt` once the
  installer is out of active development.

---

## 5. Why this lane (and not the boot-area unlock)

- No `boot0`/`boot1`, no CMD6, no WP, no desolder, no signed-image gamble.
- Every step is reversible; a failed handoff reboots into BB10.
- v4's addon hook is deterministic and survives ordinary reboots, unlike v2's
  launcher/`switchzone` timing.
- It matches the "hide it, then boot Android at the end" model: BB10 is the
  bootloader/fallback; Android is a userland-triggered handoff.

Costs / limits: QNX still runs for a few seconds each boot; there is no cold
Android boot, fastboot, or Android recovery; the kernel/DTB/hardware state is
inherited from a running QNX, so hand off as early as the addon allows.

---

## 6. Risks / hard rules

1. **Address drift:** re-verify `0xfe1aab5c`/`0xfe211378`/slot #105 from the live
   `procnto` before every ring0 attempt. Only RW data writes; save originals.
2. **`__root` inbox:** ksh on stdin, needs a trailing newline; keep scripts
   idempotent. Never overwrite `authorized_keys2` without preserving the existing
   `lc@t560` line.
3. **Addon safety:** a bad `start.sh` runs as root at every boot. Log to a file,
   guard with a marker, test benign first.
4. **AppWorld:** do not remove/disable it — it carries the DL-hijack trigger.
5. **Storage:** SD only for Android; never repartition/overwrite BB10's eMMC user
   area or the boot area.
6. **Reboots are user-performed** (session 28 rule). A failed handoff is a reboot,
   not a brick; autoloader recovery remains the last resort.

---

## 7. Immediate next actions

1. Rebuild `asrw`/`memphys` with qcc; update `bbx.py` for the new key; push to
   `/accounts/devuser`.
2. Create the benign `/var/addons/kexecboot/init/start.sh`; **user reboot**;
   confirm the log line.
3. Re-run the ring0 proof (slot #105) and restore.
4. qcc identity-map + exec test; trampoline v0 (reboot-only).
5. Extract the LOS kernel/ramdisk/DTB from
   `F:\FLASH-AFTER-REPAIR\lineage-18.1-20250101-UNOFFICIAL-wseries.zip`; decide
   the SD partition layout.

---

## 8. Artifacts (local, not committed)

- `%TEMP%\opencode\bb\bb_key7` (+ `.pub`, `.clean.pub`) — session key.
- `%TEMP%\opencode\bb\procnto-v4.bin` — live kernel dump, md5 `4f467a6b…`.
- `%TEMP%\opencode\bb\autoroot_v4\` — extracted v4 package (btool, patch.txt,
  patchdata, bb10mt, loaders.dat).
- `F:\FLASH-AFTER-REPAIR\` — LOS 18.1 zip + `recovery.img`.
- Device: `/var/rootdata/procnto.bin` (root-readable copy), root marker files.

---

## 8b. Session results (2026-10-25) — ring0 re-proven on v4

- Connection re-established: Dev Mode → `blackberry-connect` (comment-stripped
  key) → `devuser` SSH → root via `/base/bin/__root` (ksh on stdin, LF endings).
- Benign addon installed: `/var/addons/kexecboot/init/start.sh` (root, 0755);
  boot-hook test still needs a reboot.
- **BB10 exec gate (important):** a newly uploaded ELF on `/accounts/devuser`
  returns `EPERM` on exec even as root, and `/proc/boot/pathtrust !<path>` does
  not change that live. The working bootstrap is to **overwrite an already
  trusted inode** (`/accounts/devuser/extcsd_probe`, from the session-29 work)
  with the new binary; that executes immediately. Build with the **session-29
  recipe** (arm-none-eabi + stub libc + minimal `_start`, soft-float ABI,
  `PT_INTERP=/usr/lib/ldqnx.so.2`). The BB NDK `qcc` path produces hard-float
  binaries that are refused even after patching `e_flags`; do not use it.
- `/proc/1/as` read/write as root confirmed on v4:
  - `0xfe208000`: `00 … 10 05 1e fe` (call table data)
  - slot105 `0xfe21151c`: `7c 05 1e fe` = `0xfe1e057c`
  - cell `0xfe218000`: `0`
- **RING0 OK:** `phase1` armed slot105 → payload `0x10fc5de4` (ARM, bit0=0),
  `svc #0x51` ran it in supervisor mode, cell became `0x0badf00d`, slot
  restored to `0xfe1e057c`, device alive.
- Tools: `tools/session75-v4-kexec/` (`asrw_min.c`, `phase1_min.c`,
  `stub_min.s`, `start_min.S`, `build_proven.ps1`, `deploy.ps1`,
  `run-root.ps1`, `start.sh`).

### Phase 1 result — the v4 addon hook works

After a reboot (2026-10-25 ~09:30), `/var/rootdata/kexecboot.log` contains:

```
--- addon start ---
... /bin/date: cannot execute ...        (use /bin/date is not present; harmless)
QNX BLACKBERRY-E538 8.0.0 ... armle
no handoff flag; leaving BB10 running
--- addon end ---
```

and `/tmp/root_install.log` starts at 09:29:43 — `btool` ran at boot and executed
`/var/addons/kexecboot/init/start.sh` as root. This is the persistent trigger the
project needs; no `switchzone`, no AppWorld interaction.

### Phase 3 result — identity map + MMU toggle

- `procmgr_ability(... AID_MEM_PHYS ...)` returns 16 (errno 0) but works.
- `mmap64(MAP_PHYS|MAP_ANON|MAP_BELOW16M)` + `mem_offset64()` gives a free page at
  phys `0xe3c000`; `mmap64(... MAP_FIXED, off=phys)` returns **VA == PA** and
  `PROT_EXEC` works (`call(id) = 42`, alias test `0xcafebabe`).
- First MMU toggle attempt **reset the device**: the trampoline used
  `0xEE070F54` for ISB. That is *not* the ARMv7 ISB encoding. Correct word is
  **`0xF57FF06F`** (`isb sy`, verified with arm-none-eabi-as).
- After fixing ISB (and using `0xE1A00000` NOPs), `phase3` returns cleanly:
  `cell = 0x22222222`, `slot105 = 0xfe1e057c`, device alive. MMU off/on from an
  identity page is proven.
- Trust is **per boot**: after a reboot `pathtrust !<path>` must be applied again
  (or the addon must ship a `trusted` file). `pathtrust` after the final file
  write works; trusting a stale inode does not.

### Linux payload analysis (`boot.img`, 2026-10-25)

`F:\FLASH-AFTER-REPAIR\lineage-18.1-20250101-UNOFFICIAL-wseries\boot.img`
(7,471,104 B):

| item | value |
|---|---|
| kernel | **zImage**, 5,341,064 B, load `0x8000`, header magic `0x016f2818`, size `0x517f88` |
| ramdisk | gzip, 869,998 B, load `0x1000000` |
| QCDT | file offset `0x5ed000`, size `0x132800` |
| DTB @ QCDT+`0x99800` | "MSM 8974 OSLO 1.1" — board-id `8d/8e/8f002c0a`, `f5b242c3`, `fc7033c3` (subtype `0x10001`) |
| DTB @ QCDT+`0xcc800` | "MSM 8974 OSLO 2.5" — `8d002c0a`/`f5b242c3`/`fc7033c3` (subtype `0x20005`) |
| DTB @ QCDT+`0xff800` | "MSM 8974 OSLO 6.1" — `8d002c0a`/`f5b242c3`/`fc7033c3` (subtype `0x60001`) |

All three: `qcom,msm-id = 0xd9, 0x10000`, compatible `qcom,msm8974-oslo`.
`/chosen` is **empty** in every DTB — we must add `bootargs` and the
`linux,initrd-start/end` properties before boot. Retail board-id `0x87002c0a`
is not in the lists (closest is `0x8d002c0a`); the retail name is Windermere
(`MSM8974AA_ES1.1`), so start with the **OSLO 1.1** tree and treat the other two
as fallbacks.

Next: FDT patcher (bootargs + initrd), then a `handoff` tool that allocates the
zImage/ramdisk/DTB at safe high physical addresses, and a no-return ring0
trampoline (`cpsid if`, cache flush, MMU off, `r0=0 r1=0 r2=DTB`, branch to the
zImage).

---

## 9. Related sessions

- `session57` — RIMBOOT verification (userspace handoff analysis).
- `session58` — `/proc/1/as` kernel R/W.
- `session59` — kexec plan, ring0 proof.
- `session60` — phys map + identity exec (blocker cleared), LOS targets.
- `session28` — retail re-root / reboot rules.
- `session36` — Android-on-QNX alternative (fallback if the handoff stalls).
