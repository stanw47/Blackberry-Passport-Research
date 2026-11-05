# Stock shell / 4.3 player contract (reverse engineering)

Status: static analysis of the stock `navigatorshell`, `libhwcwindow`,
`android_launcher`, `android_resmgr`, player XML and factory scripts.
Live PPS tracing is still required for the exact message direction/schema.

## Artifacts

- `notes/private/stock-player/stock_navigatorshell` (42,776 B, ARM PIE)
- `notes/private/stock-player/player_libhwcwindow.so` (13,840 B)
- `notes/private/stock-player/player_android_launcher` (18,056 B)
- `notes/private/stock-player/player_android_resmgr` (39,408 B)
- `notes/private/stock-player/player_libandroidloader.so` (38,936 B)
- `notes/private/stock-player/player_blackberry-tablet.xml`
- `notes/private/stock-player/scripts/*.sh`

`navigatorshell` retains local symbols, which makes the lifecycle
reconstructable. `libhwcwindow.so` retains exported C++ method symbols.

## 1. App-card launch contract

BB10 app catalogue entries are `qnx/android` cards. Example:

```text
com.amazon.mShop.android.andrBBCxSkTFXlWLsUUBuXB2ukQ
  type: qnx/android
  entry: android://com.amazon.mShop.android?activity-name=...
```

Factory `launch-app.sh`:

```sh
echo msg::invoke\\ndat::android://$package > /pps/services/navigator/control
```

The navigator/launcher starts the stock `sys.android.shell` card with
`ANDROID_URI` (and `dname`/`perimeter` parameters). The shell is the visible
BB10 card; the Android player is the runtime behind it.

`navigatorshell` `launchAP` writes the official player start message to
`/pps/services/launcher/control` (78 bytes):

```text
msg::start
dat::sys.android.gYABgKAOw1czN6neiAT72SGO.ns,ORIENTATION=0
id::blah
```

Proven string/address: `/pps/services/launcher/control` at shell rodata
0x5803; message at 0x5822; `launchAP` at 0x3698.

## 2. Stock player app startup

`android_launcher` (the `sys.android` player app helper):

- sets supplementary groups / uid+gid 800 (`setgroups`, `setregid`,
  `setreuid`),
- creates `/data`, `/system` symlinks and copies/symlinks
  `build.cfg`/`build.prop` under the player app,
- `execle("/system/bin/init", "init", envp)` (strings at launcher
  0x2b1f/0x2b24).

`start-android-core.sh` starts, in order:

```text
lowmemorykiller
android_resmgr
epolld
logd
binder
shrimp
```

`init` then starts `servicemanager`, `zygote`, `system_server`, installed
services, and apps. `android_resmgr` is the Android-side resource manager
(CPU/memory/net reporting).

The stock player app descriptor (`player_blackberry-tablet.xml`) declares
the `sys.android` app, actions `access_shared,android_player` and
`run_native,permanent,hidden`, and every Android `system/bin` asset
(`init`, `app_process`, `system_server`, `binder`, `logd`, `servicemanager`,
`installd`, `keystore`, `mediaserver`, `surfaceflinger`-related libs, etc.).

## 3. Stock shell internals

`navigatorshell` functions (addresses):

```text
main                        0x2738
cleanup                     0x35a0
paymentServiceReadThread    0x3614
launchAP                    0x3698
startBootAnimationThread    0x36e4
screenshotLocked            0x377c
navigatorReadThread         0x3804
navigatorWriteThread        0x3bec
drawUnitSquare              0x40ac
drawProgressBar             0x4114
bootAnimationThread         0x4274
drawBackground              0x44b4
waitForAP                   0x45d4
bbutil_egl_perror            0x4778
bbutil_terminate            0x47d4
bbutil_init_egl             0x4858
bbutil_swap                 0x4b80
bbutil_load_texture         0x4bb8
```

`main` opens three PPS wait objects:

```text
/pps/services/android/status?wait,delta    (rodata 0x5ace)
/pps/services/navigator/control?wait       (rodata 0x6185)
/pps/services/android/control?wait         (rodata 0x61d9)
```

