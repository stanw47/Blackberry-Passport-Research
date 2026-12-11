# Linux app store, drawer icons, compatibility, hardware — plan

Date: 2026-12-11. Status: active direction. A11 is paused and kept in GitHub;
the phone is A11-free; the stock 4.3 player remains untouched.

## Product requirements

1. A Linux **App Store** appears in the BB10 app drawer.
2. The VM starts **clean: no Linux apps pre-installed**. The Store downloads
   an app, installs it on demand, and creates a **BB10 drawer icon** for it.
   Tapping that icon opens the app like a BB10/Android app. The player itself
   is a silent system `.bar`, not a drawer icon. Apps update easily.
3. Support non-Alpine sources/apps as well as Alpine packages.
4. Later: expand the app catalog; reverse engineer networking/other hardware
   for Kali-class tools where possible.
5. When finished, publish a **GitHub installer** for everyone.

## Architecture

```text
BB10 app drawer
  ├─ Linux Store (catalog/installer card)
  └─ one launcher card per installed Linux app (generated BB10 .bar)
        │  app ID + launch request (9P request file or PPS)
        ▼
Linux Player (silent system .bar, no drawer icon; like the stock 4.3 player)
  ├─ starts/stops TinyEMU + Alpine (one VM, clean base)
  ├─ maps /dev/shmem/linuxfb
  ├─ launches the requested Linux app inside the VM
  └─ forwards the launcher card's touch/keyboard input to the VM
```

### Drawer model and updates

- The VM is **clean**: the Store, player, Xorg and runtime only. No Linux
  apps are pre-installed.
- The **Store** is a visible BB10 card. It lists real repository apps, downloads
  packages on demand, installs them into the VM, and reports progress.
- Every installed app gets a **generated BB10 launcher `.bar`**: unique app ID,
  name, icon and entry point. This is what puts the app in the BB10 drawer.
- The **player is a silent system `.bar`**, installed like the stock 4.3
  player: no drawer icon. It owns the VM, framebuffer and input, and is
  started by the Store or a boot service.
- Tapping a launcher card asks the player to launch that app; the card renders
  the VM framebuffer and forwards touch/keyboard input. Back returns to BB10.
- App **updates happen inside the VM** (package manager). The launcher BAR
  stays installed; only name/icon changes regenerate it. App data persists on
  the app disk.
- Uninstalling removes the package, its Store entry and its launcher BAR; data
  can be kept or removed separately.

### Status 2026-12-12 (proven)

- Store catalog: 51 real Alpine apps / 569 staged packages; real metadata.
- Silent player `.bar` **1.0.0.6** + 2 GB app disk; `/dev/vdb` mounts at
  `/usr`; Xorg/Tk Store UI live; the OS image is runtime-only. Store
  **1.0.0.8** and launchers **1.0.0.6** are installed.
- **Black-screen root cause fixed:** TWM was grabbing the X server while
  managing the first app window after the Store withdrew and never released
  it. The guest now runs **no window manager**; the Store Tk maps itself at
  `680x640+20+20` and withdraws/deiconifies on `store.cmd`.
- **Verified frames** (`/dev/shmem/linuxfb`): Store `63.5%`, app-only xeyes
  `1.41%` (two eyes), after `show-store` `63.7%`. The app card shows only the
  app; the Store is gone while it runs.
- **Control path:** cards append to `guest.cmd`; the player translates to the
  VM serial console (`launch`, `show-store`, `tap`, `key`, `scroll`, `raw`).
  `app.launch` + `app-launch.sh` starts one app at a time; `input-once.sh`
  wraps every X call in `timeout 5`, so a wedged app cannot block the shell.
- **Startup:** the APK DB is read once (was re-read for every row) and the
  Store maps before the catalog scan; cold UI ready is ~11s (was ~40s).
  Store/app cards draw a Tux splash until the guest framebuffer has content.
- Boot: watcher added to the 4.3 root addon; player runs as root from
  `/var/rootdata/linuxplayer` after `pathtrust "!..."`. The guest `/start.sh`
  now starts only Xorg, the log watchdog and the Store Tk.
- Not yet: physical drawer-card/touch test, live download-on-demand,
  uninstall/update cleanup, phone reboot test, native Store card, non-Alpine
  backends, app-disk budget, xcalc core-font slowness.

### BB10 BAR contract (from the stock player)

The stock 4.3 player manifest is the template:

```xml
<action system="true">_sys_use_consumer_push,run_native,permanent,hidden</action>
```

- **Silent Linux player `.bar`:** `system="true"` plus
  `run_native,permanent,hidden`; no drawer icon, no initial window. It is
  installed/started like the stock player, not shown as a card.
- **Store `.bar`:** a normal `run_native` app with an icon/name; the catalog
  and installer card.
