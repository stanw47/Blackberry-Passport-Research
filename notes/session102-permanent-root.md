# Session 102 - Permanent root / recovery channel

## What already persists

AutoRoot v4 persists root across normal reboots through this chain:

```text
sys.appworld/native/lib/libslog2.so.1   (proxy library)
  -> /var/rootdata/install.sh           (runs once per boot)
  -> btool                              (patches launcher/procnto, pathtrust, addons)
  -> /base/bin/__root                   (trusted setuid root wrapper)
```

Evidence:

- `libslog2.so.1` is a proxy with strings
  `/proc/boot/libslog2.so.1`, `/tmp/root_inject.lock`,
  `/var/rootdata/install.sh`, `run_async_if_not_locked`.
- `/tmp/root_install_x.log` this boot:
  `Patch launcher`, `Current byte at 0x1073D838: 2`, `Patch procnto`,
  `Enabling root pathtrust binaries`, `'/base/bin/__root': trusted`,
  `Configuring sshd service`, `NVRAM backup`, `Script finished successfully`.
- `__root` works.

The fragile part is that `install.sh` currently references the **stock player**
for the btool bootstrap:

```text
ANDROID_PLAYER=sys.android.gYABgKAOw1czN6neiAT72SGO.ns
SCRIPT_PATH=/apps/${ANDROID_PLAYER}/native/scripts/
START_SCRIPT=start-android-core.sh
```

It injects `ln -sPf <player>/native/system/xbin/btool /base/bin/mount` into
`start-android-core.sh`, starts Android so `mount` runs btool as root, then
restores the script.  Replacing the player package without preserving btool /
that script breaks this bootstrap (the earlier deadlock).

## Permanent root SSH channel (implemented and tested)

The v4 image already has a root sshd config:

```text
/var/etc/ssh/sshd_config
  AllowUsers=root
  PermitRootLogin=yes
  AuthorizedKeysFile=/etc/ssh/authorized_keys2 /accounts/devuser/.ssh/authorized_keys2
  HostKey=/etc/ssh/ssh_host_rsa_key
```

and a root key (`lc@t560`) in `/var/etc/ssh/authorized_keys2`.

The running dev-mode sshd overrides this with `AllowUsers=devuser
DenyUsers=root`.  A separate root sshd on **port 2222** avoids that:

```sh
/usr/sbin/sshd -D -f /var/etc/ssh/sshd_config -p 2222
```

Implemented/tested:

- Added the session key `bb_root1_4096.pub` to
  `/var/etc/ssh/authorized_keys2` (backup at `.bak`).
- Started the root sshd on 2222 via `/base/bin/__root`.
- Root login test:

  ```text
  ROOT_PERSIST_OK
  ROOT_PERSIST__ROOT_OK       # /base/bin/__root also executed
  ```

- Backed up the root driver: `/var/rootdata/install.sh.bak`.
- Copied the player's btool to `/var/rootdata/btool` (37,080 B, 755) so it no
  longer exists only inside the stock player package.
- Appended a root-sshd start to `/var/rootdata/install.sh`:

  ```sh
  if [ -x /base/bin/__root ]; then
      run_as __root "/usr/sbin/sshd -D -f /var/etc/ssh/sshd_config -p 2222 > /dev/shmem/root_sshd.log 2>&1 &"
  else
      /usr/sbin/sshd -D -f /var/etc/ssh/sshd_config -p 2222 > /dev/shmem/root_sshd.log 2>&1 &
  fi
  ```

  The AppWorld `libslog2` proxy runs `install.sh` every boot, so the root sshd
  comes up independently of the GUI/player.  `/var/addons/rootsshd/init/start.sh`
  was also created as a fallback, but direct execution from `/var/addons` is
  denied by pathtrust; `install.sh` is the reliable boot driver.

## Why this matters for the player BAR

- Even if the unsigned A11 player BAR breaks the stock start-script/btool
  bootstrap, the root sshd on 2222 is started by the AppWorld proxy/install.sh
  and gives a root recovery shell to repair pathtrust/btool.
- btool now exists at `/var/rootdata/btool`, outside the player package.
  The next decoupling step is to make `install.sh` run this copy directly
  (via `g_nto`/`__root`) instead of injecting the player's start script.  The
  initial post-reflash bootstrap still needs the stock chain; after that the
  `/var/rootdata` copy is independent.
- The A11 BAR should still preserve `native/system/xbin/btool` and the
  `sys.appworld` `libslog2` proxy (do not remove `sys.appworld`), or use the
  `/var/rootdata/btool` path.

## Limits

- A **security wipe / OS reflash** removes `/apps` and `/var` (the proxy,
  install.sh, keys, btool copy); root is gone until re-rooted.  Root cannot be
  made image-level permanent without modifying the signed OS image; `/base` is
  read-only rcfs and `SecureDevice`/`SecureProcessor` are fused true.
- Keep the root SSH private key safe; anyone with it gets root.  The root sshd
  on 2222 is a development/recovery channel.
