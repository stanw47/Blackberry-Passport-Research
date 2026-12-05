# A11 player proof - 2026-11-11

## Result

The single-process A11 player launched **SkyTube Legacy** and produced a real
1440x1440 A11 frame.  The captured UI shows the SkyTube toolbar, the
`TRENDING (US)`, `FEED`, `BOOKMARKS`, and `DOWNLOADS` tabs, and the content
area.

Evidence image:

```text
notes/a11-player-proof-2026-11-11.png
```

Runtime evidence from the player log:

```text
A11BRIDGE A11LAUNCH uri=android://free.rm.skytube.legacy.oss?activity-name=free.rm.skytube.gui.activities.MainActivity
A11BRIDGE DIRECTLAUNCH begin free.rm.skytube.legacy.oss/free.rm.skytube.gui.activities.MainActivity pid=92397745
A11BRIDGE DIRECTLAUNCH makeApplication -> free.rm.skytube.app.SkyTubeApp@556e67d
A11BRIDGE MAINTOP android.app.ActivityThread.handleLaunchActivity(...)
```

Frame capture came from `a11dispd`:

```text
/accounts/devuser/a11frame.ppm 6220817 bytes
```

The frame was converted to PNG and saved in the repository.  The player
process later exited with a libart SIGSEGV after the frame was captured; the
UI itself had already rendered.

## Memory

At capture time the device reported:

```text
CPU:ARM Release:8.0.0  FreeMem:1518MB/3072MB
```

This is within the 2-3 GB Passport budget, with the stock 4.3 core stopped.

## Caveat

This proof is from the **single-process player path** using the local A11
bridge (`BINDEREMU`/`FakeServiceManager`).  It is not the real-A11
`system_server` path, which still fails at `startBootstrapServices` with a
null `PowerManager`.  The physical Passport screen is still locked; the
captured frame is the player's A11 display output.

## Device state

- Player: stopped after SIGSEGV following the captured frame.
- `a11dispd`: running (`59764776 ./a11dispd`).
- Stock 4.3 core: stopped.
- Recovery: root SSH on 2222 and `/base/bin/__root`; reboot restores stock 4.3.