- **Per-app launcher `.bar`:** a normal `run_native` app with a unique app ID,
  name and icon. Its entry point asks the player to launch the app, then
  displays the VM framebuffer in its card. It is generated when the Store
  installs the app and removed when the app is uninstalled.
- Install through the installer PPS path (`/pps/system/installer/upd/current/`)
  like the Term49/stock-root install scripts, or the root/`btool` unsigned
  path for development. The public installer will handle both.
- The Store/launcher owns the application window group/card; the player
  renders into it and routes input. The player itself has no card.

### Package backends

The store must be multi-backend, with architecture filtering:

1. **Alpine native** (`apk`, riscv64) — lean, fast, the first backend.
2. **Portable app bundles** — a tar/zip containing a riscv64 binary plus
   vendored libraries, installed under `/opt/apps/<id>` with a generated
   launcher. This covers apps not packaged by Alpine.
3. **Debian riscv64 compatibility rootfs** (later) — a second minimal
   Debian riscv64 userland on a data image, used for glibc `.deb` apps and
   Kali packages where riscv64 builds exist. Chroot/namespace isolation;
   not the default runtime.
4. **Explicitly not first-class:** Flatpak, Snap and arbitrary AppImages.
   They assume systemd/portals/FUSE/glibc and are too heavy for this VM.
   Extracting a riscv64 AppImage into the Debian compat root may be possible
   later.

**Hard limit:** the guest is riscv64. x86_64 and ARM-only binaries cannot run
without a different emulator/runtime, which is not planned. "Non-Alpine"
means riscv64-compatible packages, portable bundles, Debian riscv64, or
source builds — not arbitrary Linux downloads.

### Persistence and updates

- Read-only or snapshot rootfs + a separate writable data image, so package
  updates do not wipe app data.
- Store metadata: app ID, version, backend, architecture, dependencies,
  icon, entry point, data paths.
- Update check = compare installed version to repo metadata; one-tap
  "Update all"; rollback to the previous package if the new one fails.

## Hardware / Kali research track

The VM sees only TinyEMU's virtual hardware. The real Wi-Fi, Bluetooth, USB,
modem and GPS are owned by QNX/BB10.

- **Networking (realistic):** TinyEMU virtio-net via a QNX host bridge. Fix
  the current SLIRP/QNX socket issue so the guest has outbound TCP/UDP and
  DNS. This enables most network/userland Kali tools.
- **Packet capture:** capture the guest's virtual interface; optionally a
  QNX-side capture helper can stream real-interface PCAP into the guest.
- **Wi-Fi monitor mode/injection (hard gate):** the internal Broadcom radio
  is driven by BB10/QNX firmware. The guest has no direct driver/firmware
  access, and TinyEMU has no PCI/USB passthrough. This is a research project
  with a real chance of "not supported"; do not promise it.
- **USB host / external Wi-Fi / SDR:** needs USB passthrough from QNX into
  the VM; TinyEMU does not provide it today. Research gate.
- **Bluetooth / modem / GPS:** QNX-owned; separate passthrough research.
- **Kali:** many userland/CLI tools can run in a Debian riscv64 compat root;
  tools requiring raw Wi-Fi, USB or modem access remain hardware-gated.

## GitHub installer (final phase)

A safe, reversible PC installer released on GitHub:

- Detects Passport + BB10 build; verifies hashes.
- Uses the existing root chain (AutoRoot/`btool`), fresh SSH key /
  Connect.jar; no boot-chain or eMMC changes.
- Installs: Linux Player app, App Store, launcher helper, Alpine image,
  package repo, generated wrappers.
- Supports update and uninstall/rollback; leaves the stock 4.3 player intact.
- Documentation, support matrix, checksums, known limitations, and the
  hardware-research status.
- A11 is not part of the installer.

## Phases and gates

- **P0 (now):** clean Alpine image, normal BB10 Linux Player app/card,
  input bridge. Gate: install `xcalc`, launch it, close it, reopen.
- **P1:** clean VM + Store download/install + silent player `.bar` + generated
  per-app launcher `.bar`. Gate: open Store -> download/install an app -> its
  drawer icon appears -> tap it -> app opens -> Back -> update it -> data
  preserved -> uninstall removes the icon.
- **P2:** portable bundles + Debian riscv64 compat rootfs; non-Alpine apps.
  Gate: install one riscv64 `.deb`/portable app, drawer icon, launch.
- **P3:** hardware research: network bridge, PCAP, USB/BT/modem gates,
  Kali tool compatibility.
- **P4:** public GitHub installer/release; clean-device test, update,
  uninstall.

## Immediate next step

The P0/P1 rendering path is proven: clean Alpine image, silent player, real
Store, generated drawer launchers, app-only xeyes, Store return, and
timeout-wrapped input. Next: physically launch the Store bag icon and the
xeyes drawer card on the phone to validate the BB10 card/splash/touch, then
wire live download-on-demand and uninstall/update cleanup.
