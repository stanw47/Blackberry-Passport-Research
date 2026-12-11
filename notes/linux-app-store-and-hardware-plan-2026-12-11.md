# Linux app store, drawer icons, compatibility, hardware — plan

Date: 2026-12-11. Status: active direction. A11 is paused and kept in GitHub;
the phone is A11-free; the stock 4.3 player remains untouched.

## Product requirements

1. A Linux **App Store** appears in the BB10 app drawer.
2. Downloading/installing a Linux app installs it into the **Store**, which is
   the only Linux card in the BB10 app drawer. The player itself is a silent
   system `.bar`, not a drawer icon. Apps launch inside the Store/player card
   and update easily.
3. Support non-Alpine sources/apps as well as Alpine packages.
4. Later: expand the app catalog; reverse engineer networking/other hardware
   for Kali-class tools where possible.
5. When finished, publish a **GitHub installer** for everyone.

## Architecture

```text
BB10 app drawer
  └─ Linux Store (the only visible Linux card)
        │  app ID + Store window group (PPS or local socket)
        ▼
Linux Player (silent system .bar, no drawer icon; like the stock 4.3 player)
  ├─ joins the Store's Screen group/card and owns the Linux window/input
  ├─ starts/stops TinyEMU + Alpine
  ├─ maps /dev/shmem/linuxfb
  └─ launches the requested Linux app inside the VM
```

### Drawer model and updates

- The **Store is the only visible Linux card** in the BB10 app drawer.
- The **player is a silent system `.bar`**, installed like the stock 4.3
  player: no drawer icon, started by the Store or a boot service, and it
  joins the Store's Screen group/card. It does not create its own card.
- Launching an app from the Store hands the Store card to the player: the
  player renders the Linux app in that card and routes input; Back returns
  to the Store UI.
- App **updates happen inside the Linux VM** (package manager). There are no
  per-app launcher BARs to rebuild; the Store just updates the package and
  refreshes its list/icon. App data persists on a separate data image.
- Uninstalling removes the package and its Store entry; data can be kept or
  removed separately.
- Optional later extension: if each Linux app ever needs its own drawer
  icon, that can be a generated BB10 launcher BAR; it is not the current
  requirement.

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
- **P1:** silent Linux player `.bar` + Store card + Alpine install/update.
  Gate: open Store -> install an app -> launch it in the Store card -> Back ->
  update it -> data preserved.
- **P2:** portable bundles + Debian riscv64 compat rootfs; non-Alpine apps.
  Gate: install one riscv64 `.deb`/portable app, drawer icon, launch.
- **P3:** hardware research: network bridge, PCAP, USB/BT/modem gates,
  Kali tool compatibility.
- **P4:** public GitHub installer/release; clean-device test, update,
  uninstall.

## Immediate next step

P0 is unchanged: rebuild the Alpine image cleanly, package the player as a
normal BB10 app/card, and wire input. The store/drawer/updater work starts
after that gate.