It creates a QNX Screen context/window and an app window group whose name is
formatted `%d%s` (rodata 0x5efb), i.e. **`<shell-pid><app-dname>`**. This is
the group `a11shell` used. It sets the window size/format/usage/visible/
z-order/sensitivity/id and creates render buffers.

`bbutil_init_egl` (called by `bootAnimationThread`) creates a
`SCREEN_CHILD_WINDOW` via `screen_create_window_type` (0x497a), joins a group
via `screen_join_window_group` (0x4ada), creates an EGL window surface,
binds GLES, and swaps buffers. This is the shell's card/boot-animation
surface inside the Android framebuffer group.

`waitForAP` reads `/pps/services/android/status?wait,delta` and
`/dev/android/lowmemorykiller`; it waits for `state`/AP readiness and uses
`launchAP` if needed. `launchAP` starts the player app, not the Android app.

After the shell has parsed `ANDROID_URI` and created its card window/group,
`main` builds the exact app-launch message (annotated at 0x2fe4-0x3050) and
writes it to the Android control fd:

```text
msg          = launch
android_uri  = <the shell's ANDROID_URI>
pid          = getpid()
angle        = <shell orientation angle>
group_name   = <shell-pid><app-dname>
```

The shell then sends a separate `msg=removeBadge` message to the navigator
control fd. The launch message is the handoff the A11 player must consume.

The shell's Screen window ID is set with `SCREEN_PROPERTY_ID_STRING`
(property 20) to its own dname:

```text
sys.android.shell.gYABgCWpLq.7ipa6NFYT0JaLpt8
```

Proven by the `screen_set_window_property_cv` call at 0x2d54 and the
`ID_STRING` string at 0x5b6a.

`navigatorReadThread` reads `/pps/services/navigator/control?wait`, parses
PPS `msg`/`res`, and forwards shell/navigator events toward the Android
control. `navigatorWriteThread` reads the Android status/control side and
forwards state/window events to the navigator.

Observed shell PPS keys (from `.rodata`):

```text
invokeTarget        android_uri         angle
group_name          removeBadge         windowActive
orientationDone     cardChildOpened     cardChildClosed
SWIPE_START         SWIPE_DOWN          back
orientation         AP died             windowClose
closeWindow         rotateEffect        windowAngle
screenshot          paymentSystemType   getExistingPurchasesType
orientationCheck    state               initializing
MODE                ANDROID_URI         ORIENTATION
id                  msg                 res
```

Likely direction (needs live confirmation):

- navigator -> shell: `msg::invoke`, `dat::android://...`, window/close/
  screenshot/orientation events.
- shell -> player: `android_uri`, `group_name`, `windowActive`,
  `windowInactive`, `angle`, `orientationDone`, `cardChildOpened`,
  `cardChildClosed`, `windowClose`, `closeWindow`, `screenshot`.
- player -> shell: `state`, `initializing`, `AP died`, `windowAngle`,
  `rotateEffect`, `orientationCheck`.

## 4. Framebuffer/window contract

`libhwcwindow.so` is the Android HWC -> QNX Screen bridge. Exported methods:

```text
HWCWindow::getWindowName(screen_window*, String8&)
HWCWindow::getHWCWindow(String8&)
HWCWindow::screenWindowCreated(screen_window*)
HWCWindow::screenWindowDestroyed(screen_window*)
HWCWindow::setWindow_l(screen_window*, screen_context*)
HWCWindow::setInvisible_l()
HWCWindow::makeInvisible(screen_window*, screen_context*)
HWCWindow::prepare(hwc_display_contents_1*)
HWCWindow::commit/commit_l
HWCWindow::find_l(int/String8)
```

It imports `screen_get_window_property_cv/pv`,
`screen_set_window_property_iv`, `screen_flush_context`; it does not create
the app's Screen group. The shell creates the Screen window/group and the
player/HWCWindow obtains it by **name** and renders HWC layers into it. The
shell's `bbutil_init_egl` child window and the player's `HWCWindow` share
the Android framebuffer group (`android.framebuffer`, rodata 0x62f7 in the
shell).

