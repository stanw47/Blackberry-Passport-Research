# Session 89c — fake physical display; bootstrap reaches PackageManager

## Headline

The default-display blocker is fixed. `DisplayManagerService.onBootPhase(
PHASE_WAIT_FOR_DEFAULT_DISPLAY)` now completes, and `system_server` reaches:

```
SystemServerTiming: StartDisplayManager
SystemServerTiming: StartPackageManagerService
Watchdog: Pausing HandlerChecker: main thread for reason: packagemanagermain
PackageManagerTiming: create package manager
PackageManagerTiming: createSubComponents
PackageManagerTiming: addSharedUsers
PackageManagerTiming: get system config
PackageManagerTiming: loadFallbacks
PackageManagerTiming: read user settings
PackageManager: No settings file; creating initial state
PackageManager: Directories scanned as system partitions: [...]
```

## Fake physical display

`LocalDisplayAdapter` builds the default display from `SurfaceControl`:

- `getPhysicalDisplayIds()` → `long[]`
- `getPhysicalDisplayToken(id)` → `IBinder`
- `getDisplayInfo(token)` → `DisplayInfo`
- `getDisplayConfigs(token)` → `DisplayConfig[]`
- `getActiveConfig` / `getActiveColorMode`
- `getDesiredDisplayConfigSpecs`, `getDisplayColorModes`, `getHdrCapabilities`
- `getAutoLowLatencyModeSupport`, `getGameContentTypeSupport`
- brightness/power setters

All of these are overridden on `android/view/SurfaceControl` with JNI stubs
that call `FakeDisplay` (new class in `faketest.jar`):

- ids = `{0}`, token = a static `android.os.Binder`
- DisplayInfo: internal, density 320
- one DisplayConfig: 1280x720 @ 60 Hz, 320 dpi
- active config/color mode = 0, color modes `{COLOR_MODE_NATIVE}`
- HDR = null, brightness support = false, power/brightness setters no-ops

`FakeDisplay` is compiled against minimal `android.view.SurfaceControl` and
`android.view.Display` stubs (real classes at runtime).

## Other fixes on the way

- `Binder.clearCallingIdentity` → 0 and `restoreCallingIdentity` → no-op.
  Without this, `DisplayManagerGlobal` threw
  `IllegalStateException: Restoring bad calling ident`.
- `SystemProperties.native_find` → 0 added to the fake property natives
  (PMS `getDefaultDisplayMetrics`).
- `pm.dexopt.*` properties → `"verify"` so
  `PackageManagerServiceCompilerMapping.checkProperties` passes.
- Permission APEX jars extracted to `/accounts/devuser/a11art/perm/` and
  added to `SYSTEMSERVERCLASSPATH`
  (`framework-permission.jar`, `service-permission.jar`) for
  `com.android.permission.persistence.RuntimePermissionsPersistence`.
- `A11_MAX_EFD` increased 16 → 128 (PackageManager creates many loopers).
- `LightsService.setLight_native` stub added to the tiny
  `libandroid_servers.so`.

## Current blocker

PMS scans the system root and then crashes in ART while parsing the framework
APK:

```
SAFE sig=11 pc=<libart>+0037812a lr=<libart>+00367491
```

Symbolized:

```
Monitor::InflateThinLocked + 0x8e
mirror::Object::IdentityHashCode + 0x119
```

The Java stack involves core-oj (`java.util`/`String` paths) and
`PackageManagerService`. Restoring `framework-res.apk` in
`/accounts/devuser/a11art/root/framework` brings the crash back; removing it
makes PMS fail with `Failed to load frameworks package`, so the framework
package must be present.

## Next

1. Investigate the monitor-inflation crash while parsing `framework-res.apk`
   (possible object-header corruption or an ART interpreter/monitor issue).
2. Or replace the framework APK with a minimal `package="android"` APK so
   PMS can load the framework package without parsing the 10 MB resource APK
   (resources continue to come from `a11res.apk`).
3. Then continue past `StartPackageManagerService` to UserManager and the
   remaining bootstrap services.
