# Session 93 - Reflash recovery and A11 artifact inventory

## Why the phone is being reflashed

The A11 runtime experiments ended with the phone in a degraded state:

- `__root` root channel stopped working; AutoRoot v4 root no longer applied.
- Cellular data failed and BB10 reported the SIM as from an unknown source.
- The custom BB10 card needs the 4.3 player/display layer for screen buffers;
  stopping that layer broke the card and the Android/power integration.
- Panel brightness does not change and the screen timeout stays at 0 even with
  A11 not running.  This is independent of A11 and looks like the BB10
  power/backlight service or panel hardware.

A reflash is the clean recovery.  The A11 work is preserved on the host.

## Host artifacts (safe across the reflash)

Repository: `C:\Users\Stanley Williamson\Desktop\Blackberry-Passport-Research`

Git commits for this work:

```text
7befe46 a11: working app handoff, numeric-uid boot start, idle polling reduction
50ace8a a11: detach boot start, lock runtime, disable stop loop
d901e88 a11: default app runtime, touch forwarding, installer and boot switch
```

Main tree: `tools/a11-player/art` (~6.5 GB total).

Important host directories:

```text
tools/a11-player/art/out/jars          ~2.0 GB  framework/services/boot jars
tools/a11-player/art/out/androidlibs   ~44 MB   A11 Android libraries
tools/a11-player/art/out/servlibs      ~45 MB   service libraries
tools/a11-player/art/out/stubs         ~5 MB    QNX stubs
tools/a11-player/art/out/syslib        ~2.5 MB
tools/a11-player/art/out/libs          ~15 MB
tools/a11-player/art/out/apps          ~14 MB
tools/a11-player/art/out/mapprobe_a11  MapProbe APK/source
tools/a11-player/art/out/a11home       A11 Home APK
tools/a11-player/art/out/root_backup.tar  exact staged A11 root tree (see below)
```

Source/scripts preserved in the repo:

```text
a11compat.c                 QNX/bionic shim
a11artprobe.c               ART/zygote probe, bridge server, display sender,
                            input server, MotionEvent shim
A11Bridge.java              attach/bind/directLaunch/display/input bridge
a11dispd.c                  headless frame transport (4470 sources, 4471 clients)
a11shell.c                  custom navigator shell, card/frame/input client
run_zygote.sh               A11 boot classpath/environment
build.ps1                   native build (liba11compat.so + a11artprobe)
build_bridge.ps1            A11Bridge dex/jar build
install_apk.ps1             host APK staging installer
a11_boot.sh                 runtime start with lock/pid checks
a11boot_start.sh            AutoRoot v4 boot addon
a11_incoming.sh             drag/drop APK staging watcher
a11_restore_43.sh           restore stock shell / disable A11
a11_restore_shell.c         recovery shim that execs navigatorshell.real
```

Notes with the detailed bring-up:

```text
notes/session91-a11-app-child-and-memory-wall.md
notes/session92-a11-default-runtime-and-touch.md
notes/session75-autoroot-v4-kexec-replan.md
notes/session76-gate0-and-capability.md
```

## Device-only backup

The staged A11 system root is `/accounts/devuser/a11art/root` (~335 MB).
It was tarred on-device to:

```text
/accounts/devuser/a11art/root_backup.tar   (350,853,120 bytes)
```

and pulled to the host as:

```text
tools/a11-player/art/out/root_backup.tar
```

SHA-256: F747FE1DD74195DED45CB5711F994A39D552C56F7AF9EA7B4A8F8FD801356FD2

Top-level device files worth re-pulling after a reflash (most are rebuilt from
source or present on the host): `a11artprobe`, `a11dispd`, `a11shell`,
`faketest.jar`, `run_zygote.sh`, `a11_boot.sh`, `a11boot_start.sh`,
`a11_restore_43.sh`, `a11_incoming.sh`, `MapProbe.apk`, `root/app/index.txt`.

The stock `navigatorshell.real` backup lives only in the shell app directory
on the phone.  A reflash restores the stock shell anyway; it is not needed for
the rebuild.

