# Session 86 — loader-limit hypothesis rejected; device link lost

Date 2026-10-31. Follows session 85 (libandroid_runtime ENOMEM).

## Results before the device went offline

### 1. No cumulative loaded-object limit

160 synthetic libraries with unique SONAMEs were built (`out/synth/`) and
loaded in a single probe process:

```
ok=160 fail=0
DLOPEN ok libsynth159.so
```

So QNX does not fail at 160 loaded objects; the libandroid_runtime failure is
not a simple count/mapping cap.

### 2. The converter is verified at runtime

`libutils`' `init_array` is now relocated by the converted `DT_REL`:

```
RELRCHECK libutils.so base=22ad4000 off=150c0 val=22ae24d9
```

`0x22ae24d9 == base + 0xe4d9`.

### 3. The failure is a transitive HIDL library

With the 28 heavy dependencies stubbed, the real closure of
`libandroid_runtime.so` is **79 libraries** (78 deps + itself).  Loading the
78 deps in one process crashes immediately on the first one:

```
android.hardware.memtrack@1.0.so   (first dep; crash, no DLOPEN line)
```

`android.hardware.memtrack@1.0.so` also crashes when loaded alone:

```
rc=9, SAFE sig=11 pc=...dfa
```

It is not in `libandroid_runtime`'s direct NEEDED list (it comes via
`libmemtrack.so`), which is why the per-direct-NEEDED sweep missed it.

Next action when the device is back: stub (or fix) the transitive HIDL
hardware libraries (`android.hardware.memtrack@1.0.so` and neighbours), then
retry:

```
A11_DLOPEN=libandroid_runtime.so ./a11artprobe ldtest
```

and, if it loads, run with `A11_REGRUNTIME=1` so
`AndroidRuntime::startReg(env)` registers the real ApkAssets/AssetManager
natives.

## Device link lost

Mid-testing the Passport stopped answering on `169.254.0.1:4455`:

```
Test-NetConnection 169.254.0.1 -Port 4455  -> False
Connect.jar: "Connecting to target 169.254.0.1:4455" / "Connect timed out"
```

The host still enumerates `Ethernet 6 / BlackBerry Device` (169.254.0.2/30),
so the USB NIC is present but the QNX-side Connect service is not responding.
This may be a side effect of the runaway test loops (many short-lived probes)
or a device reboot. A device restart / reconnect and a fresh `Connect.jar`
tunnel are required to continue; this is outside what the host can do.

## Local artifacts

- `fix_android_relocs.py` — RELR-only support + dedicated PT_LOAD placement
  (verified: libutils init_array = base+0xe4d9)
- `make_stub_lib.py`, `stage_android_closure.py`, `out/stubs/` (28 stubs)
- `out/synth/` — 160 synthetic loader-limit stubs
- `out/runtime_deps.txt` — 78-library runtime dependency list
- notes/session85 for the preceding converter work
- Working-device state last verified: zygote → system_server →
  `ApkAssets.nativeGetStringBlock`; binder tests 18/18.
