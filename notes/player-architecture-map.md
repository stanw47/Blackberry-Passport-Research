# BB10 Android Player — architecture map (v0)

Living reference. Sources: the full runtime dump (`recon/passport-runtime-4.3/`,
1,179 files, extracted offline), sessions 37/39/40/42/44/45/46/48/50/52/54/56,
and the live retail Passport.

Status: **v0 = what the binaries prove.** Items marked *(derive)* are not yet
verified from code; items marked *(device)* need a live check.

---

## 0. The correction that changes the plan

**The binder "driver" is not a kernel driver.** `/dev/binder` is served by a
**userspace QNX resource manager**: `system/bin/binder` (the same binary the
runtime starts from `start-android-core.sh`). It is an ordinary process, has
symbols (`binder_devctl@0x4128`, `binder_thread_write@0x2a0c`), and it implements
the device reads with `resmgr_msgread()`.

Consequences:

1. The 32-bit (4.3) ↔ 64-bit (A11) **wire translation layer is optional**.
   It exists because the stock driver speaks 4.3's 24-byte ABI — but the driver
   can be **replaced** by our own resmgr that speaks the A11 ABI natively.
2. Binder "driver" work is **userspace work**: no kernel module, no ring0.
3. The only gate is BB10's ability model: *who may `resmgr_attach("/dev/binder")`*.
   `devuser` cannot (EPERM, session44/45). The **player context** can — the stock
   `binder` process does exactly that.

⇒ Shortest binder path = **run our resmgr inside the `android_player` context**,
not translate two ABIs for the rest of the port.

---

## 1. Container contract

- Location: `/apps/sys.android.gYABgKAOw1czN6neiAT72SGO.ns`
- Mode 777, owner `apps:10011`, on the **data partition** → writable, no reflash,
  fully reversible.
- Layout:

```
META-INF/            MANIFEST.MF (authoritative), *.SF, *.EC, AUTHOR/RDK
native/              init.cfg, blackberry-tablet.xml, default.cfg,
                     autolaunch.cfg, version.txt, icon/splash
  sbin/              adbd (78,796), android_launcher (18,056)
  scripts/           launch/restart/start scripts (see §2)
  images/            boot splash, virtual keys, audio placeholder
  system/            the AOSP 4.3 userland
    bin/ 68   lib/ 181   app/ 129   etc/ 236   framework/ 59
    fonts/ 54  media/ 207  usr/ 40  tts/ 12  xbin/ 2  native/ 6
public/              store-facing assets (icon, splash)
```

- `native/system/build.prop` is a **symlink** → `build.cfg` (the real file).
- Build identity (`build.cfg`): `ro.build.version.sdk=18`, `release=4.3`,
  `id=10.3.3.213`, `incremental=player-2.0.0_dev.eng.SER`, built
  `2016-04-25` by `ec_agent`, `tags=release-keys`, `abi=armeabi-v7a`.

  → **API 18 is the wall.** This is what any "app support" story has to beat.

- `BOOTCLASSPATH` (init.cfg): core, core-junit, bouncycastle, ext, framework,
  telephony-common, voip-common, mms-common, android.policy, services,
  apache-xml.
- Packaging: `.bar` = zip; `META-INF/MANIFEST.MF` is authoritative;
  every non-exempt asset must be listed; device runs the **unsigned installer**
  (`sud.cfg [installer] module=unsigned`). Install = PPS job write to
  `/pps/system/installer/upd/current/job.<name>`.

---

## 2. Lifecycle: from BB10 to a running Android

```
BB10 UI (navigator)
  └─ scripts/launch-android.sh
       └─ PPS /pps/services/launcher/control
            msg::start_system   dat::sys.android.….ns
       └─ sbin/android_launcher            (RIM binary; sets env)
            ├─ forks scripts/restart-android-core-wrapper.sh
            └─ exec /system/bin/init android_core
```

`start-android-core.sh` (runs **inside** the player, in this order):

