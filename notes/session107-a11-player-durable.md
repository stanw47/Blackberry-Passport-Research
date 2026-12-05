# A11 player durability fix - 2026-11-11 (session 107)

## Result

The single-process A11 player now **stays alive** after rendering SkyTube.
It reaches `handleResumeActivity`, sends a real 1440x1440 frame to
`a11dispd`, and remains idle in the A11 main looper instead of crashing in
libart.

Live evidence captured at 15:07 ICT:

```text
A11BRIDGE DIRECTLAUNCH handleLaunchActivity -> free.rm.skytube.gui.activities.MainActivity@1f4151e
A11BRIDGE DIRECTLAUNCH handleResumeActivity ok
A11BRIDGE DIRECTLAUNCH display view set free.rm.skytube.gui.activities.MainActivity
SkyTube_MainFragment: MAINFRAGMENT RESUMED 0
SkyTube_MainActivity: onResumeFragments Intent { act=android.intent.action.MAIN ... }
DISPLAY: sent frame to a11dispd n=1
```

```text
$ pidin ar | grep a11artprobe
97915002 /var/rootdata/a11art/a11artprobe player

$ pidin info
FreeMem:894MB/3072MB
```

Zero `SAFE sig=11` entries in the run log.

Frame:

```text
notes/a11-player-live-durable-2026-11-11.png
```

The image shows the real SkyTube toolbar and the `TRENDING (US)`, `FEED`,
`BOOKMARKS`, `DOWNLOADS` tabs on the 1440x1440 A11 display.

## Root cause of the post-render SIGSEGV

The crash was a null native entry point called through ART's generic JNI
trampoline:

```text
SAFE sig=11 pc=00000000 lr=libart.so+000d84df
LRDL libart.so+d84df          ; art_quick_generic_jni_trampoline
```

Two missing pieces caused it:

1. `java.lang.ref.Reference.getReferent()` / `clearReferent()` are
   `@FastNative` and had never been registered in the probe process.
   `ThreadLocal$ThreadLocalMap.expungeStaleEntries()` reached a null
   ArtMethod entry and jumped to pc=0.
2. The VectorDrawable JNI table came from the hwui stub / partial
   registration; the `A11_JNIPROBE` generic-JNI wrapper is required to
   keep unresolved VectorDrawable entries from being called as null
   function pointers.

## Fix

In `tools/a11-player/art/a11artprobe.c`,
`register_app_binder_natives()` now calls the real libart table:

```c
void (*rr)(void *) = (void (*)(void *))dlsym(
    RTLD_DEFAULT,
    "_ZN3art32register_java_lang_ref_ReferenceEP7_JNIEnv");
...
rr(env);
SAY("APPCHILD: java.lang.ref.Reference natives registered\n");
```

The player is launched with `A11_JNIPROBE=1` so the generic-JNI wrapper is
installed.  With both in place the run has remained alive with no SIGSEGV.

## Caveat

This is the **single-process player** path using the local A11 bridge
(`BINDEREMU`).  It is the proof/fallback path, not the real-binder
`system_server` path.  The real path is still being brought up and is not
yet installable in place.  The captured frame is the player's A11 output;
the physical Passport screen is still locked and needs the user to unlock
it for on-device verification.

## Device state

- Player: running, PID 97915002.
- `a11dispd`: running.
- Stock 4.3 core: stopped.
- Recovery unchanged: root SSH on 2222 and `/base/bin/__root`; a reboot
  restores stock 4.3.
