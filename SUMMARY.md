# Passport — Summary

- **Device:** BlackBerry Passport (SQW100)
- **SoC:** MSM8974AA
- **OS/build:** BB10 / QNX (`QNX BLACKBERRY-603C`, WINDERMEREEMEA)
- **Repo:** https://github.com/stanw47/Blackberry-Passport-Research
- **Visibility:** private
- **Status:** current board (`BLACKBERRY-E538`, BB10 10.3.3.3216) bootable +
  rooted via **AutoRoot v4** (AppWorld DL hijack + C `btool`); old board parked
  (red-blink); Android prototype (`oslo`, AAA787) preserved
- **Headline:** **v4 is the persistent boot trigger for the QNX→Linux handoff.**
  `btool` runs `/var/addons/<name>/init/start.sh` as root at boot; the
  session-59 ring0 targets are byte-identical on the v4 kernel (dispatch
  `0xE792F10C` @ `0xfe1aab5c`, table `0xfe211378`, slot #105 → `0xfe1e057c`).
  New plan: `notes/session75-autoroot-v4-kexec-replan.md`.

## Headlines
- Full BB10 4.3 Android runtime dumped from the Passport (container + var +
  appdata, 1,179-file manifest) — `recon/passport-runtime-4.3/`.
- **A11-on-QNX chain runs on the Passport.** Root cause of the long pre-init
  hang: NEEDED link order (`libc.so.3` must come before `libc.so`). See
  `notes/session39`.
- **BB10 binder driver interface discovered** in RIM's `libbionic.so`
  (`ioctl_binder`) — request numbers + ProcessState ctor sequence; note the
  32-bit (RIM 4.3) vs 64-bit (A11) wire-format gap. See `notes/session40`.
- MSM8974AA = exact `imggen` target → viable no-desolder Android/unlock path.
- `passport_stage3` RPM→PBL debug mode (`BOOT_PARTITION_SELECT=0x5D1`).
- MMC boot-WP gate decoded; `ext` is per-open-node.
- Install-seal (`F9 40`) contract explains the red-blink vs `cap.exe`.

## Blockers
- Binder: A11 libbinder ↔ BB10 `/dev/binder` needs RIM's `ioctl_binder`
  translation + 32↔64-bit wire translation, or a different transport.
- Old board non-bootable (red-blink); needs live CMD6 / RAM-loader write / ISP.
- boot-partition WP power-on (temporary) — re-applied each boot.

## Last updated
2026-10-25
