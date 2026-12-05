# Stock player / launcher deep analysis

Scope:
- `/apps/sys.android.gYABgKAOw1czN6neiAT72SGO.ns` (the 4.3 player app)
- `/base/sbin/launcher` (635,532 B) and `/base/usr/sbin/bslauncher` (43,756 B)
- the QNX services/objects the player touches: PPS, /dev, Screen, input,
  /data, authman, installer, pathtrust, AutoRoot.

Artifacts:
- `analysis/stock-player/bin/`: launcher and bslauncher dumps.
- `analysis/stock-player/stock/`: extracted stock player binaries, scripts,
  init.cfg, descriptor, MANIFEST/RDK/AUTHOR files.
- `analysis/stock-player/stock-hashes.txt`: SHA-256 of extracted files.
- `analysis/stock-player/symbols/`: readelf symbols/dynamic tables and strings
  for launcher, bslauncher, android_launcher, init, app_process, binder,
  lowmemorykiller, libbinder, libhwcwindow, libframebuffer_screen,
  libandroidloader.

Method:
1. Static: file inventory, hashes, symbols, strings, xrefs; Ghidra headless
   decompilation for the stripped launcher/player functions.
2. Dynamic after root restore: slog2 buffers, PPS snapshots, /proc fds and
   mappings, pathtrust checks, Screen/input traces, installer/authman logs.

The launcher is stripped except for `.dynsym` (960 entries, imported crypto
and a few exported `hu_*` helpers). The verification functions are located by
xrefs to their log strings, then decompiled.