Exact HWCWindow mechanics:

- `HWCWindow::getWindowName` calls `screen_get_window_property_cv` with
  property 20 (`SCREEN_PROPERTY_ID_STRING`), then `String8::setTo`.
  The shell sets that ID string to its own dname
  (`sys.android.shell.gYABgCWpLq.7ipa6NFYT0JaLpt8`).
- `HWCWindow::screenWindowCreated` calls
  `screen_get_window_property_pv` with property 95
  (`SCREEN_PROPERTY_CONTEXT`), then `find_l(name)` and `setWindow_l(window,
  context)`; if the name is unknown it calls `makeInvisible`.
- `HWCWindow::getHWCWindow(String8)` finds an existing `HWCWindow` by name
  or creates one.
- `HWCWindow::prepare` walks HWC layers, `find_l(id)`, and commits;
  `commit` calls `commit_l`/`setInvisible_l`.

`libhwcwindow` itself only wraps an existing Screen window/context; it does
not import `screen_create_window_group` or `screen_join_window_group`.
The player-side join is in `libandroid_servers.so`:
`register_android_server_SystemServer` exposes `joinWindowGroup` /
`leaveWindowGroup`, which resolve `fb_get_window()` and call
`screen_join_window_group(window, group_name)` / `screen_leave_window_group`.
The shell's `group_name` therefore goes to the player, and the player joins
its `android.framebuffer` window to the shell card group. `libhwcwindow`
then wraps the already-joined window/context for HWC.

A new child window in the group cannot appear because it is not the
shell/player's designated window. A11 must reproduce the actual
player-side graphics/group contract, not add a child.

Consequence: adding an arbitrary child window to `android.framebuffer` is
not the same as the window the shell/player designate. We proved this on
hardware: child joins returned `rc=0` and posted frames (`vis=1`,
`z=1000` and `z=30000`), but the user saw only Amazon. The stock shell's
visible EGL card/window is the designated surface; a foreign child is not
composited above it.

## 5. A11 replacement mapping

Target architecture: **one stock shell, replace the `sys.android` 4.3
player core with the A11 runtime.**

Keep unchanged:

- `navigatorshell` and its card/window/EGL/framebuffer code,
- QNX Screen/display/navigator/card,
- 4.3 stock player app for 4.3 apps if dual-runtime is desired.

Replace/interpose at the `sys.android` player app boundary:

1. Replace the player core launch (`android_launcher` / `restart-android-core-
   wrapper.sh` / `start-android-core.sh`) with an A11 launcher that starts
   the existing A11 `a11artprobe zygote` / `system_server` / A11Home.
2. Read the shell's `/pps/services/android/control?wait` messages:
   `android_uri`, `group_name`, `windowActive`, `windowInactive`, close/
   angle/screenshot events.
3. Obtain the shell-created Screen window/group by name (the
   `libhwcwindow` equivalent), or reproduce the exact window/group
   contract; render A11 frames into that designated window rather than
   creating a new child.
4. Publish `/pps/services/android/status?wait,delta` with `state`,
   `initializing`, and AP/window state so `navigatorshell`'s `waitForAP`
   and write thread behave normally.
5. Forward input from the shell/Screen path into A11 (`injectTouch` /
   `nativeReadTouch`), and handle windowActive/Inactive/close.
6. Keep the A11 `system_server`/A11Home app list; the shell remains the
   single visible BB10 card.

This is the faithful path: the shell keeps owning the card; A11 replaces the
player runtime behind it. It does not reimplement the 4.3 Dalvik/binder/
services stack.

## 6. Visible A11Home: correct child group

The stock player's real framebuffer/window parent is
`libframebuffer_screen.so`:

```text
screen_create_window_type(..., SCREEN_CHILD_WINDOW = 1)
screen_create_window_group(win, "pb-android-player-application-window")
screen_set_window_property_cv(win, SCREEN_PROPERTY_ID_STRING,
                              "android.framebuffer")
```

