# Launcher verification: how deep the checks go

## 1. Launcher binary facts

- `/base/sbin/launcher`: 635,532 B, ARM QNX ELF, stripped; `.text` at 0xbe20
  (0x6c298 bytes), `.rodata` at 0x780b8 (0x1fe8c bytes), `.dynsym` 960 entries.
- `/base/usr/sbin/bslauncher`: 43,756 B, stripped; PPS/authman launcher service.
- Imported crypto: `tp_CmsSignedDecode*`, `tp_X509CertDecode*`,
  `tp_ValidationAddCert`, `hu_*` RSA/ECDSA verify helpers.

## 2. Verification strings found in the launcher

Package/manifest:
- `pv_package_verify_init`, `verify_package`, `verify_manifest`,
  `verify_assets`, `verify_manifest_digest`
- `META-INF/MANIFEST.MF`, `app/MANIFEST`
- `SHA-512-Digest-Manifest`, `manifest file failed hash check`
- `manifest file failed signature verification`
- `Application has bad signature, device is running secure, launch denied`
- `Application has bad signature, device is running insecure, launch proceeding`
- `manifest_timestamp`, `manifest gid`, cache invalidation messages
- `/pps/system/installer/registeredapps/.all?delta,wait`
- `batch_verify`, `bv_batch_verify`, `bv_background_verify`,
  `max_apps_to_verify`, `performing batch verification`

Signature/cert chain:
- `crypt_verify_named_signature`, `crypt_verify_signature_and_cert_chain`
- `tp_CmsSignedDecodeBegin/Update/GetSignerCount/ValidateSignerV2/End`
- `tp_X509CertDecodeBegin/CheckSelfSigned/GetFingerPrint`
- `signer count %d !=1`, `signature is not valid`,
  `cert chain validation failed`, `PKCS#7 data`

Development-mode / author:
- `Application-Development-Mode`
- `dev app %s requires signature verification`
- `a valid debug token is required to launch development mode application`
- `installed as test app but does not declare development mode`
- `devmode_is_author_valid`
- `/pps/system/development/control?wait`
- `msg::check_author`
- `dat:json:{"authorID":"%s", "authorName":"%s"}`
- `fake_author`
- `authorize_is_sig_required_for_dev`
- `authorize_validate_policy_context`, `authorize_validate_defapp_results`
- `Package-Author`, `Package-Author-Id`
- `Entry-Point-Signing-Controlled-Permissions`

Capabilities / authman:
- `cap_authman_getcap_allowed`, `capability_init`, `cap_apply_capabilities`
- `/dev/authman`
- `capability %s was denied. Launch refused for this application`
- `Request for UID capability %s denied`
- `allow_android_launch`
- `%s: DENIED %s`

Launch/exec:
- `launch_binary`, `Launching native`
- `process_launch_directives`, `init_launch_context`
- `ldgt_launch_app`, `launch_delegate`, `sys.launch_delegate`
- `posix_spawn`, `parcel`, `gid`
- `Android Player exited due to signal`, `Android Player was killed by launcher`

## 3. The pipeline (evidence-backed)

```
installer (sud)  -- unsigned module: digests/signatures/checksigs bypassed;
                    only Archive-Asset-Name list consistency enforced
        |
        v
launcher package load / background batch verify
   parse MANIFEST.MF -> SHA-512-Digest-Manifest -> asset digests
   -> PKCS#7 CMS + X509 cert chain (tp_CmsSigned/...)
   -> Package-Author / Package-Author-Id
   -> Application-Development-Mode + valid debug token
      (devmode_is_author_valid -> /pps/system/development/control,
       msg::check_author {authorID,authorName})
   -> secure vs insecure device branch
        |
        v
authman capabilities (/dev/authman)
   -> android_player / access_shared / private caps
   -> package gid assignment; launch refused on denied cap
        |
        v
launch_binary / posix_spawn (launcher context, app gid)
        |
        v
QNX loader / pathtrust exec+mmap check (per boot, per fs/inode)
   -> every ELF and every dlopen library; scripts are data
        |
        v
app runtime (4.3 init/zygote/system_server or A11 core)
```

## 4. What that means

- The **installer is not the gate**. It accepted the unsigned system-player
  BAR with `result::success`; the launcher refused to launch it.
- The **launcher itself** runs the manifest/signature/cert-chain verification
  and the development-mode author check. Patching the launcher is possible in
  principle but it is a stripped 635 KB system binary; it would need to be
  written/trusted, and would not bypass authman or the QNX exec gate.
- The **development-mode path is the legal bypass**: a BAR declaring
  `Application-Development-Mode: true`, installed as a test app, with a
  **valid debug token** for its author, is checked through
  `/pps/system/development/control` (`msg::check_author`). If the debug token
  is accepted, no launcher patch is needed.
- The exact stock signed BAR (`sys.android.exact.213.bar`, 1,084 assets,
  0 digest mismatches) is the recovery/validation baseline: its RIM signature
  is valid, so it should pass the launcher's `verify_package`.
- The deepest layer remains QNX `pathtrust`: even a valid BAR's binaries and
  libraries must be trusted in the boot/filesystem view before `exec`/`dlopen`.

## 5. Ghidra targets

Once the Ghidra 12.2 headless install finishes, decompile:
- xrefs to `pv_package_verify_init`, `verify_package`, `verify_manifest`,
  `verify_assets`, `verify_manifest_digest`, `SHA-512-Digest-Manifest`
- xrefs to `Application-Development-Mode`, `devmode_is_author_valid`,
  `msg::check_author`, `fake_author`, `authorize_is_sig_required_for_dev`
- xrefs to `Application has bad signature, device is running secure/insecure`
- xrefs to `launch_binary`, `process_launch_directives`, `allow_android_launch`
- the `bslauncher` authman/capability/launch-message path
- `android_launcher`/`init` exec and environment setup
