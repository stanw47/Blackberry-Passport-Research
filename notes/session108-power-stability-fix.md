# Session 108 - real system_server power blocker fixed

## Result

The real-A11 `system_server` path now passes **InitPowerManagement** and
continues into the next bootstrap services.  The previous failure:

```text
SystemServiceRegistry: No service published for: power
java.lang.NullPointerException: PowerManager.newWakeLock(...) on a null object reference
```

is gone.

Verified sequence from `sysserver_boot.txt`:

```text
SystemServerTiming: StartPowerManager
SystemServerTiming: StartThermalManager
SystemServerTiming: InitPowerManagement
SystemServerTiming: StartRecoverySystemService
SystemServerTiming: StartLightsService
SystemServerTiming: StartSidekickService
SystemServerTiming: StartDisplayManager
```

The systemserver process stayed alive (`pidin ar` showed
`101060791 /var/rootdata/use.sshd systemserver`).

## Root cause

The servicemanager reply wrote the A11 Parcel **stability word** as `12`
(SYSTEM) for every binder, including null binders.  A11 `Parcel::
unflattenBinder()` calls `Stability::set(binder, stability)`, which:

- rejects `nullptr` with anything other than `UNDECLARED` (0), logging
  `Null binder written with stability system stability`;
- rejects a local binder if its current stability is different.

The servicemanager is a C program and never marked the binders, so the local
binders in `system_server` were still `UNDECLARED`.  Returning `12` made
`readStrongBinder()` fail and `ServiceManager.getService("power")` returned
null even though the binder object and cookie were correct.

## Fix

`Blackberry-Classic-Research/binder/servicemanager.c`, `send_reply()`:

```c
/* A11 requires UNDECLARED (0) for null binders and for local binders that
 * the C servicemanager never marked. */
wr32(g_reply + 4 + sizeof(struct flat_binder_object), 0);
```

Rebuilt with `build_sm_qcc.cmd` and deployed.

## Supporting evidence

Binder fixup already produced the correct local object for the power owner:

```text
[binder] 98660530 fixup HANDLE h=9 -> local owner=98676926
         ptr=165a3050 cookie=164a93d0
```

The reply Parcel on the systemserver side was:

```text
BDUMP REPLY code=2 flags=12 dsz=32 osz=8
BDATA 00000000 73622a85 00000001 165a3050 00000000 164a93d0 00000000 00000000
BOBJ type=73622a85 flags=1 lo=165a3050 hi=0 cookie=164a93d0
```

so the object and cookie were valid; only the stability word was wrong.

## Current blocker on the real path

The systemserver now stops at **StartDisplayManager**.  The log ends after:

```text
SystemServerTiming: StartDisplayManager
```

with repeated `BatteryStatsImpl` / CPU-tracker messages and no further
SystemServerTiming entries.  This path has no real SurfaceFlinger/display
service; the single-process player uses `a11dispd` plus the A11 bridge
instead.  Completing the real path therefore needs either a real A11
SurfaceFlinger/display stack or an equivalent service that satisfies
`DisplayManagerService` without being a mock on the final path.

## Status

- Single-process player: running SkyTube, PID 101568654, stable, frame
  captured at 15:38 ICT (`notes/a11-player-live-final-2026-11-11.png`).
  `pidin info` at capture: `FreeMem:951MB/3072MB`; zero `SAFE sig=11`.
- Real systemserver: passes power, blocked at display.
- In-place install: not performed; requires explicit user approval.
- Physical screen: still password-locked; only the user can unlock it.