`android.framebuffer` is the **window ID string**, not the group name. This
was the missing piece in the earlier overlay attempts. A child window must
join `pb-android-player-application-window`.

With that group, the visible child worked:

```text
join group pb-android-player-application-window rc=0
posted 1280x720 rc=0 vis=1
win vis=1 pos=0,0 size=1280,720 z=30000
```

The initial green test frame was visible on the Passport over the stock
Amazon card. The status thread was then fixed to keep `A11_ZORDER` instead
of resetting to 1000 every second. A11 was started against this child, and
A11Home posted:

```text
client connected fd=7
posted 1280x720 rc=0 vis=1 sum=3957140455451559
```

The user confirmed: **A11Home list visible** ("Android 11 on QNX /
Staged apps / com.example.mapprobe"), with the stock Amazon card behind it.
The stock shell/player remained `state::running`, `homescreen::ready`.

This is the visible player path: keep the stock shell/card, host A11 in the
stock player group as a high-z child window. The next checks are physical
touch → MapProbe, then the full APK installer launch.

## 7. Confirmed player-side group join

The stock player does not merely create `pb-android-player-application-window`;
it also joins its `android.framebuffer` child window to the shell card group.
The implementation is the Android system-server JNI surface in
`libandroid_servers.so`:

```text
register_android_server_SystemServer -> joinWindowGroup / leaveWindowGroup
joinWindowGroup:
  fb_lock();
  ctx = fb_get_context();
  win = fb_get_window();
  screen_join_window_group(win, group_name);
  fb_unlock();
```

The shell sends `group_name` (its card group, `<shell-pid><dname>`) in the
`msg=launch` message on `/pps/services/android/control`. The A11 player must
listen for that message and call `screen_join_window_group` on its own
framebuffer window. This is the missing handoff that made an A11 child a
guest in the 4.3 group instead of the active player surface.

Input follows the same ownership boundary: the player whose context owns the
framebuffer window/group is the one that receives InputReader events.
`libinput.so` confirms this with `screen_notify(fb_get_context(),
SCREEN_NOTIFY_EVENT, NULL, sigev)` and `screen_get_event` in
`getInputEvents()`.

## 8. Open items for live confirmation

- Exact `android.framebuffer` window ID/name string exchanged via
  `group_name`/`android_uri`.
- Whether the shell creates the framebuffer window or the player does; which
  side sets `SCREEN_PROPERTY_ID` and which side calls `screen_join_window_group`.
- Exact PPS message schema/direction for each key (capture
  `/pps/services/android/control?wait` and `navigator/control?wait` while a
  stock card opens/closes).
- Framebuffer format/stride/rotation and scaling/letterboxing.
- Input path: shell Screen events vs PPS events vs `input` injection.
- Player startup handshake (`state`, `initializing`, `AP died`) and the
  exact point at which the shell destroys the boot-animation child and
  shows the app window.
- `android_resmgr` PPS/control schema (may be needed for
  memory/process reporting but not for first visible A11).

## 9. Evidence / commands used

```text
readelf/nm/objdump/strings on stock_navigatorshell,
player_libhwcwindow.so, player_android_launcher, player_android_resmgr
```

Key proven values:

```text
shell main                       0x2738
launchAP                         0x3698
navigatorReadThread              0x3804
navigatorWriteThread             0x3bec
waitForAP                        0x45d4
bbutil_init_egl                  0x4858
group name format                "%d%s"  (0x5efb)
android.framebuffer              0x62f7
status path                      0x5ace
navigator control path           0x6185
android control path             0x61d9
launcher control path            0x5803
launcher start message           0x5822
```

Hardware result of the unsuccessful overlay attempt:

```text
join group android.framebuffer                         rc=0
join group com.amazon.mShop.android.andr...            rc=0
join group <shell-pid>com.amazon.mShop.android.andr... rc=0
posted 1280x720 rc=0 vis=1
win vis=1 pos=0,0 size=1280,720 z=1000 / z=30000
user: only Amazon, no blue/green child surface
```
