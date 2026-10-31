# Session 89b — installd was AIDL, and bootstrap reaches DisplayManager

## The socket detour was wrong

In this LineageOS 18.1 build `com.android.server.pm.Installer` uses the
**AIDL `android.os.IInstalld` binder via ServiceManager**, not the old
LocalSocket/installd protocol:

```java
IBinder binder = ServiceManager.getService("installd");
...
mInstalld = IInstalld.Stub.asInterface(binder);
```

The fake socket server was therefore never contacted. The fake installd is
now a Java binder registered in `FakeServiceManager`:

- `FakeInstalldBinder extends android.os.Binder`
- `onTransact` writes 512 zero bytes into the reply. AIDL reads that as
  "no exception" plus zero/null/empty values for int, long, String, array
  and parcelable returns.
- `FakeServiceManager.get()` registers it under `"installd"`.

Result: `Installer` stopped retrying and `startBootstrapServices` continued
to ActivityManager, PowerManager, Recovery, Lights, Sidekick and
DisplayManager.

## mallinfo self-resolution spin

`InitPowerManagement` hung in the WS1 shim. GDB showed `ws1_resolver` with
slot name `mallinfo`; the slot had been resolved to the shim's own
`mallinfo` stub, causing endless self-recursion. Added `a11_mallinfo`
(zero-filled 40-byte bionic struct via sret) and interposed it. This
unblocked `InitPowerManagement`, `StartRecoverySystemService`,
`StartLightsService`, `StartSidekickService` and `StartDisplayManager`.

## Display stack natives

- `register_android_view_SurfaceControl` is called through the
  AssetManager-relative offset (0xbf824 - 0xa4ad4) because the WS1 `dlsym`
  only resolves the original symbol set.
- `ColorSpace$Rgb.nativeCreate` is overridden to return a dummy non-null
  handle (0x1000) so `NativeAllocationRegistry` accepts it;
  `nativeGetNativeFinalizer` returns 0.
- `SurfaceControl.nativeGetCompositionDataspaces` is overridden to return a
  2-element zero int array (SRGB).
- `DisplayEventReceiver.nativeInit` returns 0 and
  `nativeScheduleVsync`/`nativeDispose` are no-ops, avoiding the absent
  SurfaceFlinger.

## Current blocker

`DisplayManagerService.onBootPhase` throws:

```
java.lang.RuntimeException: Timeout waiting for default display to be
initialized. DefaultDisplay=null
```

There is no SurfaceFlinger/physical display on the QNX side, so
`DisplayManagerService` never gets a default display. Next options:

1. Fake a physical display: return a synthetic display id/token from
   `SurfaceControl.nativeGetPhysicalDisplayIds`/token calls and let
   `DisplayManagerService` create a `LocalDisplayAdapter`/logical display.
2. Patch `DisplayManagerService` to skip the timeout and create a virtual
   display.
3. Continue with non-display services by reordering/skipping
   display-dependent boot phases.
