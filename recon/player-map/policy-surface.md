# QNX / Android policy surface

Pulled from the live device (`/etc/authman/*`, `/etc/system/config/*`, the
player's `system/etc/security`).

## authman (QNX capability MAC) — the real gate

- `sys.acl`: **800 capability definitions**, 34 `inherit` ability lines
- `sys.res`: **437 capability allow-lists**; 1264 `allow`, 327 `deny`, 29 `prompt` rules
- `authman.cfg`: PPS control whitelist (username → commands) + privileged dnames
- `launcher_caps`: 33 lines mapping capability → supplementary group offset

### `android_player` in sys.acl

```
android_player
    MAC macro_access_notify_system
    MAC macro_access_notify_settings
    MAC 800 macro_access_navigator_system_control
    MAC 810 macro_access_navigator_system_control
    MAC macro_read_device_model_name
    MAC macro_access_navigator_background
    MAC macro_access_navigator_status
    MAC macro_access_navigator_skype_status
    MAC opt macro_access_asr_service
    MAC 800 macro_access_radioctrl_control
    MAC 810 macro_access_radioctrl_control
    MAC 811 macro_access_radioctrl_control
    MAC 800 macro_read_radioctrl_status_private
```

### `android_player` in sys.res

```
android_player
    deny *
    allow sys.android.gYABgKAOw1czN6neiAT72SGO.ns
```

## Android-side security

`system/etc/security/` contains:

- `mac_permissions.xml` — 4 `<signer>` blocks, 0 permission names
- `cacerts/`, `otacerts.zip`
- **no `system/etc/selinux/` directory and no `sepolicy` file** → the Android
  userland in the player runs **without an SELinux policy**; access control
  is imposed by QNX authman abilities, not by Android SELinux.

`sud.cfg`:

```
[platform]
[installer]
module = unsigned
```

## Implication for a replacement player

A replacement runs under the same `android_player` capability; the
authority it receives is exactly the sys.acl block above, and the only
per-name gate is the one-line `allow` in sys.res.
