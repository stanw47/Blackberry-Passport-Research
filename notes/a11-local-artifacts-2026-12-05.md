# Local-only artifacts (2026-12-05)

This note records what was intentionally **not** committed to the public repo and
why. The working tree contained about **8.3 GB of untracked research output**;
GitHub rejects individual files over 100 MB, so the generated build tree stays
local.

## Excluded from git

| Path | Size | Contents |
|---|---:|---|
| `tools/a11-player/art/out/` | 8,140.7 MB / 7,744 files | A11 build outputs, container trees, framework/APK/JAR variants, dex dumps, process/log captures |
| `tools/stock-player-root-bootstrap/qconn-node/node_modules/` | 1.5 MB / 3,818 files | Node dependency for the qconn helpers |
| `$tmp/`, `$out/` | 40.4 MB | Scratch dex/lib output from Android experiments |
| `tools/qnx-sdk/` | 41.3 MB / 6,333 files | Nested QNX SDK checkout; kept local as a dependency |

The largest excluded files include:

```
284.8 MB  tools/a11-player/art/out/smdex/p1_classes2.dex.dump.txt
284.8 MB  tools/a11-player/art/out/smdex/services2.dump.txt
272.4 MB  tools/a11-player/art/out/smdex/framework.dump.txt
272.4 MB  tools/a11-player/art/out/fwdex.txt
261.1 MB  tools/a11-player/art/out/smdex/p1_classes.dex.dump.txt
251.6 MB  tools/a11-player/art/out/smdex/classes2.dump.txt
251.6 MB  tools/a11-player/art/out/fwdex2.txt
205.7 MB  tools/a11-player/art/out/zy299.txt
180.8 MB  tools/a11-player/art/out/sys.android.a11.container.signed.bar
163.9 MB  tools/a11-player/art/out/zy345.txt
130.6 MB  tools/a11-player/art/out/smdex/p1_classes.dump.txt
101.2 MB  tools/a11-player/art/out/sys.android.a11.container.lean.bar
```

## Committed A11 binaries

The final small binaries are force-added despite the `art/out/**` ignore rule:

| File | Bytes | SHA-256 |
|---|---:|---|
| `a11init` | 14,392 | `5524bbb6a667b149ebe5d919054469f072128a32cbfa7f4bde206faf89048314` |
| `a11core` | 112,208 | `ca3c7f66d6265e8bd77c04b5594774b3f9499c931e59465a4276d632ea691cf2` |
| `a11artprobe` | 170,580 | `f31896ee44267e3a76d08ee0b19f741689a57ff4ec7e04310475aa20cba31338` |
| `a11dispd` | 20,196 | `a378eb790b6548ccbf920b3ed6551a5b68849677a6616b54b29deab485030894` |
| `a11shell` | 12,676 | `3032f04ac13f51fcca6231c1af047303a8f7870782d4a58841471cdc52b660af` |
| `faketest.jar` (root build) | 13,388 | `96feb35c8cd5294049fb196e559db6bf6d190b295faa11abe48c7ad3db8dcdbc` |
| `a11player_top/faketest.jar` | 64,399 | `067f1d9c5fc4f9bee4b7c275ca4f1b3a1d77060b135394439d67ae8a303d7b6e` |

Small boot/index scripts under `a11player_top/` and `device_stage/` are also
tracked.

## 4.3 player dump

The full Android 4.3 player container is in the repo, split into two parts to
stay under GitHub's 100 MB/file limit:

- `recon/passport-runtime-4.3/passport_player43.tar.part-00` — 94,371,840 B
- `recon/passport-runtime-4.3/passport_player43.tar.part-01` — 75,069,440 B
- `recon/passport-runtime-4.3/player43.manifest.md5` — 1,179 extracted files
- `recon/passport-runtime-4.3/passport_var_android.tar` and
  `passport_appdata_android.tar` — `/var/android` and appdata captures

Reassemble with `cat passport_player43.tar.part-* > passport_player43.tar` (or
`copy /b` on Windows) and extract. The curated analysis tree is
`analysis/stock-player/stock/`; the small chain backup is
`backups/stock_player_chain_20261106/` and its `.tar`. The factory-signed BAR
itself is not in git; it remains on the device at
`/var/android/sys.android.stock.factory.bar` (168,284,731 B).

## Still on the Passport

These were backed up on the device and are not in this commit:

- `/var/android/a11fixed/a11artprobe` — 170,580 B
- `/var/android/a11fixed/a11dispd` — 20,196 B
- `/var/android/a11fixed/faketest.jar` — 65,053 B
- `/var/android/a11fixed/index.txt` — 535 B
- `/var/android/a11fixed/init` — 14,392 B
- `/accounts/devuser/sys.android.a11.signed.bar` — 88,092,338 B
- `/var/android/sys.android.stock.factory.bar` — 168,284,731 B, 1,084/1,084 assets

## Security note

This repository is **public**. Historical notes still contain the prototype
device password. The new convenience scripts now read `BB_DEVICE_PASSWORD` from
the environment instead. Rotate the device password, or make the repository
private before publishing further device access details.
