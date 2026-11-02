# Session 90 — A11 without `/apex`; zygote command socket unblocked

Date 2026-11-02. Device: Passport E538 (QNX 8.0, booted 11:55).
Follows `session89g-a11-into-windowmanager.md`.

## 1. Host link moved to Wi-Fi

After the host reboot the USB RNDIS adapter lost its static
`169.254.0.2/30` address and the device was not reachable at
`169.254.0.1`.  An nmap scan of the house LAN found the phone at
`192.168.100.218` with the BlackBerry Connect port `4455` open.  Running
`Connect.jar 192.168.100.218 -password ... -sshPublicKey bb_key17.send.pub`
enrolled the same key and brought up `sshd` on port 22.  All subsequent
work used:

```powershell
$env:BB_HOST='192.168.100.218'
$env:BB_KEY="$env:TEMP\opencode\bb\bb_key17"
python tools/a11-player/art/bb.py run '...'
```

The Connect.jar process must stay alive (pid 11940 this session).

## 2. Root cause of `Check failed: !spaces.empty()`

`zy497` used direct `.../apexroot/com.android.art/...` paths.  ART's image
loader found and mmapped every `boot-*.art`, then rejected the image:

```
Could not create image space ... Error was: Failed to match oat boot class path
/apex/com.android.art/javalib/core-oj.jar:... to expected boot class path
/accounts/devuser/a11art/apexroot/com.android.art/javalib/core-oj.jar:...
```

`ImageSpace::LoadBootImage()` therefore returned false, the heap had no
boot-image spaces, and the probe's forced image path hit
`ClassLinker::InitFromBootImage()` → `CHECK(!spaces.empty())`.

The `/apex` symlink is normally created at boot with root (`__root`), but
after this reboot `/base/bin/__root` again returned `Operation not
permitted` (AutoRoot's `pathtrust` patch had not been applied), and
devuser cannot create `/apex` on the read-only root.

## 3. `/apex` path emulation (no root needed)

`a11compat.c` now maps every lookup of `/apex` and `/apex/...` to
`$A11_APEX_ROOT` (default `/accounts/devuser/a11art/apexroot`) before the
normal `/system`/`/data` mapping.  The mapping is applied in
`open`, `open64`, `openat`, `stat`, `lstat`, `access`, `statvfs`, `fopen`
and `opendir`, i.e. the same operations that the real symlink served.

`run_zygote.sh` is back on the canonical paths:

```
ANDROID_ART_ROOT=/apex/com.android.art
A11_BOOTCLASSPATH=/apex/com.android.art/javalib/core-oj.jar:...
A11_IMAGE=/apex/com.android.art/javalib/boot.art
A11_APEX_ROOT=/accounts/devuser/a11art/apexroot
```

Evidence (`zy498`, 47k lines): no `Could not create image space`, no
`spaces.empty`, `JNI_CreateJavaVM -> 0`, boot phases 500/550/600/1000,
`TotalBootTime 356844 ms`, `Shutdown successful`, and
`START ... cat=[android.intent.category.HOME] cmp=a11.home/.Home from uid 0`.
`PkgDiag2` showed `a11pkg=Package{a11.home}` and
`homeComponent=null list=[ResolveInfo{... a11.home/.Home ...}]`.
The launcher (uid 10022) still has `us.enabled=0`; `A11Home` resolves and
was selected for the home start.

## 4. Zygote command socket: five QNX/bionic gaps

Once `/apex` worked, the zygote parent accepted `system_server`'s
connection but died before forking an app.  Each run exposed one
missing bionic/QNX translation:

1. **`accept` missing from the ws1 shim** (`zy499`): the call hit
   `__ws1_unimplemented` and spun forever.
   Added `a11_accept()` (real QNX `accept`) and bound the `accept` slot.
2. **`getsockopt(SO_DOMAIN)`** (`zy499`): `LocalSocketImpl.accept()` uses
   Linux `SOL_SOCKET=1, SO_DOMAIN=39` to classify the accepted fd.  QNX
   has no `SO_DOMAIN`; it returned EINVAL.  `a11_getsockopt` now answers
   via QNX `getsockname()`'s `sa_family` (AF_UNIX=1).
3. **`setsockopt(SO_RCVTIMEO/SO_SNDTIMEO)`** (`zy500`):
   `ZygoteConnection` sets both timeouts; QNX's option values/levels
   differ and returned EINVAL.  `a11_setsockopt` accepts 20/21 as no-ops.
4. **`getsockopt(SO_PEERCRED)`** (`zy501`): `ZygoteConnection` needs the
   peer pid/uid/gid for `setpgid`.  QNX has no SO_PEERCRED;
   `a11_getsockopt` now returns `pid=getpid(), uid=gid=1000`.
5. **`send(MSG_NOSIGNAL)`** (`zy501`): libcore's `writeba_native()` uses
   `send(fd, ..., MSG_NOSIGNAL=0x4000)`.  QNX rejected the Linux-only bit
   with EINVAL ("Error connecting to zygote").  `a11_send` strips 0x4000;
   `a11_sendmsg` does the same.

`libbase.so+0xa95d` also called `sendmsg` through the ws1 shim (no QNX
binding) and spun a system_server thread.  `a11_sendmsg`/`a11_recvmsg`
now resolve QNX's functions or return `ENOSYS` instead of spinning.

## 5. CursorWindow shmem leak

`a11_ashmem_create_region` creates `/dev/shmem/a11_<pid>_<n>` and had been
leaving every object linked (QNX resolves shmem by name at `mmap()`, so
unlinking before the mapping failed).  Each SQLite `CursorWindow` is
2 MB; `PhoneWindowManager.updateSettings()` repeatedly queries
LineageSettings, and `zy501` accumulated **235 files = 470 MB** in 24
minutes.  `FreeMem` fell from 1.46 GB to 993 MB and the system_server died
with:

```
CursorWindow: ashmem_create_region() failed: errno=12
FATAL EXCEPTION IN SYSTEM PROCESS: android.ui
android.database.CursorWindowAllocationException ... error -12
```

`rm -f /dev/shmem/a11_*` restored FreeMem to 1458 MB.  The compat layer
now unlinks the shmem object **after the first successful `mmap()`** of
that fd (the name is still needed at mmap time; the open fd and mapping
keep it alive afterwards).  If a later remap of the same fd is required,
this may need to be revisited; CursorWindow maps once.

## 6. Current state

`zy502` was started with all of the above.  Check for:

```
APPCHILD enter pid=... token=... patched=0
ZYGFORK pid=...
```

A `patched=0` app child is the first proof that the real
`nativeForkAndSpecialize` path executes.  After that the child must
re-apply the in-memory patches (`APPCHILD: code patches reapplied`) and
attach to system_server.  Cross-process binder remains the next likely
wall: the fake binder currently handles in-process transactions only.
