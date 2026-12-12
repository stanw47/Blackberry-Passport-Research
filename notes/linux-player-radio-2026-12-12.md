# Linux player — radio / wireless findings and plan — 2026-12-12

Phone: BLACKBERRY-E538, BB10 10.3.3.3216, MSM8974AA, Passport.
Root: `/base/bin/__root`; SSH key `C:\bb\keys\passport_20261211-074226`.
Stock 4.3 player and Android runtime remain untouched. A11 is not used.

## 1. Stock 4.3 shell/player contract (source of truth)

Extracted stock files live in `analysis/stock-player/stock` (player) and
`analysis/stock-player/stock43` (shell/libs):

- `sys.android.shell/native/navigatorshell` is the visible card. It creates
  the card Screen window/group and talks:
  - `/pps/services/android/control?wait`: `launch`, `group_name`,
    `android_uri`, `windowActive`, `windowInactive`, `cardChildOpened`,
    `cardChildClosed`, `windowClose`, `windowAngle`.
  - `/pps/services/android/status?wait,delta`: player state.
- `libframebuffer_screen.so` creates `pb-android-player-application-window`
  and the `android.framebuffer` child, `screen_create_session_type`, and
  posts the app surface.
- `libandroid_servers.so` joins the shell's group
  (`screen_join_window_group`); `libinput.so` receives input in the player's
  own context.
- The shell owns the card/window group; the player is one app behind it.
  Per-app Windows/Linux icons are shortcuts that start the same player with
  an app URI; the shell card is reused.

The Linux player implements its own shell/player to this same contract:
per-app `linuxshell` cards create the group; hidden `linuxplayer` joins with
a 1440 child framebuffer, claims MTOUCH focus, and forwards input. Stock 4.3
stays untouched.

## 2. Wi-Fi hardware — Broadcom BCM4339

The phone uses a **BCM4339** combo (Bluetooth HCD
`BCM_BCM4339_Windermere.hcd`), not a generic `iw` device.

Live stack:

- `bcm0` STA, `bcm1` second/P2P interface.
- `wpa_supplicant -Dbroadcom -ibcm0`
- `wpa_pps -D libwlandrv_bcm_dhd.so.1 -i bcm0 -j bcm1 ...`
- `wlanmgr`, `dhclient bcm0`, `autoipd`
- Vendor tools: `wl_bcm_dhd`, `wl_server_bcm_dhd`, `wlm_bcm_dhd`,
  `wl_bcm4334`, `wlm_bcm4334`, plus QNX `tcpdump`, `iwconfig`, `iwpriv`,
  `wpa_cli`.

The generic QNX `iwconfig` reports "no wireless extensions"; use the
Broadcom `wl` vendor CLI for monitor/promisc/scan/test-engine work.

## 3. Active monitor mode works

- `wl_bcm_dhd -i bcm0 monitor 1`:
  "enable active monitor mode (interface still operates)".
- `wl_bcm_dhd -i bcm0 monitor_promisc_level +promisc`.
- `bcm0` stays associated and keeps `192.168.28.106` while monitoring.
- `tcpdump -i bcm0 -c 10 -w ...` captured 10 packets (2747 bytes).
- No new `mon` interface appears; frames arrive on `bcm0`.

`wl` also exposes `sta_monitor`, `promisc`, `scan`/`escan`, `channel`,
`chanspec`, `pkteng_start`, `pkteng_stop`, `actframe`, `pkt_filter_*`.

### pcap shape

QNX `tcpdump` labels the monitor pcap **EN10MB (Ethernet)**, but the payload
is a real 802.11 beacon in a Broadcom/QNX monitor encapsulation:

- first packet: SSID `Son Thu Dong4_T2`,
  BSSID `c4:2c:7b:06:6a:3a`, channel 44, normal tagged parameters.
- `tcpdump -y IEEE802_11` is rejected: "not one of the DLTs supported by
  this device".

Therefore the monitor capture is usable but needs a converter:
Broadcom monitor header -> standard `DLT_IEEE802_11`/radiotap pcap before
aircrack-ng can parse it. The 802.11 beacon/EAPOL bytes are present.

### Injection

- `pkteng_start <mac> tx|txwithack ...` starts the packet engine TX/RX test.
- `actframe <Dest Mac> <data> channel <dwell> <BSSID>` sends a vendor action
  frame.
- These are the internal injection path; stock `aireplay-ng` cannot talk to
  the QNX driver directly.

## 4. Cellular — Qualcomm modem via QNX QMI

- `msm0` is up: `10.112.75.156`, point-to-point; `msm1..7` present.
- `modemcond`, `radioctrl`, `qct_rrm`, `net_pps` are running.
- `/pps/services/cellular` exposes: `audio`, `cbs`, `datetime`,
  `engineering`, `pi`, `provision`, `radioctrl`, `sms`, `stk`, `uicc`.
- `/pps/services/cellular/radioctrl` is a directory with `status`,
  `options`, `control_options`, `control_private`, `version`.
- No `qmicli`/`mmcli`; the QNX QMI/PPS stack is the access path. SMS/USSD/
  network scan/band/IMEI are reachable at QMI/AT level; the baseband/firmware
  remains closed.

## 5. Bluetooth