| # | process | waits for |
|---|---|---|
| 1 | `lowmemorykiller` | `/dev/android/lowmemorykiller` |
| 2 | `android_resmgr` | `/data` |
| 3 | `epolld` | `/dev/android/epoll` |
| 4 | `logd` | `/dev/log/main`, `/dev/log/system` |
| 5 | **`binder`** | **`/dev/binder`** |
| 6 | `shrimp` | (not waited on) |

Then `init android_core` reads `native/init.cfg` (710 lines; AOSP 4.3 `init.rc`
with the kernel/hardware sections commented out) and starts:

| service | command |
|---|---|
| console | `/system/bin/sh` |
| adbd | `native/sbin/adbd` |
| **servicemanager** | `/system/bin/servicemanager` |
| **zygote** | `/system/bin/app_process -Xzygote /system/bin --zygote --start-system-server` |
| drm | `/system/bin/drmserver` |
| media | `/system/bin/mediaserver` |
| bootanim | `/system/bin/bootanimation` |
| installd | `/system/bin/installd` |
| keystore | `/system/bin/keystore /data/misc/keystore` |
| dumpstate / flashlog / dumplog | logging + bugreport |

Note what is **absent**: no `vold`, no `netd`, no `surfaceflinger` service entry —
those are either started elsewhere or provided by the QNX side.

`restart-android-core.sh` is the supervisor: it checks `binder`, `init`,
`lowmemorykiller` via `pidin` and restarts the core if any died.

---

## 3. Native bridge map (what makes Android run on QNX)

`system/lib/hw/` (HAL modules):

```
audio.primary.default   audio_policy.default   bluetooth.default
camera.default          gps.default            keystore.default
local_time.default      power.default          sensors.default
gralloc.Adreno / gralloc.SGX / gralloc.default
hwcomposer.default
```

QNX-side glue in `system/lib/`: `libbionic.so` (the bionic→QNX libc bridge),
`libbinder.so`, `libutils`, `libcutils`, `libgralloc_screen.so`,
`libhwcwindow.so`, `libsurfaceflinger.so`, `libsurfaceflinger_ddmconnection.so`,
`libEGL.so`, `libgui.so`, `libsensorservice.so`, `libcameraservice.so`,
`libkeystore_binder.so`, `libnetutils.so`.

Bridge direction *(derive per module)*: sensors→PPS, camera→`camapi`,
audio→`asound`, graphics→QNX **Screen** (via `libgralloc_screen`/`libhwcwindow`),
bluetooth→QNX, gps→PPS.

---

## 4. Binder — verified facts

**Driver process:** `system/bin/binder` — QNX resmgr on `/dev/binder`
(perms `1000:10011`). Protocol version **7** (session50).

**dcmds** (from RIM `libbinder.so` + `libbionic.so:ioctl_binder`):

| dcmd | arg | meaning |
|---|---|---|
| `0xC0046209` | 4 B | `BINDER_VERSION` |
| `0xC0186201` | 24 B | `BINDER_WRITE_READ` (32-bit `binder_write_read`) |
| `0xC108620C` | cfg | `ProcessState` setup; creates `/dev/shmem/binder_<pid>`, peer-maps into client, writes client VA at `cfg+0x100` (= `mVMStart`); size field at `+0x104` = `0xfe000` |
| `0xC03C620B` | 60 B | "transaction memory" (`binder_qnx_fd`) |

**Message semantics (session52, decoded from `system/bin/binder`):**
one devctl message = `[binder_write_read 24 B][write stream + payloads][read area]`;
`write_buffer`/`read_buffer` and the transaction's `data.ptr.buffer`/`offsets`
are **offsets into that message**. The driver copies them with `resmgr_msgread()`
and validates by size. Sending only 24 bytes makes every offset invalid — that
is why early attempts failed.

**Transaction struct** = AOSP order: `target, cookie, code, flags, pid, euid,
data_size, offsets_size, buffer, offsets` (RIM `IPCThreadState::writeTransactionData`
@0x22cee reads `Parcel` fields +0x18/+0x1c/+0x20/+0x24).