## Reflash / restore sequence

1. Flash the stock BB10/4.3 OS with the known-good autoloader/restore path used
   before this work.  Verify the phone boots to BB10, SIM/cellular is normal,
   and the panel brightness/screen timeout behave.  If brightness still fails
   on a clean stock image, treat it as a hardware/backlight fault.
2. Reapply AutoRoot v4 using `session75-autoroot-v4-kexec-replan.md` and the
   existing autoloader/addon artifacts.  Confirm:
   - `/var/addons/<name>/init/start.sh` runs as root at boot.
   - The `/base/bin/__root` channel works.
   - Dev Mode + `Connect.jar` enrolls a fresh key; keep the Java process alive.
3. Confirm SIM/cellular and root before starting A11 again.  Root loss may
   re-trigger a carrier/unknown-SIM state; do not start A11 until the stock
   telephony/root path is stable.
4. Restore the A11 tree from `out/root_backup.tar` or rebuild from source.
   Use the 6.5 GB host `out` artifacts for jars/libs.

## A11 rebuild/start quick reference

Native and bridge:

```powershell
powershell -File tools/a11-player/art/build.ps1
powershell -File tools/a11-player/art/build_bridge.ps1
```

Shell (BB NDK qcc):

```sh
qcc -V gcc_ntoarmv7le -O2 -o a11shell a11shell.c -lscreen -lsocket
```

Start (as devuser / UID 100):

```sh
cd /accounts/devuser/a11art
export A11_NO_LOCAL_SCREEN=1
(A11_HEADLESS=1 ./a11dispd > a11dispd.log 2>&1 &)
sleep 2
(A11_REG_ASSETS=1 sh run_zygote.sh zygote > zy_boot.txt 2>&1 &)
```

Boot addon (verified working form):

```sh
on -d -u 100 /bin/sh /accounts/devuser/a11art/a11_boot.sh
```

`-u devuser` fails in the btool boot context with
`Password and Shadow files on different devices`; numeric UID 100 works.

Display/input protocol:

```text
4470  frame sources: header {0x41313144,w,h,len} + ARGB
4471  display clients: same framing
4462  input: "T <x> <y> <action>\n"
```

Launch handoff:

```text
BB10 icon -> ANDROID_URI -> custom navigatorshell
shell waits for first A11 frame -> writes /dev/shmem/a11_launch_uri
Home app child watcher -> parses APK -> directLaunch(ActivityInfo)
target activity -> display sender -> a11dispd -> shell card
```

## Hard-won constraints

- **Do not stop the 4.3 player/display layer.**  The BB10 navigator needs it to
  allocate the card window buffers.  With it stopped, the custom shell logs up
  to `usage rc=0` and never reaches `screen_create_window_buffers`; the card
  closes.  A11 can replace app execution while the 4.3 player/display remains.
- **Do not kill the 4.3 system_server/zygote/telephony/root path casually.**
  It broke cellular data, the SIM state, and AutoRoot.  A11 startup must not
  kill 4.3.
- **Never raw-write QNX PPS control objects with `echo`.**  Writes to
  `/pps/services/.../control` block the caller and can hang the device.  Use a
  proper PPS client or the BB10 UI.
- Use numeric UID `100` for `on -u`; `devuser` lookup fails in the boot
  context.
- The first shell card opened before A11 Home may disconnect; open it after
  A11 is up, or close/re-tap.
- Target apps currently run inside the Home app child, not separate processes.
- Newly staged APKs do not automatically get BB10 icons.
- Brightness/screen-timeout failure is independent of A11 and likely hardware.

## Next after recovery

1. Restore stock BB10/4.3, root, SIM/cellular, and confirm the panel.
2. Re-stage A11 and verify the MapProbe handoff from a cold boot with the
   numeric-UID addon.
3. Replace the BB10 card/player/display integration so the custom shell can
   allocate buffers without the 4.3 player.  That is the remaining piece for a
   complete 4.3 runtime replacement.
4. Add separate-process app spawning and BB10 icon registration for staged
   APKs.
