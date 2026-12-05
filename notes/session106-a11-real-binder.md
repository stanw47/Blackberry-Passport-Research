# Session 106 - Real A11 binder transport; no fake binder on the 4.3-style path

## Why the fake binder/mocks existed

They were only for the single-process player. With no `system_server`, an app's
`ServiceManager.getService()` and Binder calls have no target, so the
`A11Bridge` player used `FakeServiceManager` and a userspace BINDEREMU.  That
path renders real apps (SkyTube) but is not the 4.3 architecture.

The 4.3 player has real QNX-ported system services:

```text
QNX binder resource manager
QNX servicemanager
QNX init -> zygote -> system_server
QNX-patched libbinder
```

No fake services are needed on that path.

## Real A11 transport now working

The Classic repo's A11 binder resource manager
(`Blackberry-Classic-Research/binder`, `build/binder`, A11 wire ABI/proto 8)
was rebuilt after fixing `main()` to keep the process alive after
`thread_pool_start()`:

```c
thread_pool_start(tpp);
for (;;)
    pause();
```

On the Passport, started as root with the A11 shim:

```text
[binder] init: before resmgr_attach(/dev/binder)
[binder] attached '/dev/binder' (A11 wire ABI, proto 8)
[binder] dispatch active
```

Process evidence:

```text
62414942 ./binder_a11 /dev/binder
62443630 /var/rootdata/use.sshd systemserver
CPU:ARM Release:8.0.0  FreeMem:923MB/3072MB
```

This is a real 64-bit binder transport, not BINDEREMU.  The earlier QNX 4.3
driver was protocol 7 and rejected A11's 1 MiB binder mmap (ENXIO); the A11
resmgr speaks protocol 8 and supports A11 `ProcessState` open/mmap.

## Real A11 system_server

Started with:

```sh
A11_REAL_BINDER=1
A11_REG_ASSETS=1
A11_EXTRA='-Xint;-Xmx256m;-Xss512k;-Xverify:none'
sh run_zygote.sh systemserver
```

with the **original** A11 `libbinder.so` (protocol 8) and no QNX-4.3 mmap
override.  Log:

```text
SYSSERVER: startReg -> 0
SYSSERVER: binder natives done
SYSSERVER: class -> 1
SYSSERVER: main -> 1
SystemServer: Timezone not set; setting to GMT.
SystemServer: Entered the Android system server!
```

No `ProcessState` protocol/mmap error.  The systemserver remains alive; it does
not yet advance to `StartServices` because there is no A11 `servicemanager`
in this test.

## Remaining real component: A11 servicemanager

The stock 4.3 `servicemanager` is 9,780 B and speaks the old 32-bit/protocol-7
binder ABI.  A11 `system_server` needs the A11 servicemanager (64-bit ABI,
proto 8) to register `activity`, `package`, etc.

AOSP source is present:

```text
Blackberry-Classic-Research/graft/a11-frameworks-native/cmds/servicemanager/
  main.cpp, ServiceManager.cpp/h, Access.cpp/h
Blackberry-Classic-Research/graft/a11-frameworks-native/libs/binder/include/
  binder/IServiceManager.h, ProcessState.h, IPCThreadState.h, ...
```

Missing for a standalone build: the AOSP `libutils` C++ headers (`String16.h`,
`RefBase.h`, `StrongPointer.h`, `Vector.h`, etc.) and `libcutils`/`android-base`
headers.  The A11 shared libraries are present
(`a11player_top/{libs,androidlibs,servlibs,syslib}/libbinder.so`,
`libutils.so`, `libc++.so`, `libbase.so`, ...).

The next real step is to build the A11 servicemanager (minimal AOSP
`ServiceManager` class without vintf/SELinux), link it against the A11 libs +
WS1 shim, and start it before `system_server`.  Then remove
`FakeServiceManager`/BINDEREMU from the real path.

## Current device state

- A11 binder resmgr + A11 `system_server` are running (stuck before service
  start, awaiting servicemanager).
- Stock 4.3 `binder`/`servicemanager`/zygote/system_server are stopped.
- QNX `logd`, `lowmemorykiller`, `android_resmgr`, `epolld`, `shrimp` are
  running.
- Root SSH on 2222 and `/base/bin/__root` remain the recovery channel.
- A reboot restores the stock 4.3 player; no reboot has been performed here.
- The single-process SkyTube player is the fallback/mock path and is not the
  current real stack.

## Files changed this session

- Classic `binder/src/binder.c`: keep the resmgr alive after the thread pool.
- Classic `binder/build_a11_binder.cmd`: reproducible ARM/QNX build.
- A11 `a11compat.c`: restored protocol 8 for the real A11 binder; removed the
  QNX-4.3 binder mmap override.
- A11 `run_zygote.sh`: `services.jar` only on the standalone systemserver
  boot class path.
- A11 `a11artprobe.c`: standalone `systemserver` mode; real `SystemServer.main`.