**Command words are RIM-encoded** (direction bits swapped vs AOSP):
`BC_TRANSACTION 0x80286300`, `BR_TRANSACTION 0x40287202` — see
`tools/passport-a11/rim_binder_commands.md`.

**A11 vs 4.3:** A11 libbinder uses the 64-bit ABI (`0xC0306201`, 48-byte bwr,
24-byte flat objects) even in 32-bit processes. Translation layer exists and is
host-tested (`binder_compat.c`, 12 command-word assertions) — **but see §0: it is
only needed if we keep RIM's driver.**

**Known gaps:** `CFG` (`0xC108620C`) and `TXN` (`0xC03C620B`) returned `EINVAL`
with guessed structs (session50) — the exact layouts are recoverable from
`system/bin/binder` (symbols present: `binder_devctl@0x4128`, dispatch
VERSION@0x4ba0, WR@0x4278, CFG@0x4bb2, TXN@0x425a).

---

## 5. Permissions / capabilities

- Capability `android_player`; allow-list is **plaintext** in
  `/etc/authman/sys.res` (`deny *` / `allow sys.android.….ns`), definitions in
  `/etc/authman/sys.acl` (with `inherit_yes`), cap→group map in
  `/etc/system/config/launcher_caps`.
- Grant flow: installer registers → `navigator`/`appassets` resolves metadata
  (needs a **valid package**: `META-INF` + descriptor + catalog entry) →
  `launcher` asks `authman` (`defapp`/`clrapp`/`dyncap`) → `procmgr_ability`.
- Verified blocker (session54): an installed-but-invalid package never gets to
  the capability request (`appassets: package not found`). Fix = valid bar
  (built: `tools/session54-a11probe-app/a11probe.bar`, untested).

---

## 6. App install / launch (inside Android)

- BB10 layer: `.bar` install (above).
- Android layer: packages live in the runtime's `/data` (appdata), installed via
  `PackageManager`/`installd`; `adb install` over the live `adb@5555` is the
  cheapest way to characterise it *(device)*.
- App process: `app_process` via zygote, sandboxed per BB10 app-data dir.
- UI: SurfaceFlinger → QNX Screen window (surface ownership is the paving
  question for a full replacement player) *(derive)*.

---

## 7. Open questions (and how to close them offline)

| # | question | offline method |
|---|---|---|
| 1 | exact `CFG`/`TXN` struct layouts (EINVAL) | RE `system/bin/binder` (symbols) — `objdump` around 0x4ba0/0x4bb2/0x425a |
| 2 | does `resmgr_attach("/dev/binder")` succeed in the player context? | one on-device probe in the player uid (valid bar + `sys.res`) |
| 3 | which abilities the player holds | `sys.acl` `android_player` block (already read) + `procmgr_ability` test |
| 4 | service registry contents | `servicemanager` list on device, or dex/strings offline |
| 5 | telephony/RIL bridge | `rild` + QNX `libqmi`/PPS *(derive)* |
| 6 | SurfaceFlinger ↔ Screen ownership | `libgralloc_screen`/`libhwcwindow` symbols + Screen docs |
| 7 | what `android_resmgr` actually serves | RE `system/bin/android_resmgr` |

---

## 8. Method for the redo (offline-first)

1. **RE the driver**: `system/bin/binder` → exact dcmd structs, resmgr attach
   path, and the three `resmgr_msgread` checks. Output: a header + a host model.
2. **Host model + tests**: implement the driver's semantics in C (x86),
   replicate the session46 translation tests against it. No device needed.
3. **Decide driver strategy** (§0): keep RIM's driver + translate (known cost,
   32-bit ceiling) vs ship our own resmgr (A11-native, needs the player context).
4. **One device gate**: a11probe in the player context, `resmgr_attach` only.
5. Only then integrate: servicemanager → zygote → system_server.

---

## 9. Dependency reality (generated: `recon/player-map/`)

