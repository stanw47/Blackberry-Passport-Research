# Linux player — current focus

A11 is paused and kept in GitHub (see `A11-IN-GITHUB.md`). A11 was removed
from the phone; the stock 4.3 player is untouched. We are now building the
**Linux player** only.

## Goal

A real Linux player on the Passport:

- one Linux VM at a time (TinyEMU + Alpine riscv64), started **clean**;
- **Store card** downloads and installs Linux apps on demand;
- the **player is a silent system `.bar`** (like the stock 4.3 player);
- every installed Linux app gets its own **BB10 drawer icon** and opens like a
  BB10/Android app;
- local/offline APK repository first; online/guest Internet later;
- keep BB10 and the stock 4.3 player intact; no boot-time Linux, no A11.

## Current state

- Real Linux boot: Alpine 3.20.10 riscv64, Xorg fbdev, Tk, **256 MB guest at
  720x720**, scaled 2x by the player to the 1440x1440 card. The guest image's
  `/start.sh` now mounts proc/sysfs, **devpts**, the app disk, and the 9P
  share, then starts Xorg + watchdog + **app-mode** (no Store at boot).
- **Touch works** through the stock-style shell/group/player contract:
  per-app `linuxshell` cards create a Screen window group; the hidden
  `linuxplayer` joins with a high-z `SCREEN_CHILD_WINDOW`, claims the group
  MTOUCH focus, renders the guest framebuffer, and forwards touch/key/scroll.
  This is the A11-free, own-shell version of the stock 4.3
  `navigatorshell`/`sys.android` contract.
- **Installed**: player `1.0.0.9`, Store `1.0.0.13`, xeyes/aircrack launchers
  `1.0.0.11`, xcalc launcher `1.0.0.12`. The Store icon is the shopping-bag
  PNG; Linux Store is on the home screen.
- **App-mode**: Xorg plus exactly one app. Store Tk only for `app=store`;
  CLI entries (`term=1`) open `/usr/bin/xterm -fa "DejaVu Sans Mono" -fs 12
  -geometry 70x36+0+0 -e /bin/sh -c "<cmd>"`; GUI apps are resized to
  720x720 by the named top-level window. No Tk/TWM on app cards.
- **Verified guest frames**:
  - Store Tk at 720x720, full UI, list/scroll/buttons usable;
  - xterm 704x688 with `aircrack-ng --help` output and a working PTY;
  - xeyes fills 720x720;
  - xcalc fills 720x720 with `LC_ALL=C xcalc` (a few Symbol glyphs missing).
- **Fonts/PTY**: the bitmap `misc` font directory is moved outside
  `/usr/share/fonts` (fontconfig otherwise scans it for minutes); the
  DejaVu fontconfig cache is generated once under `/var/cache/fontconfig`.
  `devpts` is mounted at boot. Do not delete the cache.
- **Card test**: launcher `msg::start` with the full app package name opens a
  Store card; forcing the request to `focus=1` makes the player join the
  group, write `app=store` to `app.cmd`, and start the guest Store. While the
  card group was hidden behind the phone's lock screen, the first
  `screen_post_window` returned `-1 errno=25`; a real tap/unlock is still
  needed to verify the visible child and touch. The player now retries the
  last frame about once a second after a failed post, so a static Store should
  paint as soon as the card becomes visible. The phone was on the lock screen
  at 07:35 (injected MTOUCH tap/swipe only woke it).
- **CLI**: aircrack launcher `app.conf` is `cmd=aircrack-ng`, `term=1`; the
  xcalc launcher is `cmd=LC_ALL=C xcalc`, `term=0`.
- **Install/pathtrust**: scripts cannot be executed from the shared area or
  `/var/tmp`; the 4.3-compatible method is `cat script | sh`. `launcherd.sh`
  is now single-instance (`launcherd.pid`); the player reopens `guest.cmd`
  when it is created after boot.
- **Radio**: the internal BCM4339 `wl` active monitor works (`monitor 1`
  keeps `bcm0` associated); QNX `tcpdump` captures 802.11 frames mislabeled
  EN10MB. `tools/linux-player/qnx_mon_pcap.py` converts them to
  `DLT_IEEE802_11`: the sample capture kept 7 802.11 frames, dropped 3
  Ethernet duplicates, normalized 2 Broadcom data frames, and aircrack-ng
  read it as 7 packets / 1 target. `pkteng_start`/`actframe` provide
  injection. Details in `notes/linux-player-radio-2026-12-12.md`.
- Sources/scripts are in `tools/linux-player`; TinyEMU source in
  `tools/linux-player/tinyemu`. Stock 4.3 remains untouched; A11 is not used.

## Next steps

1. **Unlock and tap Linux Store**: verify the player child actually paints the
   720 Store at 1440, then open xeyes/xcalc and the aircrack CLI drawer icon;
   confirm the software cursor and keyboard-trackpad movement.
2. **Capture a real WPA handshake**: `wl monitor 1` + promisc, QNX tcpdump,
   `qnx_mon_pcap.py`, then `aircrack-ng` in the guest terminal; inject
   deauth/test frames with `wl pkteng_start`/`actframe`.
3. **Phone reboot validation** of the 4.3 addon watcher -> Store -> player
   start, and of the new in-image `/start.sh` (devpts/fonts/app-mode).
4. **Native Store card** to replace the Tk UI; live downloads, update/
   uninstall and launcher-BAR cleanup.
5. **Lifecycle/app-disk budget**, clean guest sync/poweroff, and the external
   USB + ARM Linux/QNX hypervisor fallback for full monitor/injection.

## Rules

- Do not press Start Android / the custom service.
- Do not modify the stock 4.3 player.
- Do not commit the local A11 deletions with Linux work; stage Linux paths
  explicitly.
- A11 stays in GitHub for later.
