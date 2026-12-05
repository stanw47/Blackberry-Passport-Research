# Session 76 — Gate 0 PASS, capability gate analysed, `/base` is read-only rcfs

Date 2026-10-30. Retail Passport E538, BB10 10.3.3.3216, AutoRoot v4.
Follows sessions 54/54-wip (valid bar built, never installed) and 56 (port plan).

## 1. Connection re-established

- Device is at **169.254.0.1**; qconn **4455** listens, sshd **22** does not —
  `blackberry-connect` (Connect.jar) must run first.
- `Connect.jar 169.254.0.1 -password <devpass> -sshPublicKey <key.clean.pub>`
  (comment-stripped key), then SSH with
  `-o HostKeyAlgorithms=+ssh-rsa -o PubkeyAcceptedAlgorithms=+ssh-rsa
   -o MACs=+hmac-sha1 -o KexAlgorithms=+diffie-hellman-group14-sha1`.
- Root channel unchanged: `cat script.sh | /base/bin/__root` (LF endings).
- **Dev home is `/accounts/devuser`**, not `.../rootdata` (session75 path is stale).
- Verified root: `/dev/emmc/boot0` readable, `/proc/1/as` readable.

## 2. Gate 0 — PASS (valid bar installs)

Two gotchas found on the way:

1. The `upd` daemon cannot traverse `/accounts/devuser` (mode 750) →
   `result::failure 533 Permission denied`. Put the bar somewhere world-readable
   (**`/tmp/a11probe.bar`**, i.e. `/dev/shmem`).
2. The job file must be writable by the daemon:
   **`chown root:upd` + `chmod 664`**, else
   `failure 500 IOError ... [Errno 13]` on the job file itself.

Working install:

```
echo 'action::install'            > /pps/system/installer/upd/current/job.<name>
echo 'package_location::/tmp/x.bar' >> ...
echo 'extras::'                     >> ...
chown root:upd ...; chmod 664 ...
```

Result: `result::success`, `progress::100`, `actual_dname::
sys.a11probe.gYABgA11PROBE00000000000.ns`, gid 10148, tree =
`native/{bar-descriptor.xml,icon.png,sbin/a11probe}` + `META-INF/MANIFEST.MF` +
`public/native/icon.png`.

**session-54 blocker is dead**: navigator logged
`apps_install sys.a11probe…` and `appassets: Replying … {"label":"A11 Probe",
"perim":"personal","visible":true}` — no more "package not found".

## 3. Gate 1 — the app launches, the capability is denied

Tapping the icon:

```
navigator: app … has started with pid: 33931488, dev_mode: no
navigator: unable to send windowState message … not connected
navigator: *** … is not ready when Nav needs to send a message
navigator: msg:stopped → stopped
```

The probe's own log (`/accounts/1000/shared/misc/a11probe.log`):

```
uid=0x060c7a28 euid=0x060c7a28 gid=0x000027a4 egid=0x000027a4
open /dev/emmc        = 4          (OK)
open /dev/emmc/user0  = -1 errno=13 (EACCES)
open /dev/emmc/boot0  = -1 errno=13 (EACCES)
open /dev/binder      = -1 errno=13 (EACCES)
open /accounts/1000/shared/misc = -1 errno=21
```

gid 10148 = the app's group. The log stops **before** `resmgr_attach rc=` —
the process dies there and dumps `logs/a11probe.core` (same class as session45:
BB10 terminates a process that calls a denied server primitive).

⇒ The package pipeline works end-to-end; **`android_player` is not granted**,
because `/etc/authman/sys.res` allows only the stock dname.

## 4. The wall: `/base` is `rcfs` (read-only)

```
mount: /dev/emmc/os0t179 on /base type rcfs
/etc -> /base/etc
touch /etc/authman/.wtest  ->  Read-only file system
```

So the allow-list **cannot be edited in place, even as root**. AutoRoot v4 does
its `/base/bin` patching by **mounting a tiny rcfs image over the directory**
(`/apps/sys.data.getroot…/assets/data/fs1.rcfs`, 32 768 B, mounted on
`/base/bin`). The same trick could overlay `/base/etc/authman` — that is the only
route to a *new* app namespace holding `android_player`.

## 5. Strategic consequence: replace the player, don't add one

The stock container's `native/` is **writable** (`touch` succeeds as root):

- A second namespace needs an rcfs overlay of `sys.res` (hard, OS-image level).
- The stock namespace already holds `android_player` and is writable.

⇒ The port should **take over the existing player container** (drop our
`system/`, `init.cfg`, scripts and our `binder` resmgr into
`/apps/sys.android.gYABgKAOw1czN6neiAT72SGO.ns/native/`), which is exactly the
"replacement" — no AuthMan change, no new package, fully reversible from a
host-side backup of the container.

This is also how session 50 ran code with player credentials: overwrite a
trusted inode inside the container (content swap preserves fsecd trust).

## 6. State / cleanup

- Installed: `sys.a11probe…ns` (icon visible). Removable via
  `/pps/system/installer/upd/current/job.<name>` with `action::uninstall`,
  or `removeapp` (do **not** include `sys.appworld` — v4 boot anchor).
- `/etc/authman/sys.res` untouched; backup at `/accounts/devuser/sys.res.bak`.
- Bar artifact: `tools/session54-a11probe-app/a11probe.bar` (3 892 B).
- Device: fully booted, player running, root via `__root`.

## 7. Next

1. Move the probe **into the stock container** (content-swap a trusted inode,
   as session 50) and run it with player credentials → expect
   `/dev/binder` open + `resmgr_attach` result instead of EACCES.
2. Only then decide whether the parallel-namespace route is worth the rcfs
   overlay work.

## 8. INCIDENT (2026-10-30) — breaking the player removes root

Attempted gate 2 by (a) content-swapping `system/xbin/dexdump` with the probe
and (b) appending a hook to `scripts/restart-android-core-wrapper.sh`, then
killing the Android core (`kill-android-core.sh`) to force a restart.

Result: after reboot the Android player **never came back** (Amazon crashed,
`/data` absent, no `binder`/`zygote`), and because **AutoRoot v4's root is
applied through the player's start chain**, `/base/bin/__root` began failing
with `Operation not permitted` — so the container could not be rolled back
(file perms `apps:10011`, devuser has no access). Recovery required a **full OS
reflash**.

Hard rules from this:

1. **Never modify the player's start path** (`restart-android-core-wrapper.sh`,
   `init.cfg`, `start-android-core.sh`) unless root is independently available
   *and* a rollback has been proven to run without it.
2. Root and the player are the **same dependency chain** — treat the player as
   the root mechanism's host, not as a test surface.
3. Use **`adb shell` (5555) instead**: adbd runs inside the player, so it already
   has the player uid/abilities and can run probes without touching the
   container.
4. Only touch container files when a second, root-independent recovery path
   exists (e.g. the v4 `bb10mt` autoloader / system-patch installer).

State after reflash: OS 10.3.3.3216, AutoRoot v4 reinstalled, root verified
(`rootchk` created as root:nto), container pristine.