- BCM4339 HCD via `devc-uartdm_hci-winbt`; `io-bluetooth` running.
- `blueman` (manager) and `bluegatt` (BLE GATT) are running.
- Use the QNX Bluetooth stack for BLE/classic discovery/GATT; no VM needed.

## 6. USB / control channel

- `usbmgr`, `io-usb-dcd`, `usb`, `usbid-ctl`, `usb_if_mon` present; the
  `ncm0` USB network gadget is up at `169.254.0.1`.
- The PC sees a USB Ethernet interface at `169.254.0.2`; SSH to
  `169.254.0.1:22` is reachable. This is the safe control channel for
  `bcm0` monitor tests (Wi-Fi SSH can drop while monitoring).
- External USB Wi-Fi/Ethernet/SDR needs either a QNX `devnp` driver or an
  ARM Linux VM with USB passthrough.

## 7. Runtime options

- **QNX-native + Berrycore**: fastest, direct radio/hardware access
  (`wl`, QNX tcpdump, `bluegatt`, `modemcond`, QMI). Best for CLI/Kali.
- **Stock 4.3 Android**: ARM-native app runtime with radio HALs; current.
- **A11 / Android 11**: modern but heavy; not used; paused in GitHub.
- **QNX hypervisor + ARM Linux**: the real Linux performance/passthrough
  path. `hyperm` exists, but the running `procnto-smp-instr` kernel is not
  hypervisor-enabled. Enabling it is a boot-chain/SD-chainload project with
  real risk.
- **RISC-V TinyEMU**: Linux GUI compatibility fallback only; no raw Wi-Fi,
  no USB passthrough, slow.

## 8. Linux player direction (confirmed 2026-12-12)

- Per-app own shell cards; hidden player child/group/MTOUCH; one app at a
  time; stock 4.3 untouched.
- GUI apps: guest at **720/900 scaled 2x** to the 1440 card, fullscreen app
  window; this fixes tiny xcalc/xeyes and cuts the 1440 lag.
- CLI apps: dedicated **`xterm -e <app>`** per app, app title/context only,
  closes with the app; no general shell; no Store fallback.
- New-frame settle: keep the Tux splash until a new framebuffer sequence
  with content arrives after the shell request; no Store/last-app flash or
  black gap.
- Software cursor at the last pointer; touch and the Passport keyboard
  trackpad (`SCREEN_EVENT_POINTER`/`GESTURE`) share the input path.
- App-mode guest: Xorg + one app only; Store Tk only for the Store card;
  no Tk/TWM on app cards; 256 MB; native QNX Store later.
- 1440 native only for the QNX shell/Store/splash; 720/900 for the guest.

## 9. Aircrack plan

1. Capture `bcm0` monitor frames with `wl monitor 1` + promisc and QNX
   `tcpdump`.
2. Convert the Broadcom monitor encapsulation to standard
   `DLT_IEEE802_11`/radiotap pcap.
3. Run `aircrack-ng` on the converted pcap (guest terminal or QNX/Berrycore)
   to test handshake cracking.
4. Use `wl pkteng_start`/`actframe` for deauth/test-frame injection.
5. For full monitor/injection compatibility, use an external USB adapter
   with the ARM Linux VM/QNX hypervisor; the internal BCM4339 path is
   promising but QNX-specific.

### 9.1 Converter implemented and tested — 2026-12-12

`tools/linux-player/qnx_mon_pcap.py` converts the QNX capture:

- QNX labels the file EN10MB, but `wl monitor 1` frames are actually 802.11
  from byte 0 (the beacon FC `80 00` is the first two bytes; QNX tcpdump
  misparses it as an Ethernet header).
- The capture also contains the associated interface's normal Ethernet/IP
  frames (duplicates) and some data frames with an 8-byte Broadcom monitor
  field between the MAC header and the LLC/SNAP header.
- The converter drops the Ethernet duplicates, finds the LLC/SNAP header
  after the MAC header, removes the Broadcom field, and writes link type
  105 (`DLT_IEEE802_11`).

Test on `/accounts/devuser/haret/wifi-mon.pcap` (10 packets, 2747 bytes):

```text
input linktype=1 packets kept=7 dropped=3 rewritten=2
wrote wifi-mon11.pcap (2502 bytes, DLT_IEEE802_11)
```

In the guest, `aircrack-ng -a 2 -b c4:2c:7b:06:6a:3a -w wordlist.txt
/mnt/wifi-mon11.pcap < /dev/null` reports:

```text
Reading packets, please wait...
Opening /mnt/wifi-mon11.pcap
Packets contained no EAPOL data; unable to process this AP.
Read 7 packets.
1 potential targets
Quitting aircrack-ng...
```

So aircrack-ng now parses the internal-radio capture. The sample simply has
no WPA 4-way handshake; the next step is a longer capture during a
association/handshake (or inject a deauth with `wl pkteng_start`/`actframe`
to force one), convert, and crack.

## 10. Current radio limitations

- Internal monitor frames are not standard pcap DLT; converter required.
- `tcpdump` cannot request IEEE802_11 on `bcm0`.
- `aireplay-ng`/aircrack live injection does not understand the QNX `wl`
  driver; use `wl pkteng`/`actframe` or external USB/ARM Linux.
- Cellular baseband/firmware is closed; QMI/PPS only.
- USB OTG host/power and external driver support need hardware testing.
