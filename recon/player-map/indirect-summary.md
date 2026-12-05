# Indirect calls / function-pointer tables

- ELFs scanned: **241**
- relocated pointer tables: **3964** (95388 entries; **648** vtable entries)
- register-indirect call sites (blx/bx reg): **13460**

A `blx rN` site cannot be resolved statically without dataflow; the
pointer tables give the actual dispatch targets for vtables and
function-pointer structs.

## Files with the most indirect dispatch

| file | tables | entries | blx/bx |
|---|---|---|---|
| `system/lib/libwebcore.so` | 2645 | 84197 | 519 |
| `system/lib/libchromium_net.so` | 352 | 2126 | 14 |
| `system/lib/libEGL.so` | 7 | 1654 | 0 |
| `system/lib/libLLVM.so` | 209 | 1265 | 9 |
| `system/lib/libhwui.so` | 125 | 1040 | 0 |
| `system/lib/libdvm.so` | 7 | 746 | 1093 |
| `system/lib/libicui18n_android.so` | 136 | 734 | 0 |
| `system/native/lib/libstlport.so` | 66 | 512 | 0 |
| `system/lib/libwilhelm.so` | 37 | 505 | 0 |
| `system/lib/libicuuc_android.so` | 79 | 449 | 0 |
| `system/lib/libskia.so` | 29 | 366 | 5207 |
| `system/lib/libcrypto.so` | 75 | 356 | 6 |
| `system/bin/drmserver` | 29 | 215 | 0 |
| `system/lib/libsqlite.so` | 22 | 192 | 1 |
| `system/lib/hw/bluetooth.default.so` | 9 | 139 | 0 |
| `system/lib/egl/libGLES_android.so` | 11 | 100 | 423 |
| `system/lib/libsonivox.so` | 5 | 56 | 203 |
| `system/bin/shrimp` | 6 | 46 | 0 |
| `system/native/lib/libc.so` | 9 | 46 | 146 |
| `system/bin/keystore` | 4 | 42 | 0 |
| `system/lib/libharfbuzz_ng.so` | 5 | 35 | 595 |
| `system/lib/libandroid_servers.so` | 3 | 33 | 0 |
| `system/lib/libbluetooth_jni.so` | 2 | 28 | 10 |
| `system/lib/libmedia.so` | 1 | 28 | 1 |
| `system/lib/soundfx/libaudiopreprocessing.so` | 5 | 27 | 1 |