241 ELFs, **all ELFCLASS32**. Generated by `tools/player-map/map_player.py`.

| dependency | needed by | meaning |
|---|---|---|
| `libc.so.3` (QNX libc) | **234/241** | the Android userland is **compiled against QNX libc** |
| `libbionic.so` | 238 | RIM's Android-compat shim |
| `libcpp-ne.so.4` (QNX C++) | 233 | AOSP compiled with QNX's C++ runtime |
| `libslog2.so.1` | 234 | QNX logging |
| `libm.so.2` / `libm_android.so` | 233 / — | split libm |

**40 QNX libraries are referenced but not shipped** in the container (see
`replacement-contract.md` §3), and **989 symbols** have no Android provider —
the true shim/QNX boundary (`undefined-boundary.tsv`).

⇒ The player is **not** a bionic container: it is AOSP 4.3 **recompiled against
QNX**. "Reuse the stock files" only extends to the QNX-side bridge layer.

## 10. HAL bridge table (from `hal-contracts.md`)

| module | QNX service |
|---|---|
| `audio.primary`, `audio_policy` | `libasound.so.2`, `libaudio_manager.so.1` |
| `camera` | `libcamapi.so.1`, `libcsm.so.1`, PPS, `libhwplatform` |
| `gps` | `liblocation_manager.so.1`, PPS |
| `bluetooth` | `libbtapi.so.1`, PPS, `libforensics` |
| `sensors` | PPS |
| `gralloc.Adreno/SGX/default` | `libscreen.so.1`, `libgralloc_screen`, `libimg`, `libhwplatform` |
| `hwcomposer` | `libhwcwindow`, `libframebuffer_screen`, `libEGL` |
| `keystore` | `libkeystore_binder`, `libcrypto` |
| `power`, `local_time` | none |

## 11. App launch path

`scripts/launch-app.sh <pkg>` → PPS write
`msg::invoke` / `dat::android://<pkg>` → `/pps/services/navigator/control`.
The UI shell (`navigator`) then asks `appassets` for metadata (needs a valid
package) and `launcher` starts it via zygote.

## 12. SurfaceFlinger ownership

`init.cfg` line 517: `setprop system_init.startsurfaceflinger 1`, and the
`service surfaceflinger` block (line 613) is **commented out** — so in this
product **system_server starts SurfaceFlinger**, not init. Any replacement player
must preserve that ordering (or start it itself before `system_server`).

## 13. Empirical gates (2026-10-30)

- **Gate 0 PASS** — a valid `.bar` installs (`result::success`, progress 100) and
  **`appassets` resolves it** (session 54's `package not found` is fixed).
  Requirements learned: bar must be world-readable (`/tmp`), job file must be
  `root:upd 664`.
- **Gate 1** — the launcher starts the package (splash, pid assigned), but the
  probe gets **EACCES on `/dev/emmc/*` and `/dev/binder`** and is killed at
  `resmgr_attach` → `android_player` is **not** granted.
- **The wall**: `/base` is mounted **`rcfs` (read-only)**; `/etc/authman/sys.res`
  cannot be edited even as root. AutoRoot v4 patches such files by **mounting a
  small rcfs image over the directory** (e.g. `fs1.rcfs` on `/base/bin`).
- **Consequence**: a *new* namespace would need an rcfs overlay of `sys.res`.
  The stock container's `native/` **is writable**, so the practical port path is
  to **take over the existing player container** (drop our `system/`, `init.cfg`,
  scripts and binder resmgr into it) — which already holds `android_player`.

Details: `notes/session76-gate0-and-capability.md`.

## 14. References

- `recon/passport-runtime-4.3/` — dump + manifest (1,179 files)
- `notes/session37` (dump), `session48` (launch + deploy), `session50` (driver
  validated in player context, protocol 7), `session52` (message offsets),
  `session54` (capability model), `session56` (port ladder)
- `tools/passport-a11/` — probes, `binder_a11.h`, `ioctl_binder.dis`,
  `rim_binder_commands.md`, `rim_libbionic.so`
