# Appendix D - complete A11 player inventory

| Path | Kind | Bytes | Role | QNX/HW | 4.3 counterpart | Disposition | Notes |
|---|---|---|---|---|---|---|---|
| top/a11_boot.sh | script | 1006 | A11 integration script (a11_boot.sh) | A11 env/zygote/relay/staging | 4.3 restart/start/launch scripts; A11 parallel/on-demand | A11-INTEG |  |
| top/a11_incoming.sh | script | 726 | A11 integration script (a11_incoming.sh) | A11 env/zygote/relay/staging | 4.3 restart/start/launch scripts; A11 parallel/on-demand | A11-INTEG |  |
| top/a11_restore_43.sh | script | 765 | A11 integration script (a11_restore_43.sh) | A11 env/zygote/relay/staging | 4.3 restart/start/launch scripts; A11 parallel/on-demand | A11-INTEG |  |
| top/a11artprobe | file | 134212 | A11 runtime host (ART zygote/system_server) | QNX ldqnx/libc, liba11compat, /dev/binder | 4.3 app_process/zygote/system_server; not a stock-init drop-in | A11-CORE |  |
| top/a11boot_start.sh | script | 1241 | A11 integration script (a11boot_start.sh) | A11 env/zygote/relay/staging | 4.3 restart/start/launch scripts; A11 parallel/on-demand | A11-INTEG |  |
| top/a11dispd | file | 17496 | A11 display/input/player daemon | QNX Screen/input; shell card group; PPS control | 4.3 bootanimation/SurfaceFlinger/HWC/input; must join the shell group | A11-CORE | display/input gap |
| top/a11shell | file | 19082 | A11 alternative shell/navigator shim | QNX Screen/input; navigatorshell replacement | 4.3 navigatorshell; not used with stock shell; child overlay failed | A11-LEGACY | do not use for stock-shell path |
| top/android.hidl.base-V1.0-java.jar | jar | 11614 | A11 runtime jar/library (android.hidl.base-V1.0-java.jar) | ART/framework; binder/QNX for libart | 4.3 framework.jar/services.jar/ext/etc; libdvm/ART | A11-CORE |  |
| top/android.hidl.manager-V1.0-java.jar | jar | 27146 | A11 runtime jar/library (android.hidl.manager-V1.0-java.jar) | ART/framework; binder/QNX for libart | 4.3 framework.jar/services.jar/ext/etc; libdvm/ART | A11-CORE |  |
| top/android.net.ipsec.ike.jar | jar | 455181 | A11 runtime jar/library (android.net.ipsec.ike.jar) | ART/framework; binder/QNX for libart | 4.3 framework.jar/services.jar/ext/etc; libdvm/ART | A11-CORE |  |
| top/android.test.base.jar | jar | 30938 | A11 runtime jar/library (android.test.base.jar) | ART/framework; binder/QNX for libart | 4.3 framework.jar/services.jar/ext/etc; libdvm/ART | A11-CORE |  |
| top/android.test.mock.jar | jar | 188947 | A11 runtime jar/library (android.test.mock.jar) | ART/framework; binder/QNX for libart | 4.3 framework.jar/services.jar/ext/etc; libdvm/ART | A11-CORE |  |
| top/android.test.runner.jar | jar | 95254 | A11 runtime jar/library (android.test.runner.jar) | ART/framework; binder/QNX for libart | 4.3 framework.jar/services.jar/ext/etc; libdvm/ART | A11-CORE |  |
| top/conscrypt.jar | jar | 408922 | A11 runtime jar/library (conscrypt.jar) | ART/framework; binder/QNX for libart | 4.3 framework.jar/services.jar/ext/etc; libdvm/ART | A11-CORE |  |
| top/ethernet-service.jar | jar | 42186 | A11 runtime jar/library (ethernet-service.jar) | ART/framework; binder/QNX for libart | 4.3 framework.jar/services.jar/ext/etc; libdvm/ART | A11-CORE |  |
| top/ext.jar | jar | 2202098 | A11 runtime jar/library (ext.jar) | ART/framework; binder/QNX for libart | 4.3 framework.jar/services.jar/ext/etc; libdvm/ART | A11-CORE |  |
| top/faketest.jar | jar | 56093 | A11 runtime jar/library (faketest.jar) | ART/framework; binder/QNX for libart | 4.3 framework.jar/services.jar/ext/etc; libdvm/ART | A11-CORE |  |
| top/framework-atb-backward-compatibility.jar | jar | 890 | A11 runtime jar/library (framework-atb-backward-compatibility.jar) | ART/framework; binder/QNX for libart | 4.3 framework.jar/services.jar/ext/etc; libdvm/ART | A11-CORE |  |
| top/framework-statsd.jar | jar | 68614 | A11 runtime jar/library (framework-statsd.jar) | ART/framework; binder/QNX for libart | 4.3 framework.jar/services.jar/ext/etc; libdvm/ART | A11-CORE |  |
| top/framework-tethering.jar | jar | 54066 | A11 runtime jar/library (framework-tethering.jar) | ART/framework; binder/QNX for libart | 4.3 framework.jar/services.jar/ext/etc; libdvm/ART | A11-CORE |  |
| top/framework-wifi.jar | jar | 645930 | A11 runtime jar/library (framework-wifi.jar) | ART/framework; binder/QNX for libart | 4.3 framework.jar/services.jar/ext/etc; libdvm/ART | A11-CORE |  |
| top/framework.jar | jar | 27436673 | A11 runtime jar/library (framework.jar) | ART/framework; binder/QNX for libart | 4.3 framework.jar/services.jar/ext/etc; libdvm/ART | A11-CORE |  |
| top/ims-common.jar | jar | 242926 | A11 runtime jar/library (ims-common.jar) | ART/framework; binder/QNX for libart | 4.3 framework.jar/services.jar/ext/etc; libdvm/ART | A11-CORE |  |
| top/libart.so | so | 7160168 | A11 runtime jar/library (libart.so) | ART/framework; binder/QNX for libart | 4.3 framework.jar/services.jar/ext/etc; libdvm/ART | A11-CORE |  |
| top/org.apache.http.legacy.jar | jar | 450246 | A11 runtime jar/library (org.apache.http.legacy.jar) | ART/framework; binder/QNX for libart | 4.3 framework.jar/services.jar/ext/etc; libdvm/ART | A11-CORE |  |
| top/run_zygote.sh | script | 2983 | A11 integration script (run_zygote.sh) | A11 env/zygote/relay/staging | 4.3 restart/start/launch scripts; A11 parallel/on-demand | A11-INTEG |  |
| top/services.jar | jar | 17039056 | A11 runtime jar/library (services.jar) | ART/framework; binder/QNX for libart | 4.3 framework.jar/services.jar/ext/etc; libdvm/ART | A11-CORE |  |
| top/telephony-common.jar | jar | 3262014 | A11 runtime jar/library (telephony-common.jar) | ART/framework; binder/QNX for libart | 4.3 framework.jar/services.jar/ext/etc; libdvm/ART | A11-CORE |  |
| top/voip-common.jar | jar | 762630 | A11 runtime jar/library (voip-common.jar) | ART/framework; binder/QNX for libart | 4.3 framework.jar/services.jar/ext/etc; libdvm/ART | A11-CORE |  |
| top/androidlibs/android.frameworks.bufferhub@1.0.so | so | 108576 | A11 Android framework/system library (android.frameworks.bufferhub@1.0.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/android.hardware.cas.native@1.0.so | so | 73288 | A11 Android framework/system library (android.hardware.cas.native@1.0.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/android.hardware.cas@1.0.so | so | 204392 | A11 Android framework/system library (android.hardware.cas@1.0.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/android.hardware.common-V1-ndk_platform.so | so | 8232 | A11 Android framework/system library (android.hardware.common-V1-ndk_platform.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/android.hardware.configstore-utils.so | so | 8232 | A11 Android framework/system library (android.hardware.configstore-utils.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/android.hardware.configstore@1.0.so | so | 111992 | A11 Android framework/system library (android.hardware.configstore@1.0.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/android.hardware.configstore@1.1.so | so | 90920 | A11 Android framework/system library (android.hardware.configstore@1.1.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/android.hardware.drm@1.0.so | so | 337856 | A11 Android framework/system library (android.hardware.drm@1.0.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/android.hardware.drm@1.1.so | so | 222704 | A11 Android framework/system library (android.hardware.drm@1.1.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/android.hardware.drm@1.2.so | so | 338408 | A11 Android framework/system library (android.hardware.drm@1.2.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/android.hardware.drm@1.3.so | so | 123104 | A11 Android framework/system library (android.hardware.drm@1.3.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/android.hardware.graphics.allocator@2.0.so | so | 68872 | A11 Android framework/system library (android.hardware.graphics.allocator@2.0.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/android.hardware.graphics.allocator@3.0.so | so | 68872 | A11 Android framework/system library (android.hardware.graphics.allocator@3.0.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/android.hardware.graphics.allocator@4.0.so | so | 64560 | A11 Android framework/system library (android.hardware.graphics.allocator@4.0.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/android.hardware.graphics.bufferqueue@1.0.so | so | 188808 | A11 Android framework/system library (android.hardware.graphics.bufferqueue@1.0.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/android.hardware.graphics.bufferqueue@2.0.so | so | 167536 | A11 Android framework/system library (android.hardware.graphics.bufferqueue@2.0.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/android.hardware.graphics.common-V1-ndk_platform.so | so | 16504 | A11 Android framework/system library (android.hardware.graphics.common-V1-ndk_platform.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/android.hardware.graphics.common@1.0.so | so | 4120 | A11 Android framework/system library (android.hardware.graphics.common@1.0.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/android.hardware.graphics.common@1.1.so | so | 4120 | A11 Android framework/system library (android.hardware.graphics.common@1.1.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/android.hardware.graphics.common@1.2.so | so | 4120 | A11 Android framework/system library (android.hardware.graphics.common@1.2.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/android.hardware.graphics.mapper@2.0.so | so | 77424 | A11 Android framework/system library (android.hardware.graphics.mapper@2.0.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/android.hardware.graphics.mapper@2.1.so | so | 82104 | A11 Android framework/system library (android.hardware.graphics.mapper@2.1.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/android.hardware.graphics.mapper@3.0.so | so | 85984 | A11 Android framework/system library (android.hardware.graphics.mapper@3.0.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/android.hardware.graphics.mapper@4.0.so | so | 115712 | A11 Android framework/system library (android.hardware.graphics.mapper@4.0.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/android.hardware.media.bufferpool@2.0.so | so | 167032 | A11 Android framework/system library (android.hardware.media.bufferpool@2.0.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/android.hardware.media.c2@1.0.so | so | 459960 | A11 Android framework/system library (android.hardware.media.c2@1.0.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/android.hardware.media.c2@1.1.so | so | 151952 | A11 Android framework/system library (android.hardware.media.c2@1.1.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/android.hardware.media.omx@1.0.so | so | 364560 | A11 Android framework/system library (android.hardware.media.omx@1.0.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/android.hardware.media@1.0.so | so | 4120 | A11 Android framework/system library (android.hardware.media@1.0.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/android.hardware.memtrack@1.0.so | so | 64560 | A11 Android framework/system library (android.hardware.memtrack@1.0.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/android.hidl.allocator@1.0.so | so | 68872 | A11 Android framework/system library (android.hidl.allocator@1.0.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/android.hidl.memory.token@1.0.so | so | 64560 | A11 Android framework/system library (android.hidl.memory.token@1.0.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/android.hidl.memory@1.0.so | so | 108264 | A11 Android framework/system library (android.hidl.memory@1.0.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/android.hidl.safe_union@1.0.so | so | 4120 | A11 Android framework/system library (android.hidl.safe_union@1.0.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/android.hidl.token@1.0-utils.so | so | 12472 | A11 Android framework/system library (android.hidl.token@1.0-utils.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/android.hidl.token@1.0.so | so | 72848 | A11 Android framework/system library (android.hidl.token@1.0.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/android.system.suspend@1.0.so | so | 95744 | A11 Android framework/system library (android.system.suspend@1.0.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/capture_state_listener-aidl-V1-cpp.so | so | 22488 | A11 Android framework/system library (capture_state_listener-aidl-V1-cpp.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libEGL.so | so | 156080 | A11 Android framework/system library (libEGL.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libETC1.so | so | 12320 | A11 Android framework/system library (libETC1.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libGLESv1_CM.so | so | 24600 | A11 Android framework/system library (libGLESv1_CM.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libGLESv2.so | so | 69656 | A11 Android framework/system library (libGLESv2.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libGLESv3.so | so | 69656 | A11 Android framework/system library (libGLESv3.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libRScpp.so | so | 230232 | A11 Android framework/system library (libRScpp.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libSurfaceFlingerProp.so | so | 87416 | A11 Android framework/system library (libSurfaceFlingerProp.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libandroid_runtime.so | so | 1307424 | A11 Android framework/system library (libandroid_runtime.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libandroid_runtime_lazy.so | so | 8224 | A11 Android framework/system library (libandroid_runtime_lazy.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libandroid_servers.so | so | 551256 | A11 Android framework/system library (libandroid_servers.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libandroidfw.so | so | 339240 | A11 Android framework/system library (libandroidfw.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libandroidicu.so | so | 155712 | A11 Android framework/system library (libandroidicu.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libappfuse.so | so | 41112 | A11 Android framework/system library (libappfuse.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libaudioclient.so | so | 508864 | A11 Android framework/system library (libaudioclient.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libaudiofoundation.so | so | 59000 | A11 Android framework/system library (libaudiofoundation.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libaudiomanager.so | so | 17480 | A11 Android framework/system library (libaudiomanager.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libaudiopolicy.so | so | 16536 | A11 Android framework/system library (libaudiopolicy.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libaudioutils.so | so | 103104 | A11 Android framework/system library (libaudioutils.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libbacktrace.so | so | 118552 | A11 Android framework/system library (libbacktrace.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libbase.so | so | 176896 | A11 Android framework/system library (libbase.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libbinder.so | so | 509184 | A11 Android framework/system library (libbinder.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libbinder_ndk.so | so | 50544 | A11 Android framework/system library (libbinder_ndk.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libbpf.so | so | 30184 | A11 Android framework/system library (libbpf.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libbpf_android.so | so | 41360 | A11 Android framework/system library (libbpf_android.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libbufferhub.so | so | 45576 | A11 Android framework/system library (libbufferhub.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libbufferhubqueue.so | so | 86992 | A11 Android framework/system library (libbufferhubqueue.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libc++.so | so | 513464 | A11 Android framework/system library (libc++.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libcamera_client.so | so | 320536 | A11 Android framework/system library (libcamera_client.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libcamera_metadata.so | so | 40840 | A11 Android framework/system library (libcamera_metadata.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libcgrouprc.so | so | 12344 | A11 Android framework/system library (libcgrouprc.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libcodec2.so | so | 4120 | A11 Android framework/system library (libcodec2.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libcodec2_client.so | so | 108968 | A11 Android framework/system library (libcodec2_client.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libcodec2_hidl_client@1.0.so | so | 82176 | A11 Android framework/system library (libcodec2_hidl_client@1.0.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libcodec2_hidl_client@1.1.so | so | 4120 | A11 Android framework/system library (libcodec2_hidl_client@1.1.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libcodec2_vndk.so | so | 456544 | A11 Android framework/system library (libcodec2_vndk.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libcrypto.so | so | 860560 | A11 Android framework/system library (libcrypto.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libcutils.so | so | 54360 | A11 Android framework/system library (libcutils.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libdataloader.so | so | 49448 | A11 Android framework/system library (libdataloader.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libdatasource.so | so | 51888 | A11 Android framework/system library (libdatasource.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libdebuggerd_client.so | so | 33208 | A11 Android framework/system library (libdebuggerd_client.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libdexfile_support.so | so | 8320 | A11 Android framework/system library (libdexfile_support.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libdng_sdk.so | so | 587208 | A11 Android framework/system library (libdng_sdk.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libexpat.so | so | 100976 | A11 Android framework/system library (libexpat.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libfmq.so | so | 12336 | A11 Android framework/system library (libfmq.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libft2.so | so | 590336 | A11 Android framework/system library (libft2.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libgralloctypes.so | so | 53600 | A11 Android framework/system library (libgralloctypes.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libgraphicsenv.so | so | 43272 | A11 Android framework/system library (libgraphicsenv.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libgui.so | so | 798632 | A11 Android framework/system library (libgui.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libhardware.so | so | 8224 | A11 Android framework/system library (libhardware.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libhardware_legacy.so | so | 16440 | A11 Android framework/system library (libhardware_legacy.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libharfbuzz_ng.so | so | 721688 | A11 Android framework/system library (libharfbuzz_ng.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libheif.so | so | 26488 | A11 Android framework/system library (libheif.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libhidl-gen-utils.so | so | 41360 | A11 Android framework/system library (libhidl-gen-utils.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libhidlallocatorutils.so | so | 8224 | A11 Android framework/system library (libhidlallocatorutils.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libhidlbase.so | so | 580016 | A11 Android framework/system library (libhidlbase.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libhidlmemory.so | so | 16976 | A11 Android framework/system library (libhidlmemory.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libhwui.so | so | 6413072 | A11 Android framework/system library (libhwui.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libhwui_r.so | so | 6413072 | A11 Android framework/system library (libhwui_r.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libicui18n.so | so | 1864544 | A11 Android framework/system library (libicui18n.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libicuuc.so | so | 1352392 | A11 Android framework/system library (libicuuc.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libimg_utils.so | so | 60296 | A11 Android framework/system library (libimg_utils.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libincfs.so | so | 98832 | A11 Android framework/system library (libincfs.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libinput.so | so | 177208 | A11 Android framework/system library (libinput.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libion.so | so | 8224 | A11 Android framework/system library (libion.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libjpeg.so | so | 292448 | A11 Android framework/system library (libjpeg.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/liblog.so | so | 51048 | A11 Android framework/system library (liblog.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/liblzma.so | so | 110848 | A11 Android framework/system library (liblzma.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libmedia.so | so | 417888 | A11 Android framework/system library (libmedia.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libmedia_codeclist.so | so | 39664 | A11 Android framework/system library (libmedia_codeclist.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libmedia_helper.so | so | 73072 | A11 Android framework/system library (libmedia_helper.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libmedia_jni_utils.so | so | 8224 | A11 Android framework/system library (libmedia_jni_utils.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libmedia_omx.so | so | 126432 | A11 Android framework/system library (libmedia_omx.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libmedia_omx_client.so | so | 12624 | A11 Android framework/system library (libmedia_omx_client.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libmediadrm.so | so | 140712 | A11 Android framework/system library (libmediadrm.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libmediadrmmetrics_lite.so | so | 88192 | A11 Android framework/system library (libmediadrmmetrics_lite.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libmediametrics.so | so | 55776 | A11 Android framework/system library (libmediametrics.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libmediandk.so | so | 114072 | A11 Android framework/system library (libmediandk.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libmediandk_utils.so | so | 4128 | A11 Android framework/system library (libmediandk_utils.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libmediautils.so | so | 157680 | A11 Android framework/system library (libmediautils.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libmeminfo.so | so | 41392 | A11 Android framework/system library (libmeminfo.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libmemtrack.so | so | 12384 | A11 Android framework/system library (libmemtrack.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libmemunreachable.so | so | 143208 | A11 Android framework/system library (libmemunreachable.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libminikin.so | so | 131576 | A11 Android framework/system library (libminikin.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libnativebridge_lazy.so | so | 8216 | A11 Android framework/system library (libnativebridge_lazy.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libnativedisplay.so | so | 58632 | A11 Android framework/system library (libnativedisplay.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libnativehelper.so | so | 20528 | A11 Android framework/system library (libnativehelper.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libnativeloader_lazy.so | so | 8216 | A11 Android framework/system library (libnativeloader_lazy.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libnativewindow.so | so | 20528 | A11 Android framework/system library (libnativewindow.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libnblog.so | so | 145080 | A11 Android framework/system library (libnblog.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libnetd_client.so | so | 20568 | A11 Android framework/system library (libnetd_client.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libnetdbpf.so | so | 74568 | A11 Android framework/system library (libnetdbpf.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libnetdutils.so | so | 58176 | A11 Android framework/system library (libnetdutils.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libpackagelistparser.so | so | 8224 | A11 Android framework/system library (libpackagelistparser.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libpcre2.so | so | 266712 | A11 Android framework/system library (libpcre2.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libpdfium.so | so | 5103616 | A11 Android framework/system library (libpdfium.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libpdx_default_transport.so | so | 115960 | A11 Android framework/system library (libpdx_default_transport.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libpiex.so | so | 74640 | A11 Android framework/system library (libpiex.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libpng.so | so | 160008 | A11 Android framework/system library (libpng.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libprocessgroup.so | so | 186272 | A11 Android framework/system library (libprocessgroup.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libprocinfo.so | so | 12336 | A11 Android framework/system library (libprocinfo.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libprotobuf-cpp-lite.so | so | 354768 | A11 Android framework/system library (libprotobuf-cpp-lite.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libselinux.so | so | 74592 | A11 Android framework/system library (libselinux.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libsensor.so | so | 70576 | A11 Android framework/system library (libsensor.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libsfplugin_ccodec.so | so | 408600 | A11 Android framework/system library (libsfplugin_ccodec.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libsfplugin_ccodec_utils.so | so | 208328 | A11 Android framework/system library (libsfplugin_ccodec_utils.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libspeexresampler.so | so | 16576 | A11 Android framework/system library (libspeexresampler.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libsqlite.so | so | 884728 | A11 Android framework/system library (libsqlite.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libstagefright.so | so | 1072272 | A11 Android framework/system library (libstagefright.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libstagefright_bufferpool@2.0.1.so | so | 133952 | A11 Android framework/system library (libstagefright_bufferpool@2.0.1.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libstagefright_bufferqueue_helper.so | so | 62976 | A11 Android framework/system library (libstagefright_bufferqueue_helper.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libstagefright_codecbase.so | so | 20608 | A11 Android framework/system library (libstagefright_codecbase.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libstagefright_foundation.so | so | 129104 | A11 Android framework/system library (libstagefright_foundation.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libstagefright_framecapture_utils.so | so | 132608 | A11 Android framework/system library (libstagefright_framecapture_utils.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libstagefright_omx.so | so | 213992 | A11 Android framework/system library (libstagefright_omx.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libstagefright_omx_utils.so | so | 12536 | A11 Android framework/system library (libstagefright_omx_utils.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libstagefright_xmlparser.so | so | 73880 | A11 Android framework/system library (libstagefright_xmlparser.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libstatslog.so | so | 40992 | A11 Android framework/system library (libstatslog.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libstatspull.so | so | 190860 | A11 Android framework/system library (libstatspull.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libstatssocket.so | so | 11604 | A11 Android framework/system library (libstatssocket.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libsync.so | so | 8224 | A11 Android framework/system library (libsync.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libtimeinstate.so | so | 36928 | A11 Android framework/system library (libtimeinstate.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libtinyxml2.so | so | 54944 | A11 Android framework/system library (libtinyxml2.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libui.so | so | 226040 | A11 Android framework/system library (libui.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libunwindstack.so | so | 352040 | A11 Android framework/system library (libunwindstack.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libusbhost.so | so | 16424 | A11 Android framework/system library (libusbhost.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libutils.so | so | 87488 | A11 Android framework/system library (libutils.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libvibrator.so | so | 37000 | A11 Android framework/system library (libvibrator.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libvintf.so | so | 415840 | A11 Android framework/system library (libvintf.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libvndksupport.so | so | 8224 | A11 Android framework/system library (libvndksupport.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libvulkan.so | so | 118624 | A11 Android framework/system library (libvulkan.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libz.so | so | 90544 | A11 Android framework/system library (libz.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libziparchive.so | so | 44056 | A11 Android framework/system library (libziparchive.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/server_configurable_flags.so | so | 12352 | A11 Android framework/system library (server_configurable_flags.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/javalib/apache-xml.jar | jar | 1132283 | A11 runtime jar/library (apache-xml.jar) | ART/framework; binder/QNX for libart | 4.3 framework.jar/services.jar/ext/etc; libdvm/ART | A11-CORE |  |
| top/apexroot/com.android.art/javalib/boot-apache-xml.art | art | 12288 | A11 APEX core/ART payload (boot-apache-xml.art) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/javalib/boot-apache-xml.oat | oat | 29348 | A11 APEX core/ART payload (boot-apache-xml.oat) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/javalib/boot-apache-xml.vdex | vdex | 1229 | A11 APEX core/ART payload (boot-apache-xml.vdex) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/javalib/boot-bouncycastle.art | art | 90112 | A11 APEX core/ART payload (boot-bouncycastle.art) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/javalib/boot-bouncycastle.oat | oat | 119672 | A11 APEX core/ART payload (boot-bouncycastle.oat) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/javalib/boot-bouncycastle.vdex | vdex | 2043 | A11 APEX core/ART payload (boot-bouncycastle.vdex) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/javalib/boot-core-icu4j.art | art | 270336 | A11 APEX core/ART payload (boot-core-icu4j.art) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/javalib/boot-core-icu4j.oat | oat | 864824 | A11 APEX core/ART payload (boot-core-icu4j.oat) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/javalib/boot-core-icu4j.vdex | vdex | 2883 | A11 APEX core/ART payload (boot-core-icu4j.vdex) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/javalib/boot-core-libart.art | art | 114688 | A11 APEX core/ART payload (boot-core-libart.art) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/javalib/boot-core-libart.oat | oat | 352904 | A11 APEX core/ART payload (boot-core-libart.oat) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/javalib/boot-core-libart.vdex | vdex | 865 | A11 APEX core/ART payload (boot-core-libart.vdex) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/javalib/boot-ext.art | art | 90112 | A11 APEX core/ART payload (boot-ext.art) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/javalib/boot-ext.oat | oat | 108488 | A11 APEX core/ART payload (boot-ext.oat) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/javalib/boot-ext.vdex | vdex | 126 | A11 APEX core/ART payload (boot-ext.vdex) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/javalib/boot-framework-atb-backward-compatibility.art | art | 8192 | A11 APEX core/ART payload (boot-framework-atb-backward-compatibility.art) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/javalib/boot-framework-atb-backward-compatibility.oat | oat | 17056 | A11 APEX core/ART payload (boot-framework-atb-backward-compatibility.oat) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/javalib/boot-framework-atb-backward-compatibility.vdex | vdex | 41 | A11 APEX core/ART payload (boot-framework-atb-backward-compatibility.vdex) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/javalib/boot-framework.art | art | 3575808 | A11 APEX core/ART payload (boot-framework.art) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/javalib/boot-framework.oat | oat | 10121140 | A11 APEX core/ART payload (boot-framework.oat) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/javalib/boot-framework.vdex | vdex | 37848 | A11 APEX core/ART payload (boot-framework.vdex) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/javalib/boot-ims-common.art | art | 49152 | A11 APEX core/ART payload (boot-ims-common.art) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/javalib/boot-ims-common.oat | oat | 17056 | A11 APEX core/ART payload (boot-ims-common.oat) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/javalib/boot-ims-common.vdex | vdex | 159 | A11 APEX core/ART payload (boot-ims-common.vdex) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/javalib/boot-okhttp.art | art | 73728 | A11 APEX core/ART payload (boot-okhttp.art) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/javalib/boot-okhttp.oat | oat | 224824 | A11 APEX core/ART payload (boot-okhttp.oat) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/javalib/boot-okhttp.vdex | vdex | 395 | A11 APEX core/ART payload (boot-okhttp.vdex) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/javalib/boot-telephony-common.art | art | 462848 | A11 APEX core/ART payload (boot-telephony-common.art) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/javalib/boot-telephony-common.oat | oat | 41636 | A11 APEX core/ART payload (boot-telephony-common.oat) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/javalib/boot-telephony-common.vdex | vdex | 2815 | A11 APEX core/ART payload (boot-telephony-common.vdex) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/javalib/boot-voip-common.art | art | 180224 | A11 APEX core/ART payload (boot-voip-common.art) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/javalib/boot-voip-common.oat | oat | 33816 | A11 APEX core/ART payload (boot-voip-common.oat) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/javalib/boot-voip-common.vdex | vdex | 1109 | A11 APEX core/ART payload (boot-voip-common.vdex) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/javalib/boot.art | art | 765952 | A11 APEX core/ART payload (boot.art) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/javalib/boot.oat | oat | 2792064 | A11 APEX core/ART payload (boot.oat) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/javalib/boot.vdex | vdex | 7125 | A11 APEX core/ART payload (boot.vdex) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/javalib/bouncycastle.jar | jar | 1279638 | A11 runtime jar/library (bouncycastle.jar) | ART/framework; binder/QNX for libart | 4.3 framework.jar/services.jar/ext/etc; libdvm/ART | A11-CORE |  |
| top/apexroot/com.android.art/javalib/core-icu4j.jar | jar | 2324694 | A11 runtime jar/library (core-icu4j.jar) | ART/framework; binder/QNX for libart | 4.3 framework.jar/services.jar/ext/etc; libdvm/ART | A11-CORE |  |
| top/apexroot/com.android.art/javalib/core-libart.jar | jar | 610242 | A11 runtime jar/library (core-libart.jar) | ART/framework; binder/QNX for libart | 4.3 framework.jar/services.jar/ext/etc; libdvm/ART | A11-CORE |  |
| top/apexroot/com.android.art/javalib/core-oj.jar | jar | 4416822 | A11 runtime jar/library (core-oj.jar) | ART/framework; binder/QNX for libart | 4.3 framework.jar/services.jar/ext/etc; libdvm/ART | A11-CORE |  |
| top/apexroot/com.android.art/javalib/okhttp.jar | jar | 374966 | A11 runtime jar/library (okhttp.jar) | ART/framework; binder/QNX for libart | 4.3 framework.jar/services.jar/ext/etc; libdvm/ART | A11-CORE |  |
| top/apexroot/com.android.art/javalib/arm/boot-apache-xml.art | art | 12288 | A11 APEX core/ART payload (boot-apache-xml.art) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/javalib/arm/boot-apache-xml.oat | oat | 29348 | A11 APEX core/ART payload (boot-apache-xml.oat) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/javalib/arm/boot-apache-xml.vdex | vdex | 1229 | A11 APEX core/ART payload (boot-apache-xml.vdex) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/javalib/arm/boot-bouncycastle.art | art | 90112 | A11 APEX core/ART payload (boot-bouncycastle.art) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/javalib/arm/boot-bouncycastle.oat | oat | 119672 | A11 APEX core/ART payload (boot-bouncycastle.oat) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/javalib/arm/boot-bouncycastle.vdex | vdex | 2043 | A11 APEX core/ART payload (boot-bouncycastle.vdex) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/javalib/arm/boot-core-icu4j.art | art | 270336 | A11 APEX core/ART payload (boot-core-icu4j.art) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/javalib/arm/boot-core-icu4j.oat | oat | 864824 | A11 APEX core/ART payload (boot-core-icu4j.oat) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/javalib/arm/boot-core-icu4j.vdex | vdex | 2883 | A11 APEX core/ART payload (boot-core-icu4j.vdex) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/javalib/arm/boot-core-libart.art | art | 114688 | A11 APEX core/ART payload (boot-core-libart.art) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/javalib/arm/boot-core-libart.oat | oat | 352904 | A11 APEX core/ART payload (boot-core-libart.oat) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/javalib/arm/boot-core-libart.vdex | vdex | 865 | A11 APEX core/ART payload (boot-core-libart.vdex) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/javalib/arm/boot-ext.art | art | 90112 | A11 APEX core/ART payload (boot-ext.art) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/javalib/arm/boot-ext.oat | oat | 108488 | A11 APEX core/ART payload (boot-ext.oat) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/javalib/arm/boot-ext.vdex | vdex | 126 | A11 APEX core/ART payload (boot-ext.vdex) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/javalib/arm/boot-framework-atb-backward-compatibility.art | art | 8192 | A11 APEX core/ART payload (boot-framework-atb-backward-compatibility.art) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/javalib/arm/boot-framework-atb-backward-compatibility.oat | oat | 17056 | A11 APEX core/ART payload (boot-framework-atb-backward-compatibility.oat) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/javalib/arm/boot-framework-atb-backward-compatibility.vdex | vdex | 41 | A11 APEX core/ART payload (boot-framework-atb-backward-compatibility.vdex) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/javalib/arm/boot-framework.art | art | 3575808 | A11 APEX core/ART payload (boot-framework.art) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/javalib/arm/boot-framework.oat | oat | 10121140 | A11 APEX core/ART payload (boot-framework.oat) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/javalib/arm/boot-framework.vdex | vdex | 37848 | A11 APEX core/ART payload (boot-framework.vdex) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/javalib/arm/boot-ims-common.art | art | 49152 | A11 APEX core/ART payload (boot-ims-common.art) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/javalib/arm/boot-ims-common.oat | oat | 17056 | A11 APEX core/ART payload (boot-ims-common.oat) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/javalib/arm/boot-ims-common.vdex | vdex | 159 | A11 APEX core/ART payload (boot-ims-common.vdex) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/javalib/arm/boot-okhttp.art | art | 73728 | A11 APEX core/ART payload (boot-okhttp.art) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/javalib/arm/boot-okhttp.oat | oat | 224824 | A11 APEX core/ART payload (boot-okhttp.oat) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/javalib/arm/boot-okhttp.vdex | vdex | 395 | A11 APEX core/ART payload (boot-okhttp.vdex) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/javalib/arm/boot-telephony-common.art | art | 462848 | A11 APEX core/ART payload (boot-telephony-common.art) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/javalib/arm/boot-telephony-common.oat | oat | 41636 | A11 APEX core/ART payload (boot-telephony-common.oat) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/javalib/arm/boot-telephony-common.vdex | vdex | 2815 | A11 APEX core/ART payload (boot-telephony-common.vdex) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/javalib/arm/boot-voip-common.art | art | 180224 | A11 APEX core/ART payload (boot-voip-common.art) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/javalib/arm/boot-voip-common.oat | oat | 33816 | A11 APEX core/ART payload (boot-voip-common.oat) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/javalib/arm/boot-voip-common.vdex | vdex | 1109 | A11 APEX core/ART payload (boot-voip-common.vdex) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/javalib/arm/boot.art | art | 765952 | A11 APEX core/ART payload (boot.art) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/javalib/arm/boot.oat | oat | 2792064 | A11 APEX core/ART payload (boot.oat) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/javalib/arm/boot.vdex | vdex | 7125 | A11 APEX core/ART payload (boot.vdex) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/lib/libart.so | so | 7160168 | A11 APEX core/ART payload (libart.so) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/lib/libartbase.so | so | 468944 | A11 APEX core/ART payload (libartbase.so) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/libs/ld-android.so | so | 1684 | A11 ART/runtime library (ld-android.so) | QNX loader/libc; ART | 4.3 libdvm/libbcc/ART; A11-specific | A11-CORE |  |
| top/libs/libandroid_servers.so | so | 32912 | A11 ART/runtime library (libandroid_servers.so) | QNX loader/libc; ART | 4.3 libdvm/libbcc/ART; A11-specific | A11-CORE |  |
| top/libs/libandroidio.so | so | 8240 | A11 ART/runtime library (libandroidio.so) | QNX loader/libc; ART | 4.3 libdvm/libbcc/ART; A11-specific | A11-CORE |  |
| top/libs/libart.so | so | 7160168 | A11 ART/runtime library (libart.so) | QNX loader/libc; ART | 4.3 libdvm/libbcc/ART; A11-specific | A11-CORE |  |
| top/libs/libartbase.so | so | 468944 | A11 ART/runtime library (libartbase.so) | QNX loader/libc; ART | 4.3 libdvm/libbcc/ART; A11-specific | A11-CORE |  |
| top/libs/libartpalette-system.so | so | 12344 | A11 ART/runtime library (libartpalette-system.so) | QNX loader/libc; ART | 4.3 libdvm/libbcc/ART; A11-specific | A11-CORE |  |
| top/libs/libartpalette.so | so | 8216 | A11 ART/runtime library (libartpalette.so) | QNX loader/libc; ART | 4.3 libdvm/libbcc/ART; A11-specific | A11-CORE |  |
| top/libs/libbacktrace.so | so | 118552 | A11 ART/runtime library (libbacktrace.so) | QNX loader/libc; ART | 4.3 libdvm/libbcc/ART; A11-specific | A11-CORE |  |
| top/libs/libbase.so | so | 176896 | A11 ART/runtime library (libbase.so) | QNX loader/libc; ART | 4.3 libdvm/libbcc/ART; A11-specific | A11-CORE |  |
| top/libs/libc++.so | so | 513464 | A11 ART/runtime library (libc++.so) | QNX loader/libc; ART | 4.3 libdvm/libbcc/ART; A11-specific | A11-CORE |  |
| top/libs/libcgrouprc.so | so | 12344 | A11 ART/runtime library (libcgrouprc.so) | QNX loader/libc; ART | 4.3 libdvm/libbcc/ART; A11-specific | A11-CORE |  |
| top/libs/libcrypto.so | so | 860560 | A11 ART/runtime library (libcrypto.so) | QNX loader/libc; ART | 4.3 libdvm/libbcc/ART; A11-specific | A11-CORE |  |
| top/libs/libcutils.so | so | 54360 | A11 ART/runtime library (libcutils.so) | QNX loader/libc; ART | 4.3 libdvm/libbcc/ART; A11-specific | A11-CORE |  |
| top/libs/libdexfile.so | so | 290144 | A11 ART/runtime library (libdexfile.so) | QNX loader/libc; ART | 4.3 libdvm/libbcc/ART; A11-specific | A11-CORE |  |
| top/libs/libdexfile.so.orig | so | 290144 | A11 ART/runtime library (libdexfile.so.orig) | QNX loader/libc; ART | 4.3 libdvm/libbcc/ART; A11-specific | A11-CORE |  |
| top/libs/libdexfile_external.so | so | 16488 | A11 ART/runtime library (libdexfile_external.so) | QNX loader/libc; ART | 4.3 libdvm/libbcc/ART; A11-specific | A11-CORE |  |
| top/libs/libdexfile_support.so | so | 8320 | A11 ART/runtime library (libdexfile_support.so) | QNX loader/libc; ART | 4.3 libdvm/libbcc/ART; A11-specific | A11-CORE |  |
| top/libs/libdl.so | so | 5696 | A11 ART/runtime library (libdl.so) | QNX loader/libc; ART | 4.3 libdvm/libbcc/ART; A11-specific | A11-CORE |  |
| top/libs/libdl_android.so | so | 3380 | A11 ART/runtime library (libdl_android.so) | QNX loader/libc; ART | 4.3 libdvm/libbcc/ART; A11-specific | A11-CORE |  |
| top/libs/libexpat.so | so | 100976 | A11 ART/runtime library (libexpat.so) | QNX loader/libc; ART | 4.3 libdvm/libbcc/ART; A11-specific | A11-CORE |  |
| top/libs/libicu_jni.so | so | 38176 | A11 ART/runtime library (libicu_jni.so) | QNX loader/libc; ART | 4.3 libdvm/libbcc/ART; A11-specific | A11-CORE |  |
| top/libs/libicui18n.so | so | 1864544 | A11 ART/runtime library (libicui18n.so) | QNX loader/libc; ART | 4.3 libdvm/libbcc/ART; A11-specific | A11-CORE |  |
| top/libs/libicuuc.so | so | 1352392 | A11 ART/runtime library (libicuuc.so) | QNX loader/libc; ART | 4.3 libdvm/libbcc/ART; A11-specific | A11-CORE |  |
| top/libs/libjavacore.so | so | 178864 | A11 ART/runtime library (libjavacore.so) | QNX loader/libc; ART | 4.3 libdvm/libbcc/ART; A11-specific | A11-CORE |  |
| top/libs/libjavacrypto.so | so | 232624 | A11 ART/runtime library (libjavacrypto.so) | QNX loader/libc; ART | 4.3 libdvm/libbcc/ART; A11-specific | A11-CORE |  |
| top/libs/liblog.so | so | 51048 | A11 ART/runtime library (liblog.so) | QNX loader/libc; ART | 4.3 libdvm/libbcc/ART; A11-specific | A11-CORE |  |
| top/libs/liblzma.so | so | 110848 | A11 ART/runtime library (liblzma.so) | QNX loader/libc; ART | 4.3 libdvm/libbcc/ART; A11-specific | A11-CORE |  |
| top/libs/libm.so | so | 124224 | A11 ART/runtime library (libm.so) | QNX loader/libc; ART | 4.3 libdvm/libbcc/ART; A11-specific | A11-CORE |  |
| top/libs/libnativebridge.so | so | 12352 | A11 ART/runtime library (libnativebridge.so) | QNX loader/libc; ART | 4.3 libdvm/libbcc/ART; A11-specific | A11-CORE |  |
| top/libs/libnativehelper.so | so | 20528 | A11 ART/runtime library (libnativehelper.so) | QNX loader/libc; ART | 4.3 libdvm/libbcc/ART; A11-specific | A11-CORE |  |
| top/libs/libnativeloader.so | so | 149304 | A11 ART/runtime library (libnativeloader.so) | QNX loader/libc; ART | 4.3 libdvm/libbcc/ART; A11-specific | A11-CORE |  |
| top/libs/libopenjdk.so | so | 161392 | A11 ART/runtime library (libopenjdk.so) | QNX loader/libc; ART | 4.3 libdvm/libbcc/ART; A11-specific | A11-CORE |  |
| top/libs/libopenjdkjvm.so | so | 28760 | A11 ART/runtime library (libopenjdkjvm.so) | QNX loader/libc; ART | 4.3 libdvm/libbcc/ART; A11-specific | A11-CORE |  |
| top/libs/libprocessgroup.so | so | 186272 | A11 ART/runtime library (libprocessgroup.so) | QNX loader/libc; ART | 4.3 libdvm/libbcc/ART; A11-specific | A11-CORE |  |
| top/libs/libprofile.so | so | 229944 | A11 ART/runtime library (libprofile.so) | QNX loader/libc; ART | 4.3 libdvm/libbcc/ART; A11-specific | A11-CORE |  |
| top/libs/libsigchain.so | so | 16416 | A11 ART/runtime library (libsigchain.so) | QNX loader/libc; ART | 4.3 libdvm/libbcc/ART; A11-specific | A11-CORE |  |
| top/libs/libssl.so | so | 236672 | A11 ART/runtime library (libssl.so) | QNX loader/libc; ART | 4.3 libdvm/libbcc/ART; A11-specific | A11-CORE |  |
| top/libs/libtombstoned_client.so | so | 16432 | A11 ART/runtime library (libtombstoned_client.so) | QNX loader/libc; ART | 4.3 libdvm/libbcc/ART; A11-specific | A11-CORE |  |
| top/libs/libunwindstack.so | so | 352040 | A11 ART/runtime library (libunwindstack.so) | QNX loader/libc; ART | 4.3 libdvm/libbcc/ART; A11-specific | A11-CORE |  |
| top/libs/libz.so | so | 90544 | A11 ART/runtime library (libz.so) | QNX loader/libc; ART | 4.3 libdvm/libbcc/ART; A11-specific | A11-CORE |  |
| top/libs/libziparchive.so | so | 45600 | A11 ART/runtime library (libziparchive.so) | QNX loader/libc; ART | 4.3 libdvm/libbcc/ART; A11-specific | A11-CORE |  |
| top/perm/framework-permission.jar | jar | 874 | A11 runtime jar/library (framework-permission.jar) | ART/framework; binder/QNX for libart | 4.3 framework.jar/services.jar/ext/etc; libdvm/ART | A11-CORE |  |
| top/perm/service-permission.jar | jar | 13778 | A11 runtime jar/library (service-permission.jar) | ART/framework; binder/QNX for libart | 4.3 framework.jar/services.jar/ext/etc; libdvm/ART | A11-CORE |  |
| top/servlibs/android.frameworks.bufferhub@1.0.so | so | 108576 | A11 system_server/service library (android.frameworks.bufferhub@1.0.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.frameworks.schedulerservice@1.0.so | so | 64440 | A11 system_server/service library (android.frameworks.schedulerservice@1.0.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.frameworks.sensorservice@1.0.so | so | 192352 | A11 system_server/service library (android.frameworks.sensorservice@1.0.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.frameworks.stats@1.0.so | so | 102248 | A11 system_server/service library (android.frameworks.stats@1.0.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.hardware.audio.common@2.0.so | so | 8224 | A11 system_server/service library (android.hardware.audio.common@2.0.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.hardware.broadcastradio@1.0.so | so | 217584 | A11 system_server/service library (android.hardware.broadcastradio@1.0.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.hardware.broadcastradio@1.1.so | so | 253248 | A11 system_server/service library (android.hardware.broadcastradio@1.1.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.hardware.cas.native@1.0.so | so | 73288 | A11 system_server/service library (android.hardware.cas.native@1.0.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.hardware.cas@1.0.so | so | 204392 | A11 system_server/service library (android.hardware.cas@1.0.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.hardware.common-V1-ndk_platform.so | so | 8232 | A11 system_server/service library (android.hardware.common-V1-ndk_platform.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.hardware.configstore-utils.so | so | 8232 | A11 system_server/service library (android.hardware.configstore-utils.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.hardware.configstore@1.0.so | so | 111992 | A11 system_server/service library (android.hardware.configstore@1.0.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.hardware.configstore@1.1.so | so | 90920 | A11 system_server/service library (android.hardware.configstore@1.1.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.hardware.contexthub@1.0.so | so | 133248 | A11 system_server/service library (android.hardware.contexthub@1.0.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.hardware.drm@1.0.so | so | 337856 | A11 system_server/service library (android.hardware.drm@1.0.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.hardware.drm@1.1.so | so | 222704 | A11 system_server/service library (android.hardware.drm@1.1.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.hardware.drm@1.2.so | so | 338408 | A11 system_server/service library (android.hardware.drm@1.2.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.hardware.drm@1.3.so | so | 123104 | A11 system_server/service library (android.hardware.drm@1.3.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.hardware.gnss.measurement_corrections@1.0.so | so | 103928 | A11 system_server/service library (android.hardware.gnss.measurement_corrections@1.0.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.hardware.gnss.measurement_corrections@1.1.so | so | 73056 | A11 system_server/service library (android.hardware.gnss.measurement_corrections@1.1.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.hardware.gnss.visibility_control@1.0.so | so | 103976 | A11 system_server/service library (android.hardware.gnss.visibility_control@1.0.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.hardware.gnss@1.0.so | so | 834048 | A11 system_server/service library (android.hardware.gnss@1.0.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.hardware.gnss@1.1.so | so | 279920 | A11 system_server/service library (android.hardware.gnss@1.1.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.hardware.gnss@2.0.so | so | 567424 | A11 system_server/service library (android.hardware.gnss@2.0.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.hardware.gnss@2.1.so | so | 431000 | A11 system_server/service library (android.hardware.gnss@2.1.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.hardware.graphics.allocator@2.0.so | so | 68872 | A11 system_server/service library (android.hardware.graphics.allocator@2.0.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.hardware.graphics.allocator@3.0.so | so | 68872 | A11 system_server/service library (android.hardware.graphics.allocator@3.0.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.hardware.graphics.allocator@4.0.so | so | 64560 | A11 system_server/service library (android.hardware.graphics.allocator@4.0.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.hardware.graphics.bufferqueue@1.0.so | so | 188808 | A11 system_server/service library (android.hardware.graphics.bufferqueue@1.0.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.hardware.graphics.bufferqueue@2.0.so | so | 167536 | A11 system_server/service library (android.hardware.graphics.bufferqueue@2.0.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.hardware.graphics.common-V1-ndk_platform.so | so | 16504 | A11 system_server/service library (android.hardware.graphics.common-V1-ndk_platform.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.hardware.graphics.common@1.0.so | so | 4120 | A11 system_server/service library (android.hardware.graphics.common@1.0.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.hardware.graphics.common@1.1.so | so | 4120 | A11 system_server/service library (android.hardware.graphics.common@1.1.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.hardware.graphics.common@1.2.so | so | 4120 | A11 system_server/service library (android.hardware.graphics.common@1.2.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.hardware.graphics.mapper@2.0.so | so | 77424 | A11 system_server/service library (android.hardware.graphics.mapper@2.0.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.hardware.graphics.mapper@2.1.so | so | 82104 | A11 system_server/service library (android.hardware.graphics.mapper@2.1.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.hardware.graphics.mapper@3.0.so | so | 85984 | A11 system_server/service library (android.hardware.graphics.mapper@3.0.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.hardware.graphics.mapper@4.0.so | so | 115712 | A11 system_server/service library (android.hardware.graphics.mapper@4.0.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.hardware.input.classifier@1.0.so | so | 68584 | A11 system_server/service library (android.hardware.input.classifier@1.0.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.hardware.input.common@1.0.so | so | 8224 | A11 system_server/service library (android.hardware.input.common@1.0.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.hardware.ir@1.0.so | so | 64608 | A11 system_server/service library (android.hardware.ir@1.0.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.hardware.keymaster@3.0.so | so | 128184 | A11 system_server/service library (android.hardware.keymaster@3.0.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.hardware.keymaster@4.0.so | so | 153624 | A11 system_server/service library (android.hardware.keymaster@4.0.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.hardware.keymaster@4.1.so | so | 103648 | A11 system_server/service library (android.hardware.keymaster@4.1.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.hardware.light@2.0.so | so | 64608 | A11 system_server/service library (android.hardware.light@2.0.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.hardware.media.bufferpool@2.0.so | so | 167032 | A11 system_server/service library (android.hardware.media.bufferpool@2.0.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.hardware.media.c2@1.0.so | so | 459960 | A11 system_server/service library (android.hardware.media.c2@1.0.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.hardware.media.c2@1.1.so | so | 151952 | A11 system_server/service library (android.hardware.media.c2@1.1.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.hardware.media.omx@1.0.so | so | 364560 | A11 system_server/service library (android.hardware.media.omx@1.0.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.hardware.media@1.0.so | so | 4120 | A11 system_server/service library (android.hardware.media@1.0.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.hardware.memtrack@1.0.so | so | 64560 | A11 system_server/service library (android.hardware.memtrack@1.0.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.hardware.power-V1-cpp.so | so | 26864 | A11 system_server/service library (android.hardware.power-V1-cpp.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.hardware.power.stats@1.0.so | so | 90216 | A11 system_server/service library (android.hardware.power.stats@1.0.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.hardware.power@1.0.so | so | 72896 | A11 system_server/service library (android.hardware.power@1.0.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.hardware.power@1.1.so | so | 77608 | A11 system_server/service library (android.hardware.power@1.1.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.hardware.sensors@1.0.so | so | 94168 | A11 system_server/service library (android.hardware.sensors@1.0.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.hardware.sensors@2.0.so | so | 133648 | A11 system_server/service library (android.hardware.sensors@2.0.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.hardware.sensors@2.1.so | so | 130512 | A11 system_server/service library (android.hardware.sensors@2.1.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.hardware.thermal@1.0.so | so | 73184 | A11 system_server/service library (android.hardware.thermal@1.0.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.hardware.tv.cec@1.0.so | so | 133576 | A11 system_server/service library (android.hardware.tv.cec@1.0.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.hardware.tv.input@1.0.so | so | 104360 | A11 system_server/service library (android.hardware.tv.input@1.0.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.hardware.vibrator-V1-cpp.so | so | 50096 | A11 system_server/service library (android.hardware.vibrator-V1-cpp.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.hardware.vibrator@1.0.so | so | 72944 | A11 system_server/service library (android.hardware.vibrator@1.0.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.hardware.vibrator@1.1.so | so | 73472 | A11 system_server/service library (android.hardware.vibrator@1.1.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.hardware.vibrator@1.2.so | so | 78112 | A11 system_server/service library (android.hardware.vibrator@1.2.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.hardware.vibrator@1.3.so | so | 91056 | A11 system_server/service library (android.hardware.vibrator@1.3.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.hardware.vr@1.0.so | so | 60344 | A11 system_server/service library (android.hardware.vr@1.0.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.hidl.allocator@1.0.so | so | 68872 | A11 system_server/service library (android.hidl.allocator@1.0.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.hidl.memory.token@1.0.so | so | 64560 | A11 system_server/service library (android.hidl.memory.token@1.0.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.hidl.memory@1.0.so | so | 108264 | A11 system_server/service library (android.hidl.memory@1.0.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.hidl.safe_union@1.0.so | so | 4120 | A11 system_server/service library (android.hidl.safe_union@1.0.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.hidl.token@1.0-utils.so | so | 12472 | A11 system_server/service library (android.hidl.token@1.0-utils.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.hidl.token@1.0.so | so | 72848 | A11 system_server/service library (android.hidl.token@1.0.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.system.suspend@1.0.so | so | 95744 | A11 system_server/service library (android.system.suspend@1.0.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/capture_state_listener-aidl-V1-cpp.so | so | 22488 | A11 system_server/service library (capture_state_listener-aidl-V1-cpp.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libEGL.so | so | 156080 | A11 system_server/service library (libEGL.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libETC1.so | so | 12320 | A11 system_server/service library (libETC1.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libGLESv1_CM.so | so | 24600 | A11 system_server/service library (libGLESv1_CM.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libGLESv2.so | so | 69656 | A11 system_server/service library (libGLESv2.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libGLESv3.so | so | 69656 | A11 system_server/service library (libGLESv3.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libRScpp.so | so | 230232 | A11 system_server/service library (libRScpp.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libSurfaceFlingerProp.so | so | 87416 | A11 system_server/service library (libSurfaceFlingerProp.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libadb_pairing_connection.so | so | 1552 | A11 system_server/service library (libadb_pairing_connection.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libadb_pairing_server.so | so | 1764 | A11 system_server/service library (libadb_pairing_server.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libandroid_runtime.so | so | 1307424 | A11 system_server/service library (libandroid_runtime.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libandroid_runtime_lazy.so | so | 8224 | A11 system_server/service library (libandroid_runtime_lazy.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libandroid_servers.so | so | 580304 | A11 system_server/service library (libandroid_servers.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libandroidfw.so | so | 339240 | A11 system_server/service library (libandroidfw.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libandroidicu.so | so | 155712 | A11 system_server/service library (libandroidicu.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libappfuse.so | so | 41112 | A11 system_server/service library (libappfuse.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libasyncio.so | so | 4120 | A11 system_server/service library (libasyncio.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libaudioclient.so | so | 508864 | A11 system_server/service library (libaudioclient.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libaudiofoundation.so | so | 59000 | A11 system_server/service library (libaudiofoundation.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libaudiomanager.so | so | 17480 | A11 system_server/service library (libaudiomanager.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libaudiopolicy.so | so | 16536 | A11 system_server/service library (libaudiopolicy.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libaudioutils.so | so | 103104 | A11 system_server/service library (libaudioutils.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libbacktrace.so | so | 118552 | A11 system_server/service library (libbacktrace.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libbase.so | so | 176896 | A11 system_server/service library (libbase.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libbfqio.so | so | 8224 | A11 system_server/service library (libbfqio.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libbinder.so | so | 509184 | A11 system_server/service library (libbinder.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libbinder_ndk.so | so | 50544 | A11 system_server/service library (libbinder_ndk.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libbpf.so | so | 30184 | A11 system_server/service library (libbpf.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libbpf_android.so | so | 41360 | A11 system_server/service library (libbpf_android.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libbufferhub.so | so | 45576 | A11 system_server/service library (libbufferhub.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libbufferhubqueue.so | so | 86992 | A11 system_server/service library (libbufferhubqueue.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libc++.so | so | 513464 | A11 system_server/service library (libc++.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libcamera_client.so | so | 320536 | A11 system_server/service library (libcamera_client.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libcamera_metadata.so | so | 40840 | A11 system_server/service library (libcamera_metadata.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libcap.so | so | 12632 | A11 system_server/service library (libcap.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libcgrouprc.so | so | 12344 | A11 system_server/service library (libcgrouprc.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libcodec2.so | so | 4120 | A11 system_server/service library (libcodec2.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libcodec2_client.so | so | 108968 | A11 system_server/service library (libcodec2_client.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libcodec2_hidl_client@1.0.so | so | 82176 | A11 system_server/service library (libcodec2_hidl_client@1.0.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libcodec2_hidl_client@1.1.so | so | 4120 | A11 system_server/service library (libcodec2_hidl_client@1.1.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libcodec2_vndk.so | so | 456544 | A11 system_server/service library (libcodec2_vndk.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libcrypto.so | so | 860560 | A11 system_server/service library (libcrypto.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libcutils.so | so | 54360 | A11 system_server/service library (libcutils.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libdataloader.so | so | 49448 | A11 system_server/service library (libdataloader.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libdatasource.so | so | 51888 | A11 system_server/service library (libdatasource.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libdebuggerd_client.so | so | 33208 | A11 system_server/service library (libdebuggerd_client.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libdexfile_support.so | so | 8320 | A11 system_server/service library (libdexfile_support.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libdl_android.so | so | 1540 | A11 system_server/service library (libdl_android.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libdng_sdk.so | so | 587208 | A11 system_server/service library (libdng_sdk.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libexpat.so | so | 100976 | A11 system_server/service library (libexpat.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libfmq.so | so | 12336 | A11 system_server/service library (libfmq.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libft2.so | so | 590336 | A11 system_server/service library (libft2.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libgralloctypes.so | so | 53600 | A11 system_server/service library (libgralloctypes.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libgraphicsenv.so | so | 43272 | A11 system_server/service library (libgraphicsenv.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libgui.so | so | 798632 | A11 system_server/service library (libgui.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libhardware.so | so | 8224 | A11 system_server/service library (libhardware.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libhardware_legacy.so | so | 16440 | A11 system_server/service library (libhardware_legacy.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libharfbuzz_ng.so | so | 721688 | A11 system_server/service library (libharfbuzz_ng.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libheif.so | so | 26488 | A11 system_server/service library (libheif.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libhidl-gen-utils.so | so | 41360 | A11 system_server/service library (libhidl-gen-utils.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libhidlallocatorutils.so | so | 8224 | A11 system_server/service library (libhidlallocatorutils.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libhidlbase.so | so | 580016 | A11 system_server/service library (libhidlbase.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libhidlmemory.so | so | 16976 | A11 system_server/service library (libhidlmemory.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libhwui.so | so | 6413072 | A11 system_server/service library (libhwui.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libicui18n.so | so | 1864544 | A11 system_server/service library (libicui18n.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libicuuc.so | so | 1352392 | A11 system_server/service library (libicuuc.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libimg_utils.so | so | 60296 | A11 system_server/service library (libimg_utils.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libincfs.so | so | 98832 | A11 system_server/service library (libincfs.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libinput.so | so | 177208 | A11 system_server/service library (libinput.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libinputflinger.so | so | 245984 | A11 system_server/service library (libinputflinger.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libinputflinger_base.so | so | 25288 | A11 system_server/service library (libinputflinger_base.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libinputreader.so | so | 234552 | A11 system_server/service library (libinputreader.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libinputreporter.so | so | 8416 | A11 system_server/service library (libinputreporter.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libinputservice.so | so | 54784 | A11 system_server/service library (libinputservice.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libion.so | so | 8224 | A11 system_server/service library (libion.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libjpeg.so | so | 292448 | A11 system_server/service library (libjpeg.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libkeymaster4_1support.so | so | 94016 | A11 system_server/service library (libkeymaster4_1support.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libkeymaster4support.so | so | 70840 | A11 system_server/service library (libkeymaster4support.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libkeystore-attestation-application-id.so | so | 44144 | A11 system_server/service library (libkeystore-attestation-application-id.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libkeystore_aidl.so | so | 128384 | A11 system_server/service library (libkeystore_aidl.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libkeystore_binder.so | so | 84016 | A11 system_server/service library (libkeystore_binder.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libkeystore_parcelables.so | so | 20792 | A11 system_server/service library (libkeystore_parcelables.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/liblog.so | so | 51048 | A11 system_server/service library (liblog.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/liblzma.so | so | 110848 | A11 system_server/service library (liblzma.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libmedia.so | so | 417888 | A11 system_server/service library (libmedia.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libmedia_codeclist.so | so | 39664 | A11 system_server/service library (libmedia_codeclist.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libmedia_helper.so | so | 73072 | A11 system_server/service library (libmedia_helper.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libmedia_jni_utils.so | so | 8224 | A11 system_server/service library (libmedia_jni_utils.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libmedia_omx.so | so | 126432 | A11 system_server/service library (libmedia_omx.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libmedia_omx_client.so | so | 12624 | A11 system_server/service library (libmedia_omx_client.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libmediadrm.so | so | 140712 | A11 system_server/service library (libmediadrm.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libmediadrmmetrics_lite.so | so | 88192 | A11 system_server/service library (libmediadrmmetrics_lite.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libmediametrics.so | so | 55776 | A11 system_server/service library (libmediametrics.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libmediandk.so | so | 114072 | A11 system_server/service library (libmediandk.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libmediandk_utils.so | so | 4128 | A11 system_server/service library (libmediandk_utils.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libmediautils.so | so | 157680 | A11 system_server/service library (libmediautils.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libmeminfo.so | so | 41392 | A11 system_server/service library (libmeminfo.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libmemtrack.so | so | 12384 | A11 system_server/service library (libmemtrack.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libmemunreachable.so | so | 143208 | A11 system_server/service library (libmemunreachable.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libminikin.so | so | 131576 | A11 system_server/service library (libminikin.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libmtp.so | so | 142976 | A11 system_server/service library (libmtp.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libnativebridge_lazy.so | so | 8216 | A11 system_server/service library (libnativebridge_lazy.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libnativedisplay.so | so | 58632 | A11 system_server/service library (libnativedisplay.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libnativehelper.so | so | 20528 | A11 system_server/service library (libnativehelper.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libnativeloader_lazy.so | so | 8216 | A11 system_server/service library (libnativeloader_lazy.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libnativewindow.so | so | 20528 | A11 system_server/service library (libnativewindow.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libnblog.so | so | 145080 | A11 system_server/service library (libnblog.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libnetd_client.so | so | 20568 | A11 system_server/service library (libnetd_client.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libnetdbpf.so | so | 74568 | A11 system_server/service library (libnetdbpf.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libnetdutils.so | so | 58176 | A11 system_server/service library (libnetdutils.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libnetutils.so | so | 24680 | A11 system_server/service library (libnetutils.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libpackagelistparser.so | so | 8224 | A11 system_server/service library (libpackagelistparser.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libpcre2.so | so | 266712 | A11 system_server/service library (libpcre2.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libpdfium.so | so | 5103616 | A11 system_server/service library (libpdfium.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libpdx_default_transport.so | so | 115960 | A11 system_server/service library (libpdx_default_transport.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libpiex.so | so | 74640 | A11 system_server/service library (libpiex.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libpng.so | so | 160008 | A11 system_server/service library (libpng.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libprocessgroup.so | so | 186272 | A11 system_server/service library (libprocessgroup.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libprocinfo.so | so | 12336 | A11 system_server/service library (libprocinfo.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libprotobuf-cpp-lite.so | so | 354768 | A11 system_server/service library (libprotobuf-cpp-lite.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libprotoutil.so | so | 33640 | A11 system_server/service library (libprotoutil.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libpsi.so | so | 8240 | A11 system_server/service library (libpsi.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libschedulerservicehidl.so | so | 12848 | A11 system_server/service library (libschedulerservicehidl.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libselinux.so | so | 74592 | A11 system_server/service library (libselinux.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libsensor.so | so | 70576 | A11 system_server/service library (libsensor.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libsensorprivacy.so | so | 36904 | A11 system_server/service library (libsensorprivacy.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libsensorservice.so | so | 187648 | A11 system_server/service library (libsensorservice.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libsensorservicehidl.so | so | 42880 | A11 system_server/service library (libsensorservicehidl.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libsfplugin_ccodec.so | so | 408600 | A11 system_server/service library (libsfplugin_ccodec.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libsfplugin_ccodec_utils.so | so | 208328 | A11 system_server/service library (libsfplugin_ccodec_utils.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libspeexresampler.so | so | 16576 | A11 system_server/service library (libspeexresampler.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libsqlite.so | so | 884728 | A11 system_server/service library (libsqlite.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libstagefright.so | so | 1072272 | A11 system_server/service library (libstagefright.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libstagefright_bufferpool@2.0.1.so | so | 133952 | A11 system_server/service library (libstagefright_bufferpool@2.0.1.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libstagefright_bufferqueue_helper.so | so | 62976 | A11 system_server/service library (libstagefright_bufferqueue_helper.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libstagefright_codecbase.so | so | 20608 | A11 system_server/service library (libstagefright_codecbase.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libstagefright_foundation.so | so | 129104 | A11 system_server/service library (libstagefright_foundation.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libstagefright_framecapture_utils.so | so | 132608 | A11 system_server/service library (libstagefright_framecapture_utils.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libstagefright_omx.so | so | 213992 | A11 system_server/service library (libstagefright_omx.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libstagefright_omx_utils.so | so | 12536 | A11 system_server/service library (libstagefright_omx_utils.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libstagefright_xmlparser.so | so | 73880 | A11 system_server/service library (libstagefright_xmlparser.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libstatshidl.so | so | 17088 | A11 system_server/service library (libstatshidl.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libstatslog.so | so | 40992 | A11 system_server/service library (libstatslog.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libstatspull.so | so | 190860 | A11 system_server/service library (libstatspull.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libstatssocket.so | so | 11604 | A11 system_server/service library (libstatssocket.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libsync.so | so | 8224 | A11 system_server/service library (libsync.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libtimeinstate.so | so | 36928 | A11 system_server/service library (libtimeinstate.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libtinyalsa.so | so | 24968 | A11 system_server/service library (libtinyalsa.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libtinyxml2.so | so | 54944 | A11 system_server/service library (libtinyxml2.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libui.so | so | 226040 | A11 system_server/service library (libui.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libunwindstack.so | so | 352040 | A11 system_server/service library (libunwindstack.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libusbhost.so | so | 16424 | A11 system_server/service library (libusbhost.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libutils.so | so | 87488 | A11 system_server/service library (libutils.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libvibrator.so | so | 37000 | A11 system_server/service library (libvibrator.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libvintf.so | so | 415840 | A11 system_server/service library (libvintf.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libvndksupport.so | so | 8224 | A11 system_server/service library (libvndksupport.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libvulkan.so | so | 118624 | A11 system_server/service library (libvulkan.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libz.so | so | 90544 | A11 system_server/service library (libz.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libziparchive.so | so | 45600 | A11 system_server/service library (libziparchive.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/server_configurable_flags.so | so | 12352 | A11 system_server/service library (server_configurable_flags.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/service.incremental.so | so | 764424 | A11 system_server/service library (service.incremental.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/suspend_control_aidl_interface-V1-cpp.so | so | 36960 | A11 system_server/service library (suspend_control_aidl_interface-V1-cpp.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/vendor.lineage.power-V1-cpp.so | so | 22656 | A11 system_server/service library (vendor.lineage.power-V1-cpp.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/vendor.lineage.power@1.0.so | so | 2584 | A11 system_server/service library (vendor.lineage.power@1.0.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/shim/liba11compat.so | so | 81324 | A11 QNX/bionic compat shim (liba11compat.so) | QNX libc/libbinder/libscreen; mmap/exec boundary | 4.3 libbionic.so + QNX native libs; A11-specific | A11-CORE | pathtrust/mmap boundary |
| top/shim/libc.so | so | 271776 | A11 QNX/bionic compat shim (libc.so) | QNX libc/libbinder/libscreen; mmap/exec boundary | 4.3 libbionic.so + QNX native libs; A11-specific | A11-CORE | pathtrust/mmap boundary |
| top/shim/libc.so.orig | so | 271776 | A11 QNX/bionic compat shim (libc.so.orig) | QNX libc/libbinder/libscreen; mmap/exec boundary | 4.3 libbionic.so + QNX native libs; A11-specific | A11-CORE | pathtrust/mmap boundary |
| top/shim/libqnxbind.so | so | 58480 | A11 QNX/bionic compat shim (libqnxbind.so) | QNX libc/libbinder/libscreen; mmap/exec boundary | 4.3 libbionic.so + QNX native libs; A11-specific | A11-CORE | pathtrust/mmap boundary |
| top/stubs/android.hardware.memtrack@1.0.so | so | 26644 | A11 HAL/EGL/GLES/media stub (android.hardware.memtrack@1.0.so) | QNX HAL/screen/audio/camera | 4.3 HAL modules; stubs only, not device implementations | A11-GAP | hardware behavior gap |
| top/stubs/libEGL.so | so | 28852 | A11 HAL/EGL/GLES/media stub (libEGL.so) | QNX HAL/screen/audio/camera | 4.3 HAL modules; stubs only, not device implementations | A11-GAP | hardware behavior gap |
| top/stubs/libGLESv1_CM.so | so | 54048 | A11 HAL/EGL/GLES/media stub (libGLESv1_CM.so) | QNX HAL/screen/audio/camera | 4.3 HAL modules; stubs only, not device implementations | A11-GAP | hardware behavior gap |
| top/stubs/libGLESv2.so | so | 172760 | A11 HAL/EGL/GLES/media stub (libGLESv2.so) | QNX HAL/screen/audio/camera | 4.3 HAL modules; stubs only, not device implementations | A11-GAP | hardware behavior gap |
| top/stubs/libGLESv3.so | so | 172760 | A11 HAL/EGL/GLES/media stub (libGLESv3.so) | QNX HAL/screen/audio/camera | 4.3 HAL modules; stubs only, not device implementations | A11-GAP | hardware behavior gap |
| top/stubs/libandroid_servers.so | so | 32912 | A11 HAL/EGL/GLES/media stub (libandroid_servers.so) | QNX HAL/screen/audio/camera | 4.3 HAL modules; stubs only, not device implementations | A11-GAP | hardware behavior gap |
| top/stubs/libappfuse.so | so | 18708 | A11 HAL/EGL/GLES/media stub (libappfuse.so) | QNX HAL/screen/audio/camera | 4.3 HAL modules; stubs only, not device implementations | A11-GAP | hardware behavior gap |
| top/stubs/libaudioclient.so | so | 281480 | A11 HAL/EGL/GLES/media stub (libaudioclient.so) | QNX HAL/screen/audio/camera | 4.3 HAL modules; stubs only, not device implementations | A11-GAP | hardware behavior gap |
| top/stubs/libaudiofoundation.so | so | 35880 | A11 HAL/EGL/GLES/media stub (libaudiofoundation.so) | QNX HAL/screen/audio/camera | 4.3 HAL modules; stubs only, not device implementations | A11-GAP | hardware behavior gap |
| top/stubs/libaudiopolicy.so | so | 8324 | A11 HAL/EGL/GLES/media stub (libaudiopolicy.so) | QNX HAL/screen/audio/camera | 4.3 HAL modules; stubs only, not device implementations | A11-GAP | hardware behavior gap |
| top/stubs/libbpf.so | so | 8544 | A11 HAL/EGL/GLES/media stub (libbpf.so) | QNX HAL/screen/audio/camera | 4.3 HAL modules; stubs only, not device implementations | A11-GAP | hardware behavior gap |
| top/stubs/libbpf_android.so | so | 4120 | A11 HAL/EGL/GLES/media stub (libbpf_android.so) | QNX HAL/screen/audio/camera | 4.3 HAL modules; stubs only, not device implementations | A11-GAP | hardware behavior gap |
| top/stubs/libcamera_client.so | so | 265300 | A11 HAL/EGL/GLES/media stub (libcamera_client.so) | QNX HAL/screen/audio/camera | 4.3 HAL modules; stubs only, not device implementations | A11-GAP | hardware behavior gap |
| top/stubs/libcamera_metadata.so | so | 12004 | A11 HAL/EGL/GLES/media stub (libcamera_metadata.so) | QNX HAL/screen/audio/camera | 4.3 HAL modules; stubs only, not device implementations | A11-GAP | hardware behavior gap |
| top/stubs/libcodec2_client.so | so | 30492 | A11 HAL/EGL/GLES/media stub (libcodec2_client.so) | QNX HAL/screen/audio/camera | 4.3 HAL modules; stubs only, not device implementations | A11-GAP | hardware behavior gap |
| top/stubs/libdataloader.so | so | 8392 | A11 HAL/EGL/GLES/media stub (libdataloader.so) | QNX HAL/screen/audio/camera | 4.3 HAL modules; stubs only, not device implementations | A11-GAP | hardware behavior gap |
| top/stubs/libdebuggerd_client.so | so | 6124 | A11 HAL/EGL/GLES/media stub (libdebuggerd_client.so) | QNX HAL/screen/audio/camera | 4.3 HAL modules; stubs only, not device implementations | A11-GAP | hardware behavior gap |
| top/stubs/libgui.so | so | 537680 | A11 HAL/EGL/GLES/media stub (libgui.so) | QNX HAL/screen/audio/camera | 4.3 HAL modules; stubs only, not device implementations | A11-GAP | hardware behavior gap |
| top/stubs/libhardware_legacy.so | so | 5852 | A11 HAL/EGL/GLES/media stub (libhardware_legacy.so) | QNX HAL/screen/audio/camera | 4.3 HAL modules; stubs only, not device implementations | A11-GAP | hardware behavior gap |
| top/stubs/libhidlbase.so | so | 388352 | A11 HAL/EGL/GLES/media stub (libhidlbase.so) | QNX HAL/screen/audio/camera | 4.3 HAL modules; stubs only, not device implementations | A11-GAP | hardware behavior gap |
| top/stubs/libhwui.so | so | 965380 | A11 HAL/EGL/GLES/media stub (libhwui.so) | QNX HAL/screen/audio/camera | 4.3 HAL modules; stubs only, not device implementations | A11-GAP | hardware behavior gap |
| top/stubs/libincfs.so | so | 49108 | A11 HAL/EGL/GLES/media stub (libincfs.so) | QNX HAL/screen/audio/camera | 4.3 HAL modules; stubs only, not device implementations | A11-GAP | hardware behavior gap |
| top/stubs/libinput.so | so | 177208 | A11 HAL/EGL/GLES/media stub (libinput.so) | QNX HAL/screen/audio/camera | 4.3 HAL modules; stubs only, not device implementations | A11-GAP | hardware behavior gap |
| top/stubs/libmedia.so | so | 307232 | A11 HAL/EGL/GLES/media stub (libmedia.so) | QNX HAL/screen/audio/camera | 4.3 HAL modules; stubs only, not device implementations | A11-GAP | hardware behavior gap |
| top/stubs/libmedia_helper.so | so | 61352 | A11 HAL/EGL/GLES/media stub (libmedia_helper.so) | QNX HAL/screen/audio/camera | 4.3 HAL modules; stubs only, not device implementations | A11-GAP | hardware behavior gap |
| top/stubs/libmediametrics.so | so | 23164 | A11 HAL/EGL/GLES/media stub (libmediametrics.so) | QNX HAL/screen/audio/camera | 4.3 HAL modules; stubs only, not device implementations | A11-GAP | hardware behavior gap |
| top/stubs/libmediandk.so | so | 47724 | A11 HAL/EGL/GLES/media stub (libmediandk.so) | QNX HAL/screen/audio/camera | 4.3 HAL modules; stubs only, not device implementations | A11-GAP | hardware behavior gap |
| top/stubs/libmeminfo.so | so | 17468 | A11 HAL/EGL/GLES/media stub (libmeminfo.so) | QNX HAL/screen/audio/camera | 4.3 HAL modules; stubs only, not device implementations | A11-GAP | hardware behavior gap |
| top/stubs/libmemtrack.so | so | 3492 | A11 HAL/EGL/GLES/media stub (libmemtrack.so) | QNX HAL/screen/audio/camera | 4.3 HAL modules; stubs only, not device implementations | A11-GAP | hardware behavior gap |
| top/stubs/libmemunreachable.so | so | 3484 | A11 HAL/EGL/GLES/media stub (libmemunreachable.so) | QNX HAL/screen/audio/camera | 4.3 HAL modules; stubs only, not device implementations | A11-GAP | hardware behavior gap |
| top/stubs/libnativewindow.so | so | 16192 | A11 HAL/EGL/GLES/media stub (libnativewindow.so) | QNX HAL/screen/audio/camera | 4.3 HAL modules; stubs only, not device implementations | A11-GAP | hardware behavior gap |
| top/stubs/libnetd_client.so | so | 8204 | A11 HAL/EGL/GLES/media stub (libnetd_client.so) | QNX HAL/screen/audio/camera | 4.3 HAL modules; stubs only, not device implementations | A11-GAP | hardware behavior gap |
| top/stubs/libnetdbpf.so | so | 12056 | A11 HAL/EGL/GLES/media stub (libnetdbpf.so) | QNX HAL/screen/audio/camera | 4.3 HAL modules; stubs only, not device implementations | A11-GAP | hardware behavior gap |
| top/stubs/libnetdutils.so | so | 24460 | A11 HAL/EGL/GLES/media stub (libnetdutils.so) | QNX HAL/screen/audio/camera | 4.3 HAL modules; stubs only, not device implementations | A11-GAP | hardware behavior gap |
| top/stubs/libpackagelistparser.so | so | 1932 | A11 HAL/EGL/GLES/media stub (libpackagelistparser.so) | QNX HAL/screen/audio/camera | 4.3 HAL modules; stubs only, not device implementations | A11-GAP | hardware behavior gap |
| top/stubs/libpdfium.so | so | 3244 | A11 HAL/EGL/GLES/media stub (libpdfium.so) | QNX HAL/screen/audio/camera | 4.3 HAL modules; stubs only, not device implementations | A11-GAP | hardware behavior gap |
| top/stubs/libprocinfo.so | so | 3144 | A11 HAL/EGL/GLES/media stub (libprocinfo.so) | QNX HAL/screen/audio/camera | 4.3 HAL modules; stubs only, not device implementations | A11-GAP | hardware behavior gap |
| top/stubs/libselinux.so | so | 10800 | A11 HAL/EGL/GLES/media stub (libselinux.so) | QNX HAL/screen/audio/camera | 4.3 HAL modules; stubs only, not device implementations | A11-GAP | hardware behavior gap |
| top/stubs/libstagefright.so | so | 628628 | A11 HAL/EGL/GLES/media stub (libstagefright.so) | QNX HAL/screen/audio/camera | 4.3 HAL modules; stubs only, not device implementations | A11-GAP | hardware behavior gap |
| top/stubs/libstagefright_foundation.so | so | 113240 | A11 HAL/EGL/GLES/media stub (libstagefright_foundation.so) | QNX HAL/screen/audio/camera | 4.3 HAL modules; stubs only, not device implementations | A11-GAP | hardware behavior gap |
| top/stubs/libstagefright_omx.so | so | 127948 | A11 HAL/EGL/GLES/media stub (libstagefright_omx.so) | QNX HAL/screen/audio/camera | 4.3 HAL modules; stubs only, not device implementations | A11-GAP | hardware behavior gap |
| top/stubs/libstats_jni.so | so | 8248 | A11 HAL/EGL/GLES/media stub (libstats_jni.so) | QNX HAL/screen/audio/camera | 4.3 HAL modules; stubs only, not device implementations | A11-GAP | hardware behavior gap |
| top/stubs/libstatslog.so | so | 51612 | A11 HAL/EGL/GLES/media stub (libstatslog.so) | QNX HAL/screen/audio/camera | 4.3 HAL modules; stubs only, not device implementations | A11-GAP | hardware behavior gap |
| top/stubs/libstatspull.so | so | 102292 | A11 HAL/EGL/GLES/media stub (libstatspull.so) | QNX HAL/screen/audio/camera | 4.3 HAL modules; stubs only, not device implementations | A11-GAP | hardware behavior gap |
| top/stubs/libstatssocket.so | so | 6860 | A11 HAL/EGL/GLES/media stub (libstatssocket.so) | QNX HAL/screen/audio/camera | 4.3 HAL modules; stubs only, not device implementations | A11-GAP | hardware behavior gap |
| top/stubs/libui.so | so | 162732 | A11 HAL/EGL/GLES/media stub (libui.so) | QNX HAL/screen/audio/camera | 4.3 HAL modules; stubs only, not device implementations | A11-GAP | hardware behavior gap |
| top/stubs/libvintf.so | so | 168704 | A11 HAL/EGL/GLES/media stub (libvintf.so) | QNX HAL/screen/audio/camera | 4.3 HAL modules; stubs only, not device implementations | A11-GAP | hardware behavior gap |
| top/stubs/libvulkan.so | so | 40076 | A11 HAL/EGL/GLES/media stub (libvulkan.so) | QNX HAL/screen/audio/camera | 4.3 HAL modules; stubs only, not device implementations | A11-GAP | hardware behavior gap |
| top/stubs/server_configurable_flags.so | so | 2252 | A11 HAL/EGL/GLES/media stub (server_configurable_flags.so) | QNX HAL/screen/audio/camera | 4.3 HAL modules; stubs only, not device implementations | A11-GAP | hardware behavior gap |
| top/syslib/libandroidfw.so | so | 339240 | A11 system bridge library (libandroidfw.so) | QNX binder/utils/cutils/log | 4.3 libbinder/libutils/libcutils/liblog; do not overwrite stock 4.3 daemon libs | A11-CORE | QNX daemon ABI conflict |
| top/syslib/libbase.so | so | 176896 | A11 system bridge library (libbase.so) | QNX binder/utils/cutils/log | 4.3 libbinder/libutils/libcutils/liblog; do not overwrite stock 4.3 daemon libs | A11-CORE | QNX daemon ABI conflict |
| top/syslib/libbinder.so | so | 509184 | A11 system bridge library (libbinder.so) | QNX binder/utils/cutils/log | 4.3 libbinder/libutils/libcutils/liblog; do not overwrite stock 4.3 daemon libs | A11-CORE | QNX daemon ABI conflict |
| top/syslib/libc++.so | so | 513464 | A11 system bridge library (libc++.so) | QNX binder/utils/cutils/log | 4.3 libbinder/libutils/libcutils/liblog; do not overwrite stock 4.3 daemon libs | A11-CORE | QNX daemon ABI conflict |
| top/syslib/libcgrouprc.so | so | 12344 | A11 system bridge library (libcgrouprc.so) | QNX binder/utils/cutils/log | 4.3 libbinder/libutils/libcutils/liblog; do not overwrite stock 4.3 daemon libs | A11-CORE | QNX daemon ABI conflict |
| top/syslib/libcutils.so | so | 54360 | A11 system bridge library (libcutils.so) | QNX binder/utils/cutils/log | 4.3 libbinder/libutils/libcutils/liblog; do not overwrite stock 4.3 daemon libs | A11-CORE | QNX daemon ABI conflict |
| top/syslib/libexpat.so | so | 99040 | A11 system bridge library (libexpat.so) | QNX binder/utils/cutils/log | 4.3 libbinder/libutils/libcutils/liblog; do not overwrite stock 4.3 daemon libs | A11-CORE | QNX daemon ABI conflict |
| top/syslib/liblog.so | so | 51048 | A11 system bridge library (liblog.so) | QNX binder/utils/cutils/log | 4.3 libbinder/libutils/libcutils/liblog; do not overwrite stock 4.3 daemon libs | A11-CORE | QNX daemon ABI conflict |
| top/syslib/libpng.so | so | 157932 | A11 system bridge library (libpng.so) | QNX binder/utils/cutils/log | 4.3 libbinder/libutils/libcutils/liblog; do not overwrite stock 4.3 daemon libs | A11-CORE | QNX daemon ABI conflict |
| top/syslib/libprocessgroup.so | so | 186272 | A11 system bridge library (libprocessgroup.so) | QNX binder/utils/cutils/log | 4.3 libbinder/libutils/libcutils/liblog; do not overwrite stock 4.3 daemon libs | A11-CORE | QNX daemon ABI conflict |
| top/syslib/libutils.so | so | 87488 | A11 system bridge library (libutils.so) | QNX binder/utils/cutils/log | 4.3 libbinder/libutils/libcutils/liblog; do not overwrite stock 4.3 daemon libs | A11-CORE | QNX daemon ABI conflict |
| top/syslib/libutils_fixed.so | so | 84352 | A11 system bridge library (libutils_fixed.so) | QNX binder/utils/cutils/log | 4.3 libbinder/libutils/libcutils/liblog; do not overwrite stock 4.3 daemon libs | A11-CORE | QNX daemon ABI conflict |
| top/syslib/libutils_noinit.so | so | 84152 | A11 system bridge library (libutils_noinit.so) | QNX binder/utils/cutils/log | 4.3 libbinder/libutils/libcutils/liblog; do not overwrite stock 4.3 daemon libs | A11-CORE | QNX daemon ABI conflict |
| top/syslib/libvndksupport.so | so | 8224 | A11 system bridge library (libvndksupport.so) | QNX binder/utils/cutils/log | 4.3 libbinder/libutils/libcutils/liblog; do not overwrite stock 4.3 daemon libs | A11-CORE | QNX daemon ABI conflict |
| top/syslib/libz.so | so | 90544 | A11 system bridge library (libz.so) | QNX binder/utils/cutils/log | 4.3 libbinder/libutils/libcutils/liblog; do not overwrite stock 4.3 daemon libs | A11-CORE | QNX daemon ABI conflict |
| top/syslib/libziparchive.so | so | 45600 | A11 system bridge library (libziparchive.so) | QNX binder/utils/cutils/log | 4.3 libbinder/libutils/libcutils/liblog; do not overwrite stock 4.3 daemon libs | A11-CORE | QNX daemon ABI conflict |
| root/app/A11Home/A11Home.apk | apk | 8631 | A11 system app (A11Home.apk) | Android app/PM; QNX player data | 4.3 system app; A11 lean app set | A11-CORE |  |
| root/app/A11Home/A11Home.apk.old | file | 8631 | A11 Home APK backup (.old) | Android app/PM | legacy copy; not needed | A11-LEGACY | delete/ignore |
| root/app/CertInstaller/CertInstaller.apk | apk | 566254 | A11 system app (CertInstaller.apk) | Android app/PM; QNX player data | 4.3 system app; A11 lean app set | A11-CORE |  |
| root/app/ExtShared/ExtShared.apk | apk | 12702 | A11 system app (ExtShared.apk) | Android app/PM; QNX player data | 4.3 system app; A11 lean app set | A11-CORE |  |
| root/app/KeyChain/KeyChain.apk | apk | 148094 | A11 system app (KeyChain.apk) | Android app/PM; QNX player data | 4.3 system app; A11 lean app set | A11-CORE |  |
| root/app/MapProbe/MapProbe.apk | apk | 8631 | A11 MapProbe test app | Android app/PM | 4.3/test app; A11 dev harness only | A11-OPT | test asset, not user app |
| root/data/misc_de/0/apexdata/com.android.permission/roles.xml | file | 80 | A11 data seed (roles.xml) | Android data/PM | 4.3 appdata; A11 /data seed | A11-OPT | seed only; PM writes /data/a11 |
| root/data/misc_de/0/apexdata/com.android.permission/runtime-permissions.xml | file | 2427 | A11 data seed (runtime-permissions.xml) | Android data/PM | 4.3 appdata; A11 /data seed | A11-OPT | seed only; PM writes /data/a11 |
| root/data/system/batterystats.bin | file | 1700 | A11 data seed (batterystats.bin) | Android data/PM | 4.3 appdata; A11 /data seed | A11-OPT | seed only; PM writes /data/a11 |
| root/data/system/display-manager-state.xml.new | file | 368 | A11 data backup (display-manager-state.xml.new) | Android data/PM | stale backup; not needed | A11-LEGACY | delete/ignore |
| root/data/system/entropy.dat | file | 512 | A11 data seed (entropy.dat) | Android data/PM | 4.3 appdata; A11 /data seed | A11-OPT | seed only; PM writes /data/a11 |
| root/data/system/install_sessions.xml | file | 70 | A11 data seed (install_sessions.xml) | Android data/PM | 4.3 appdata; A11 /data seed | A11-OPT | seed only; PM writes /data/a11 |
| root/data/system/last-fstrim | file | 0 | A11 data seed (last-fstrim) | Android data/PM | 4.3 appdata; A11 /data seed | A11-OPT | seed only; PM writes /data/a11 |
| root/data/system/netpolicy.xml | file | 292 | A11 data seed (netpolicy.xml) | Android data/PM | 4.3 appdata; A11 /data seed | A11-OPT | seed only; PM writes /data/a11 |
| root/data/system/notification_policy.xml | file | 7346 | A11 data seed (notification_policy.xml) | Android data/PM | 4.3 appdata; A11 /data seed | A11-OPT | seed only; PM writes /data/a11 |
| root/data/system/overlays.xml | file | 82 | A11 data seed (overlays.xml) | Android data/PM | 4.3 appdata; A11 /data seed | A11-OPT | seed only; PM writes /data/a11 |
| root/data/system/package-watchdog.xml | file | 188 | A11 data seed (package-watchdog.xml) | Android data/PM | 4.3 appdata; A11 /data seed | A11-OPT | seed only; PM writes /data/a11 |
| root/data/system/packages.list.a11bak | file | 10191 | A11 data backup (packages.list.a11bak) | Android data/PM | stale backup; not needed | A11-LEGACY | delete/ignore |
| root/data/system/packages.xml.a11bak | file | 328877 | A11 data backup (packages.xml.a11bak) | Android data/PM | stale backup; not needed | A11-LEGACY | delete/ignore |
| root/data/system/packages.xml.bak | file | 336218 | A11 data backup (packages.xml.bak) | Android data/PM | stale backup; not needed | A11-LEGACY | delete/ignore |
| root/data/system/packages.xml.bak2 | file | 120866 | A11 data backup (packages.xml.bak2) | Android data/PM | stale backup; not needed | A11-LEGACY | delete/ignore |
| root/data/system/recoverablekeystore.db | file | 36864 | A11 data seed (recoverablekeystore.db) | Android data/PM | 4.3 appdata; A11 /data seed | A11-OPT | seed only; PM writes /data/a11 |
| root/data/system/screen_on_time | file | 14 | A11 data seed (screen_on_time) | Android data/PM | 4.3 appdata; A11 /data seed | A11-OPT | seed only; PM writes /data/a11 |
| root/data/system/shortcut_service.xml | file | 114 | A11 data seed (shortcut_service.xml) | Android data/PM | 4.3 appdata; A11 /data seed | A11-OPT | seed only; PM writes /data/a11 |
| root/data/system/uiderrors.txt | file | 13634 | A11 data seed (uiderrors.txt) | Android data/PM | 4.3 appdata; A11 /data seed | A11-OPT | seed only; PM writes /data/a11 |
| root/data/system/watchlist_report.db | file | 16384 | A11 data seed (watchlist_report.db) | Android data/PM | 4.3 appdata; A11 /data seed | A11-OPT | seed only; PM writes /data/a11 |
| root/data/system/watchlist_report.db-journal | file | 0 | A11 data seed (watchlist_report.db-journal) | Android data/PM | 4.3 appdata; A11 /data seed | A11-OPT | seed only; PM writes /data/a11 |
| root/data/system/watchlist_settings.xml | file | 238 | A11 data seed (watchlist_settings.xml) | Android data/PM | 4.3 appdata; A11 /data seed | A11-OPT | seed only; PM writes /data/a11 |
| root/data/system/battery-history/0.bin | file | 16 | A11 data seed (0.bin) | Android data/PM | 4.3 appdata; A11 /data seed | A11-OPT | seed only; PM writes /data/a11 |
| root/data/system/job/jobs.xml | file | 1130 | A11 data seed (jobs.xml) | Android data/PM | 4.3 appdata; A11 /data seed | A11-OPT | seed only; PM writes /data/a11 |
| root/data/system/syncmanager-log/synclog-2026-11-01.log | file | 154 | A11 data seed (synclog-2026-11-01.log) | Android data/PM | 4.3 appdata; A11 /data seed | A11-OPT | seed only; PM writes /data/a11 |
| root/data/system/users/0.xml | file | 323 | A11 data seed (0.xml) | Android data/PM | 4.3 appdata; A11 /data seed | A11-OPT | seed only; PM writes /data/a11 |
| root/data/system/users/userlist.xml | file | 335 | A11 data seed (userlist.xml) | Android data/PM | 4.3 appdata; A11 /data seed | A11-OPT | seed only; PM writes /data/a11 |
| root/data/system/users/0/app_idle_stats.xml | file | 19305 | A11 data seed (app_idle_stats.xml) | Android data/PM | 4.3 appdata; A11 /data seed | A11-OPT | seed only; PM writes /data/a11 |
| root/data/system/users/0/settings_global.xml | file | 9254 | A11 data seed (settings_global.xml) | Android data/PM | 4.3 appdata; A11 /data seed | A11-OPT | seed only; PM writes /data/a11 |
| root/data/system/users/0/settings_secure.xml | file | 6931 | A11 data seed (settings_secure.xml) | Android data/PM | 4.3 appdata; A11 /data seed | A11-OPT | seed only; PM writes /data/a11 |
| root/data/system/users/0/settings_system.xml | file | 3330 | A11 data seed (settings_system.xml) | Android data/PM | 4.3 appdata; A11 /data seed | A11-OPT | seed only; PM writes /data/a11 |
| root/data/system_de/0/ConnectivityModuleConnector.xml | file | 127 | A11 data seed (ConnectivityModuleConnector.xml) | Android data/PM | 4.3 appdata; A11 /data seed | A11-OPT | seed only; PM writes /data/a11 |
| root/data/system_de/0/usagestats/pendingevents_1793713812789 | file | 1980 | A11 data seed (pendingevents_1793713812789) | Android data/PM | 4.3 appdata; A11 /data seed | A11-OPT | seed only; PM writes /data/a11 |
| root/data/user_de/0/org.lineageos.lineagesettings/databases/lineagesettings.db | file | 53248 | A11 data seed (lineagesettings.db) | Android data/PM | 4.3 appdata; A11 /data seed | A11-OPT | seed only; PM writes /data/a11 |
| root/data/user_de/0/org.lineageos.lineagesettings/databases/lineagesettings.db-journal | file | 0 | A11 data seed (lineagesettings.db-journal) | Android data/PM | 4.3 appdata; A11 /data seed | A11-OPT | seed only; PM writes /data/a11 |
| root/etc/fonts.xml | file | 33537 | A11 system config (fonts.xml) | Android permissions/sysconfig; QNX | 4.3 etc; A11-specific; CA store absent | A11-CORE |  |
| root/etc/public.libraries.txt | file | 8 | A11 system config (public.libraries.txt) | Android permissions/sysconfig; QNX | 4.3 etc; A11-specific; CA store absent | A11-CORE |  |
| root/etc/sanitizer.libraries.txt | file | 142 | A11 system config (sanitizer.libraries.txt) | Android permissions/sysconfig; QNX | 4.3 etc; A11-specific; CA store absent | A11-CORE |  |
| root/etc/vndkcorevariant.libraries.txt | file | 1 | A11 system config (vndkcorevariant.libraries.txt) | Android permissions/sysconfig; QNX | 4.3 etc; A11-specific; CA store absent | A11-CORE |  |
| root/etc/permissions/android.software.live_wallpaper.xml | file | 1050 | A11 system config (android.software.live_wallpaper.xml) | Android permissions/sysconfig; QNX | 4.3 etc; A11-specific; CA store absent | A11-CORE |  |
| root/etc/permissions/android.software.nfc.beam.xml | file | 738 | A11 system config (android.software.nfc.beam.xml) | Android permissions/sysconfig; QNX | 4.3 etc; A11-specific; CA store absent | A11-CORE |  |
| root/etc/permissions/android.software.sip.voip.xml | file | 880 | A11 system config (android.software.sip.voip.xml) | Android permissions/sysconfig; QNX | 4.3 etc; A11-specific; CA store absent | A11-CORE |  |
| root/etc/permissions/android.software.webview.xml | file | 748 | A11 system config (android.software.webview.xml) | Android permissions/sysconfig; QNX | 4.3 etc; A11-specific; CA store absent | A11-CORE |  |
| root/etc/permissions/android.test.base.xml | file | 777 | A11 system config (android.test.base.xml) | Android permissions/sysconfig; QNX | 4.3 etc; A11-specific; CA store absent | A11-CORE |  |
| root/etc/permissions/android.test.mock.xml | file | 777 | A11 system config (android.test.mock.xml) | Android permissions/sysconfig; QNX | 4.3 etc; A11-specific; CA store absent | A11-CORE |  |
| root/etc/permissions/android.test.runner.xml | file | 781 | A11 system config (android.test.runner.xml) | Android permissions/sysconfig; QNX | 4.3 etc; A11-specific; CA store absent | A11-CORE |  |
| root/etc/permissions/com.android.documentsui.xml | file | 1216 | A11 system config (com.android.documentsui.xml) | Android permissions/sysconfig; QNX | 4.3 etc; A11-specific; CA store absent | A11-CORE |  |
| root/etc/permissions/com.android.future.usb.accessory.xml | file | 807 | A11 system config (com.android.future.usb.accessory.xml) | Android permissions/sysconfig; QNX | 4.3 etc; A11-specific; CA store absent | A11-CORE |  |
| root/etc/permissions/com.android.launcher3.xml | file | 1083 | A11 system config (com.android.launcher3.xml) | Android permissions/sysconfig; QNX | 4.3 etc; A11-specific; CA store absent | A11-CORE |  |
| root/etc/permissions/com.android.location.provider.xml | file | 801 | A11 system config (com.android.location.provider.xml) | Android permissions/sysconfig; QNX | 4.3 etc; A11-specific; CA store absent | A11-CORE |  |
| root/etc/permissions/com.android.media.remotedisplay.xml | file | 805 | A11 system config (com.android.media.remotedisplay.xml) | Android permissions/sysconfig; QNX | 4.3 etc; A11-specific; CA store absent | A11-CORE |  |
| root/etc/permissions/com.android.mediadrm.signer.xml | file | 797 | A11 system config (com.android.mediadrm.signer.xml) | Android permissions/sysconfig; QNX | 4.3 etc; A11-specific; CA store absent | A11-CORE |  |
| root/etc/permissions/com.android.nfc_extras.xml | file | 787 | A11 system config (com.android.nfc_extras.xml) | Android permissions/sysconfig; QNX | 4.3 etc; A11-specific; CA store absent | A11-CORE |  |
| root/etc/permissions/com.android.systemui.xml | file | 4434 | A11 system config (com.android.systemui.xml) | Android permissions/sysconfig; QNX | 4.3 etc; A11-specific; CA store absent | A11-CORE |  |
| root/etc/permissions/javax.obex.xml | file | 763 | A11 system config (javax.obex.xml) | Android permissions/sysconfig; QNX | 4.3 etc; A11-specific; CA store absent | A11-CORE |  |
| root/etc/permissions/org.apache.http.legacy.xml | file | 787 | A11 system config (org.apache.http.legacy.xml) | Android permissions/sysconfig; QNX | 4.3 etc; A11-specific; CA store absent | A11-CORE |  |
| root/etc/permissions/org.lineageos.android.xml | file | 789 | A11 system config (org.lineageos.android.xml) | Android permissions/sysconfig; QNX | 4.3 etc; A11-specific; CA store absent | A11-CORE |  |
| root/etc/permissions/org.lineageos.audio.xml | file | 1004 | A11 system config (org.lineageos.audio.xml) | Android permissions/sysconfig; QNX | 4.3 etc; A11-specific; CA store absent | A11-CORE |  |
| root/etc/permissions/org.lineageos.globalactions.xml | file | 1012 | A11 system config (org.lineageos.globalactions.xml) | Android permissions/sysconfig; QNX | 4.3 etc; A11-specific; CA store absent | A11-CORE |  |
| root/etc/permissions/org.lineageos.hardware.xml | file | 114 | A11 system config (org.lineageos.hardware.xml) | Android permissions/sysconfig; QNX | 4.3 etc; A11-specific; CA store absent | A11-CORE |  |
| root/etc/permissions/org.lineageos.livedisplay.xml | file | 1010 | A11 system config (org.lineageos.livedisplay.xml) | Android permissions/sysconfig; QNX | 4.3 etc; A11-specific; CA store absent | A11-CORE |  |
| root/etc/permissions/org.lineageos.performance.xml | file | 1010 | A11 system config (org.lineageos.performance.xml) | Android permissions/sysconfig; QNX | 4.3 etc; A11-specific; CA store absent | A11-CORE |  |
| root/etc/permissions/org.lineageos.profiles.xml | file | 1006 | A11 system config (org.lineageos.profiles.xml) | Android permissions/sysconfig; QNX | 4.3 etc; A11-specific; CA store absent | A11-CORE |  |
| root/etc/permissions/org.lineageos.settings.xml | file | 736 | A11 system config (org.lineageos.settings.xml) | Android permissions/sysconfig; QNX | 4.3 etc; A11-specific; CA store absent | A11-CORE |  |
| root/etc/permissions/org.lineageos.trust.xml | file | 998 | A11 system config (org.lineageos.trust.xml) | Android permissions/sysconfig; QNX | 4.3 etc; A11-specific; CA store absent | A11-CORE |  |
| root/etc/permissions/permissions_com.stevesoltys.seedvault.xml | file | 478 | A11 system config (permissions_com.stevesoltys.seedvault.xml) | Android permissions/sysconfig; QNX | 4.3 etc; A11-specific; CA store absent | A11-CORE |  |
| root/etc/permissions/platform.xml | file | 13194 | A11 system config (platform.xml) | Android permissions/sysconfig; QNX | 4.3 etc; A11-specific; CA store absent | A11-CORE |  |
| root/etc/permissions/privapp-permissions-platform.xml | file | 28224 | A11 system config (privapp-permissions-platform.xml) | Android permissions/sysconfig; QNX | 4.3 etc; A11-specific; CA store absent | A11-CORE |  |
| root/etc/permissions/privapp-permissions-qti.xml | file | 229 | A11 system config (privapp-permissions-qti.xml) | Android permissions/sysconfig; QNX | 4.3 etc; A11-specific; CA store absent | A11-CORE |  |
| root/etc/permissions/privapp_whitelist_org.lineageos.audiofx.xml | file | 1002 | A11 system config (privapp_whitelist_org.lineageos.audiofx.xml) | Android permissions/sysconfig; QNX | 4.3 etc; A11-specific; CA store absent | A11-CORE |  |
| root/etc/permissions/privapp_whitelist_org.lineageos.lineageparts.xml | file | 1067 | A11 system config (privapp_whitelist_org.lineageos.lineageparts.xml) | Android permissions/sysconfig; QNX | 4.3 etc; A11-specific; CA store absent | A11-CORE |  |
| root/etc/permissions/privapp_whitelist_org.lineageos.lineagesettings.xml | file | 1066 | A11 system config (privapp_whitelist_org.lineageos.lineagesettings.xml) | Android permissions/sysconfig; QNX | 4.3 etc; A11-specific; CA store absent | A11-CORE |  |
| root/etc/permissions/privapp_whitelist_org.lineageos.updater.xml | file | 1049 | A11 system config (privapp_whitelist_org.lineageos.updater.xml) | Android permissions/sysconfig; QNX | 4.3 etc; A11-specific; CA store absent | A11-CORE |  |
| root/etc/sysconfig/backup.xml | file | 1080 | A11 system config (backup.xml) | Android permissions/sysconfig; QNX | 4.3 etc; A11-specific; CA store absent | A11-CORE |  |
| root/etc/sysconfig/framework-sysconfig.xml | file | 3606 | A11 system config (framework-sysconfig.xml) | Android permissions/sysconfig; QNX | 4.3 etc; A11-specific; CA store absent | A11-CORE |  |
| root/etc/sysconfig/hiddenapi-package-whitelist.xml | file | 3608 | A11 system config (hiddenapi-package-whitelist.xml) | Android permissions/sysconfig; QNX | 4.3 etc; A11-specific; CA store absent | A11-CORE |  |
| root/etc/sysconfig/lineage-sysconfig.xml | file | 1053 | A11 system config (lineage-sysconfig.xml) | Android permissions/sysconfig; QNX | 4.3 etc; A11-specific; CA store absent | A11-CORE |  |
| root/etc/sysconfig/preinstalled-packages-platform-full-base.xml | file | 994 | A11 system config (preinstalled-packages-platform-full-base.xml) | Android permissions/sysconfig; QNX | 4.3 etc; A11-specific; CA store absent | A11-CORE |  |
| root/etc/sysconfig/preinstalled-packages-platform.xml | file | 5206 | A11 system config (preinstalled-packages-platform.xml) | Android permissions/sysconfig; QNX | 4.3 etc; A11-specific; CA store absent | A11-CORE |  |
| root/etc/sysconfig/whitelist_com.stevesoltys.seedvault.xml | file | 264 | A11 system config (whitelist_com.stevesoltys.seedvault.xml) | Android permissions/sysconfig; QNX | 4.3 etc; A11-specific; CA store absent | A11-CORE |  |
| root/fonts/AndroidClock.ttf | file | 4540 | A11 font (AndroidClock.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/CarroisGothicSC-Regular.ttf | file | 40308 | A11 font (CarroisGothicSC-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/ComingSoon.ttf | file | 59136 | A11 font (ComingSoon.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/CutiveMono.ttf | file | 69180 | A11 font (CutiveMono.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/DancingScript-Bold.ttf | file | 115568 | A11 font (DancingScript-Bold.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/DancingScript-Regular.ttf | file | 116580 | A11 font (DancingScript-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/DroidSans-Bold.ttf | file | 0 | A11 font (DroidSans-Bold.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/DroidSans.ttf | file | 0 | A11 font (DroidSans.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/DroidSansMono.ttf | file | 108128 | A11 font (DroidSansMono.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoColorEmoji.ttf | file | 10419948 | A11 font (NotoColorEmoji.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoNaskhArabic-Bold.ttf | file | 115784 | A11 font (NotoNaskhArabic-Bold.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoNaskhArabic-Regular.ttf | file | 116716 | A11 font (NotoNaskhArabic-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoNaskhArabicUI-Bold.ttf | file | 119356 | A11 font (NotoNaskhArabicUI-Bold.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoNaskhArabicUI-Regular.ttf | file | 120800 | A11 font (NotoNaskhArabicUI-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansAdlam-VF.ttf | file | 103892 | A11 font (NotoSansAdlam-VF.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansAhom-Regular.otf | file | 13852 | A11 font (NotoSansAhom-Regular.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansAnatolianHieroglyphs-Regular.otf | file | 134908 | A11 font (NotoSansAnatolianHieroglyphs-Regular.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansArmenian-Bold.otf | file | 14732 | A11 font (NotoSansArmenian-Bold.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansArmenian-Medium.otf | file | 14904 | A11 font (NotoSansArmenian-Medium.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansArmenian-Regular.otf | file | 14680 | A11 font (NotoSansArmenian-Regular.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansAvestan-Regular.ttf | file | 11852 | A11 font (NotoSansAvestan-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansBalinese-Regular.ttf | file | 32084 | A11 font (NotoSansBalinese-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansBamum-Regular.ttf | file | 133732 | A11 font (NotoSansBamum-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansBassaVah-Regular.otf | file | 6332 | A11 font (NotoSansBassaVah-Regular.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansBatak-Regular.ttf | file | 12808 | A11 font (NotoSansBatak-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansBengali-Bold.otf | file | 82068 | A11 font (NotoSansBengali-Bold.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansBengali-Medium.otf | file | 88928 | A11 font (NotoSansBengali-Medium.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansBengali-Regular.otf | file | 80044 | A11 font (NotoSansBengali-Regular.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansBengaliUI-Bold.otf | file | 81644 | A11 font (NotoSansBengaliUI-Bold.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansBengaliUI-Medium.otf | file | 88276 | A11 font (NotoSansBengaliUI-Medium.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansBengaliUI-Regular.otf | file | 79608 | A11 font (NotoSansBengaliUI-Regular.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansBhaiksuki-Regular.otf | file | 100344 | A11 font (NotoSansBhaiksuki-Regular.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansBrahmi-Regular.ttf | file | 23652 | A11 font (NotoSansBrahmi-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansBuginese-Regular.ttf | file | 7844 | A11 font (NotoSansBuginese-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansBuhid-Regular.ttf | file | 4896 | A11 font (NotoSansBuhid-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansCJK-Regular.ttc | file | 20332200 | A11 font (NotoSansCJK-Regular.ttc) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansCanadianAboriginal-Regular.ttf | file | 46420 | A11 font (NotoSansCanadianAboriginal-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansCarian-Regular.ttf | file | 6260 | A11 font (NotoSansCarian-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansChakma-Regular.otf | file | 29512 | A11 font (NotoSansChakma-Regular.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansCham-Bold.ttf | file | 22272 | A11 font (NotoSansCham-Bold.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansCham-Regular.ttf | file | 22264 | A11 font (NotoSansCham-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansCherokee-Regular.ttf | file | 58168 | A11 font (NotoSansCherokee-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansCoptic-Regular.ttf | file | 21984 | A11 font (NotoSansCoptic-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansCuneiform-Regular.ttf | file | 500380 | A11 font (NotoSansCuneiform-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansCypriot-Regular.ttf | file | 7980 | A11 font (NotoSansCypriot-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansDeseret-Regular.ttf | file | 10512 | A11 font (NotoSansDeseret-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansDevanagari-Bold.otf | file | 118560 | A11 font (NotoSansDevanagari-Bold.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansDevanagari-Medium.otf | file | 122896 | A11 font (NotoSansDevanagari-Medium.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansDevanagari-Regular.otf | file | 115204 | A11 font (NotoSansDevanagari-Regular.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansDevanagariUI-Bold.otf | file | 108636 | A11 font (NotoSansDevanagariUI-Bold.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansDevanagariUI-Medium.otf | file | 111972 | A11 font (NotoSansDevanagariUI-Medium.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansDevanagariUI-Regular.otf | file | 105368 | A11 font (NotoSansDevanagariUI-Regular.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansEgyptianHieroglyphs-Regular.ttf | file | 505436 | A11 font (NotoSansEgyptianHieroglyphs-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansElbasan-Regular.otf | file | 8788 | A11 font (NotoSansElbasan-Regular.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansEthiopic-Bold.ttf | file | 143364 | A11 font (NotoSansEthiopic-Bold.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansEthiopic-Regular.ttf | file | 143228 | A11 font (NotoSansEthiopic-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansGeorgian-VF.ttf | file | 66720 | A11 font (NotoSansGeorgian-VF.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansGlagolitic-Regular.ttf | file | 15676 | A11 font (NotoSansGlagolitic-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansGothic-Regular.ttf | file | 6032 | A11 font (NotoSansGothic-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansGujarati-Bold.ttf | file | 117020 | A11 font (NotoSansGujarati-Bold.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansGujarati-Regular.ttf | file | 120040 | A11 font (NotoSansGujarati-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansGujaratiUI-Bold.ttf | file | 114312 | A11 font (NotoSansGujaratiUI-Bold.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansGujaratiUI-Regular.ttf | file | 117380 | A11 font (NotoSansGujaratiUI-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansGunjalaGondi-Regular.otf | file | 32336 | A11 font (NotoSansGunjalaGondi-Regular.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansGurmukhi-Bold.ttf | file | 31620 | A11 font (NotoSansGurmukhi-Bold.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansGurmukhi-Regular.ttf | file | 31780 | A11 font (NotoSansGurmukhi-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansGurmukhiUI-Bold.ttf | file | 32380 | A11 font (NotoSansGurmukhiUI-Bold.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansGurmukhiUI-Regular.ttf | file | 32132 | A11 font (NotoSansGurmukhiUI-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansHanifiRohingya-Regular.otf | file | 13432 | A11 font (NotoSansHanifiRohingya-Regular.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansHanunoo-Regular.ttf | file | 6768 | A11 font (NotoSansHanunoo-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansHatran-Regular.otf | file | 4388 | A11 font (NotoSansHatran-Regular.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansHebrew-Bold.ttf | file | 17540 | A11 font (NotoSansHebrew-Bold.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansHebrew-Regular.ttf | file | 17352 | A11 font (NotoSansHebrew-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansImperialAramaic-Regular.ttf | file | 5632 | A11 font (NotoSansImperialAramaic-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansInscriptionalPahlavi-Regular.ttf | file | 5668 | A11 font (NotoSansInscriptionalPahlavi-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansInscriptionalParthian-Regular.ttf | file | 7508 | A11 font (NotoSansInscriptionalParthian-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansJavanese-Regular.otf | file | 86944 | A11 font (NotoSansJavanese-Regular.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansKaithi-Regular.ttf | file | 59452 | A11 font (NotoSansKaithi-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansKannada-Bold.ttf | file | 80852 | A11 font (NotoSansKannada-Bold.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansKannada-Regular.ttf | file | 82152 | A11 font (NotoSansKannada-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansKannadaUI-Bold.ttf | file | 79584 | A11 font (NotoSansKannadaUI-Bold.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansKannadaUI-Regular.ttf | file | 81092 | A11 font (NotoSansKannadaUI-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansKayahLi-Regular.ttf | file | 8024 | A11 font (NotoSansKayahLi-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansKharoshthi-Regular.ttf | file | 21860 | A11 font (NotoSansKharoshthi-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansKhmer-VF.ttf | file | 143484 | A11 font (NotoSansKhmer-VF.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansKhmerUI-Bold.ttf | file | 36216 | A11 font (NotoSansKhmerUI-Bold.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansKhmerUI-Regular.ttf | file | 37932 | A11 font (NotoSansKhmerUI-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansKhojki-Regular.otf | file | 26928 | A11 font (NotoSansKhojki-Regular.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansLao-Bold.ttf | file | 29176 | A11 font (NotoSansLao-Bold.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansLao-Regular.ttf | file | 30564 | A11 font (NotoSansLao-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansLaoUI-Bold.ttf | file | 29228 | A11 font (NotoSansLaoUI-Bold.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansLaoUI-Regular.ttf | file | 30568 | A11 font (NotoSansLaoUI-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansLepcha-Regular.ttf | file | 102060 | A11 font (NotoSansLepcha-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansLimbu-Regular.ttf | file | 11100 | A11 font (NotoSansLimbu-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansLinearA-Regular.otf | file | 33916 | A11 font (NotoSansLinearA-Regular.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansLinearB-Regular.ttf | file | 57936 | A11 font (NotoSansLinearB-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansLisu-Regular.ttf | file | 5676 | A11 font (NotoSansLisu-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansLycian-Regular.ttf | file | 4308 | A11 font (NotoSansLycian-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansLydian-Regular.ttf | file | 4268 | A11 font (NotoSansLydian-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansMalayalam-Bold.otf | file | 47976 | A11 font (NotoSansMalayalam-Bold.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansMalayalam-Medium.otf | file | 53468 | A11 font (NotoSansMalayalam-Medium.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansMalayalam-Regular.otf | file | 48048 | A11 font (NotoSansMalayalam-Regular.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansMalayalamUI-Bold.otf | file | 47908 | A11 font (NotoSansMalayalamUI-Bold.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansMalayalamUI-Medium.otf | file | 53408 | A11 font (NotoSansMalayalamUI-Medium.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansMalayalamUI-Regular.otf | file | 47972 | A11 font (NotoSansMalayalamUI-Regular.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansMandaic-Regular.ttf | file | 15328 | A11 font (NotoSansMandaic-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansManichaean-Regular.otf | file | 16608 | A11 font (NotoSansManichaean-Regular.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansMarchen-Regular.otf | file | 63992 | A11 font (NotoSansMarchen-Regular.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansMasaramGondi-Regular.otf | file | 23016 | A11 font (NotoSansMasaramGondi-Regular.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansMeeteiMayek-Regular.ttf | file | 13940 | A11 font (NotoSansMeeteiMayek-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansMeroitic-Regular.otf | file | 20064 | A11 font (NotoSansMeroitic-Regular.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansMiao-Regular.otf | file | 22908 | A11 font (NotoSansMiao-Regular.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansMongolian-Regular.ttf | file | 113656 | A11 font (NotoSansMongolian-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansMro-Regular.otf | file | 5680 | A11 font (NotoSansMro-Regular.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansMultani-Regular.otf | file | 7808 | A11 font (NotoSansMultani-Regular.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansMyanmar-Bold.otf | file | 110508 | A11 font (NotoSansMyanmar-Bold.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansMyanmar-Medium.otf | file | 115600 | A11 font (NotoSansMyanmar-Medium.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansMyanmar-Regular.otf | file | 110380 | A11 font (NotoSansMyanmar-Regular.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansMyanmarUI-Bold.otf | file | 112636 | A11 font (NotoSansMyanmarUI-Bold.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansMyanmarUI-Medium.otf | file | 117084 | A11 font (NotoSansMyanmarUI-Medium.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansMyanmarUI-Regular.otf | file | 112332 | A11 font (NotoSansMyanmarUI-Regular.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansNKo-Regular.ttf | file | 18716 | A11 font (NotoSansNKo-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansNabataean-Regular.otf | file | 6624 | A11 font (NotoSansNabataean-Regular.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansNewTaiLue-Regular.ttf | file | 14908 | A11 font (NotoSansNewTaiLue-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansNewa-Regular.otf | file | 66132 | A11 font (NotoSansNewa-Regular.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansOgham-Regular.ttf | file | 4464 | A11 font (NotoSansOgham-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansOlChiki-Regular.ttf | file | 7628 | A11 font (NotoSansOlChiki-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansOldItalic-Regular.ttf | file | 5000 | A11 font (NotoSansOldItalic-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansOldNorthArabian-Regular.otf | file | 6276 | A11 font (NotoSansOldNorthArabian-Regular.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansOldPermic-Regular.otf | file | 8628 | A11 font (NotoSansOldPermic-Regular.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansOldPersian-Regular.ttf | file | 12420 | A11 font (NotoSansOldPersian-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansOldSouthArabian-Regular.ttf | file | 4724 | A11 font (NotoSansOldSouthArabian-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansOldTurkic-Regular.ttf | file | 7856 | A11 font (NotoSansOldTurkic-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansOriya-Bold.ttf | file | 84624 | A11 font (NotoSansOriya-Bold.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansOriya-Regular.ttf | file | 85224 | A11 font (NotoSansOriya-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansOriyaUI-Bold.ttf | file | 80180 | A11 font (NotoSansOriyaUI-Bold.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansOriyaUI-Regular.ttf | file | 80728 | A11 font (NotoSansOriyaUI-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansOsage-Regular.ttf | file | 10556 | A11 font (NotoSansOsage-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansOsmanya-Regular.ttf | file | 7472 | A11 font (NotoSansOsmanya-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansPahawhHmong-Regular.otf | file | 13228 | A11 font (NotoSansPahawhHmong-Regular.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansPalmyrene-Regular.otf | file | 8604 | A11 font (NotoSansPalmyrene-Regular.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansPauCinHau-Regular.otf | file | 8204 | A11 font (NotoSansPauCinHau-Regular.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansPhagsPa-Regular.ttf | file | 28404 | A11 font (NotoSansPhagsPa-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansPhoenician-Regular.ttf | file | 5404 | A11 font (NotoSansPhoenician-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansRejang-Regular.ttf | file | 6476 | A11 font (NotoSansRejang-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansRunic-Regular.ttf | file | 8528 | A11 font (NotoSansRunic-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansSamaritan-Regular.ttf | file | 9772 | A11 font (NotoSansSamaritan-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansSaurashtra-Regular.ttf | file | 18720 | A11 font (NotoSansSaurashtra-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansSharada-Regular.otf | file | 27752 | A11 font (NotoSansSharada-Regular.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansShavian-Regular.ttf | file | 6020 | A11 font (NotoSansShavian-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansSinhala-Bold.otf | file | 84432 | A11 font (NotoSansSinhala-Bold.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansSinhala-Medium.otf | file | 90904 | A11 font (NotoSansSinhala-Medium.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansSinhala-Regular.otf | file | 84072 | A11 font (NotoSansSinhala-Regular.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansSinhalaUI-Bold.otf | file | 84464 | A11 font (NotoSansSinhalaUI-Bold.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansSinhalaUI-Medium.otf | file | 90932 | A11 font (NotoSansSinhalaUI-Medium.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansSinhalaUI-Regular.otf | file | 84100 | A11 font (NotoSansSinhalaUI-Regular.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansSoraSompeng-Regular.otf | file | 6388 | A11 font (NotoSansSoraSompeng-Regular.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansSundanese-Regular.ttf | file | 10356 | A11 font (NotoSansSundanese-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansSylotiNagri-Regular.ttf | file | 14904 | A11 font (NotoSansSylotiNagri-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansSymbols-Regular-Subsetted.ttf | file | 709192 | A11 font (NotoSansSymbols-Regular-Subsetted.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansSymbols-Regular-Subsetted2.ttf | file | 32932 | A11 font (NotoSansSymbols-Regular-Subsetted2.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansSyriacEastern-Regular.ttf | file | 50164 | A11 font (NotoSansSyriacEastern-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansSyriacEstrangela-Regular.ttf | file | 46396 | A11 font (NotoSansSyriacEstrangela-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansSyriacWestern-Regular.ttf | file | 52380 | A11 font (NotoSansSyriacWestern-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansTagalog-Regular.ttf | file | 5640 | A11 font (NotoSansTagalog-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansTagbanwa-Regular.ttf | file | 5596 | A11 font (NotoSansTagbanwa-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansTaiLe-Regular.ttf | file | 10012 | A11 font (NotoSansTaiLe-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansTaiTham-Regular.ttf | file | 48064 | A11 font (NotoSansTaiTham-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansTaiViet-Regular.ttf | file | 15852 | A11 font (NotoSansTaiViet-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansTamil-Bold.otf | file | 30896 | A11 font (NotoSansTamil-Bold.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansTamil-Medium.otf | file | 32972 | A11 font (NotoSansTamil-Medium.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansTamil-Regular.otf | file | 30864 | A11 font (NotoSansTamil-Regular.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansTamilUI-Bold.otf | file | 30980 | A11 font (NotoSansTamilUI-Bold.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansTamilUI-Medium.otf | file | 33016 | A11 font (NotoSansTamilUI-Medium.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansTamilUI-Regular.otf | file | 30908 | A11 font (NotoSansTamilUI-Regular.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansTelugu-Bold.ttf | file | 110460 | A11 font (NotoSansTelugu-Bold.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansTelugu-Regular.ttf | file | 110700 | A11 font (NotoSansTelugu-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansTeluguUI-Bold.ttf | file | 111716 | A11 font (NotoSansTeluguUI-Bold.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansTeluguUI-Regular.ttf | file | 111976 | A11 font (NotoSansTeluguUI-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansThaana-Bold.ttf | file | 14504 | A11 font (NotoSansThaana-Bold.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansThaana-Regular.ttf | file | 14412 | A11 font (NotoSansThaana-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansThai-Bold.ttf | file | 18336 | A11 font (NotoSansThai-Bold.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansThai-Regular.ttf | file | 21380 | A11 font (NotoSansThai-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansThaiUI-Bold.ttf | file | 19000 | A11 font (NotoSansThaiUI-Bold.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansThaiUI-Regular.ttf | file | 22024 | A11 font (NotoSansThaiUI-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansTibetan-Bold.ttf | file | 373120 | A11 font (NotoSansTibetan-Bold.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansTibetan-Regular.ttf | file | 401764 | A11 font (NotoSansTibetan-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansTifinagh-Regular.otf | file | 24924 | A11 font (NotoSansTifinagh-Regular.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansUgaritic-Regular.ttf | file | 6772 | A11 font (NotoSansUgaritic-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansVai-Regular.ttf | file | 64292 | A11 font (NotoSansVai-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansWancho-Regular.otf | file | 14216 | A11 font (NotoSansWancho-Regular.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansWarangCiti-Regular.otf | file | 20532 | A11 font (NotoSansWarangCiti-Regular.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansYi-Regular.ttf | file | 122904 | A11 font (NotoSansYi-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSerif-Bold.ttf | file | 247892 | A11 font (NotoSerif-Bold.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSerif-BoldItalic.ttf | file | 263080 | A11 font (NotoSerif-BoldItalic.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSerif-Italic.ttf | file | 249748 | A11 font (NotoSerif-Italic.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSerif-Regular.ttf | file | 246740 | A11 font (NotoSerif-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSerifArmenian-Bold.otf | file | 12212 | A11 font (NotoSerifArmenian-Bold.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSerifArmenian-Regular.otf | file | 13628 | A11 font (NotoSerifArmenian-Regular.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSerifBengali-Bold.ttf | file | 117136 | A11 font (NotoSerifBengali-Bold.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSerifBengali-Regular.ttf | file | 118356 | A11 font (NotoSerifBengali-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSerifCJK-Regular.ttc | file | 24776440 | A11 font (NotoSerifCJK-Regular.ttc) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSerifDevanagari-Bold.ttf | file | 79112 | A11 font (NotoSerifDevanagari-Bold.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSerifDevanagari-Regular.ttf | file | 78420 | A11 font (NotoSerifDevanagari-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSerifEthiopic-Bold.otf | file | 128612 | A11 font (NotoSerifEthiopic-Bold.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSerifEthiopic-Regular.otf | file | 112600 | A11 font (NotoSerifEthiopic-Regular.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSerifGeorgian-VF.ttf | file | 80416 | A11 font (NotoSerifGeorgian-VF.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSerifGujarati-Bold.ttf | file | 63944 | A11 font (NotoSerifGujarati-Bold.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSerifGujarati-Regular.ttf | file | 65156 | A11 font (NotoSerifGujarati-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSerifGurmukhi-Bold.otf | file | 29564 | A11 font (NotoSerifGurmukhi-Bold.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSerifGurmukhi-Regular.otf | file | 27584 | A11 font (NotoSerifGurmukhi-Regular.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSerifHebrew-Bold.ttf | file | 17208 | A11 font (NotoSerifHebrew-Bold.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSerifHebrew-Regular.ttf | file | 17120 | A11 font (NotoSerifHebrew-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSerifKannada-Bold.ttf | file | 90792 | A11 font (NotoSerifKannada-Bold.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSerifKannada-Regular.ttf | file | 92644 | A11 font (NotoSerifKannada-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSerifKhmer-Bold.otf | file | 48076 | A11 font (NotoSerifKhmer-Bold.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSerifKhmer-Regular.otf | file | 40688 | A11 font (NotoSerifKhmer-Regular.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSerifLao-Bold.ttf | file | 30164 | A11 font (NotoSerifLao-Bold.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSerifLao-Regular.ttf | file | 30632 | A11 font (NotoSerifLao-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSerifMalayalam-Bold.ttf | file | 49964 | A11 font (NotoSerifMalayalam-Bold.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSerifMalayalam-Regular.ttf | file | 49636 | A11 font (NotoSerifMalayalam-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSerifMyanmar-Bold.otf | file | 136260 | A11 font (NotoSerifMyanmar-Bold.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSerifMyanmar-Regular.otf | file | 137544 | A11 font (NotoSerifMyanmar-Regular.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSerifSinhala-Bold.otf | file | 85456 | A11 font (NotoSerifSinhala-Bold.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSerifSinhala-Regular.otf | file | 74676 | A11 font (NotoSerifSinhala-Regular.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSerifTamil-Bold.otf | file | 31752 | A11 font (NotoSerifTamil-Bold.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSerifTamil-Regular.otf | file | 31016 | A11 font (NotoSerifTamil-Regular.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSerifTelugu-Bold.ttf | file | 150100 | A11 font (NotoSerifTelugu-Bold.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSerifTelugu-Regular.ttf | file | 151200 | A11 font (NotoSerifTelugu-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSerifThai-Bold.ttf | file | 18648 | A11 font (NotoSerifThai-Bold.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSerifThai-Regular.ttf | file | 19300 | A11 font (NotoSerifThai-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/Roboto-Black.ttf | file | 306428 | A11 font (Roboto-Black.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/Roboto-BlackItalic.ttf | file | 330448 | A11 font (Roboto-BlackItalic.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/Roboto-Bold.ttf | file | 306940 | A11 font (Roboto-Bold.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/Roboto-BoldItalic.ttf | file | 332160 | A11 font (Roboto-BoldItalic.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/Roboto-Italic.ttf | file | 328640 | A11 font (Roboto-Italic.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/Roboto-Light.ttf | file | 307192 | A11 font (Roboto-Light.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/Roboto-LightItalic.ttf | file | 332172 | A11 font (Roboto-LightItalic.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/Roboto-Medium.ttf | file | 306536 | A11 font (Roboto-Medium.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/Roboto-MediumItalic.ttf | file | 330796 | A11 font (Roboto-MediumItalic.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/Roboto-Regular.ttf | file | 305608 | A11 font (Roboto-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/Roboto-Thin.ttf | file | 307664 | A11 font (Roboto-Thin.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/Roboto-ThinItalic.ttf | file | 329700 | A11 font (Roboto-ThinItalic.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/RobotoCondensed-Bold.ttf | file | 303944 | A11 font (RobotoCondensed-Bold.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/RobotoCondensed-BoldItalic.ttf | file | 330504 | A11 font (RobotoCondensed-BoldItalic.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/RobotoCondensed-Italic.ttf | file | 329372 | A11 font (RobotoCondensed-Italic.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/RobotoCondensed-Light.ttf | file | 302300 | A11 font (RobotoCondensed-Light.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/RobotoCondensed-LightItalic.ttf | file | 332504 | A11 font (RobotoCondensed-LightItalic.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/RobotoCondensed-Medium.ttf | file | 303604 | A11 font (RobotoCondensed-Medium.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/RobotoCondensed-MediumItalic.ttf | file | 330348 | A11 font (RobotoCondensed-MediumItalic.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/RobotoCondensed-Regular.ttf | file | 300664 | A11 font (RobotoCondensed-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/SourceSansPro-Bold.ttf | file | 290916 | A11 font (SourceSansPro-Bold.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/SourceSansPro-BoldItalic.ttf | file | 103200 | A11 font (SourceSansPro-BoldItalic.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/SourceSansPro-Italic.ttf | file | 103828 | A11 font (SourceSansPro-Italic.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/SourceSansPro-Regular.ttf | file | 293516 | A11 font (SourceSansPro-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/SourceSansPro-SemiBold.ttf | file | 291864 | A11 font (SourceSansPro-SemiBold.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/SourceSansPro-SemiBoldItalic.ttf | file | 103556 | A11 font (SourceSansPro-SemiBoldItalic.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/framework/framework-res.apk | apk | 41872128 | A11 framework/resource (framework-res.apk) | Android resources/framework | 4.3 framework-res.apk/org.lineageos; replace | A11-CORE |  |
| root/framework/org.lineageos.platform-res.apk | apk | 411490 | A11 framework/resource (org.lineageos.platform-res.apk) | Android resources/framework | 4.3 framework-res.apk/org.lineageos; replace | A11-CORE |  |
| root/i18n/etc/icu/icudt66l.dat | file | 25160416 | A11 ICU/i18n data (icudt66l.dat) | Android ICU | 4.3 usr/icu; A11-specific | A11-CORE |  |
| root/priv-app/ExternalStorageProvider/ExternalStorageProvider.apk | apk | 61854 | A11 privileged app (ExternalStorageProvider.apk) | Android PM/permissions; QNX player data | 4.3 priv-app/system app; A11 required | A11-CORE |  |
| root/priv-app/ExtServices/ExtServices.apk | apk | 8538 | A11 privileged app (ExtServices.apk) | Android PM/permissions; QNX player data | 4.3 priv-app/system app; A11 required | A11-CORE |  |
| root/priv-app/LineageSettingsProvider/LineageSettingsProvider.apk | apk | 1175259 | A11 privileged app (LineageSettingsProvider.apk) | Android PM/permissions; QNX player data | 4.3 priv-app/system app; A11 required | A11-CORE |  |
| root/priv-app/MediaProviderLegacy/MediaProviderLegacy.apk | apk | 1595877 | A11 privileged app (MediaProviderLegacy.apk) | Android PM/permissions; QNX player data | 4.3 priv-app/system app; A11 required | A11-CORE |  |
| root/priv-app/NetworkPermissionConfig/NetworkPermissionConfig.apk | apk | 16798 | A11 privileged app (NetworkPermissionConfig.apk) | Android PM/permissions; QNX player data | 4.3 priv-app/system app; A11 required | A11-CORE |  |
| root/priv-app/PackageInstaller/PackageInstaller.apk | apk | 3103044 | A11 privileged app (PackageInstaller.apk) | Android PM/permissions; QNX player data | 4.3 priv-app/system app; A11 required | A11-CORE |  |
| root/priv-app/PermissionController/PermissionController.apk | apk | 8752370 | A11 privileged app (PermissionController.apk) | Android PM/permissions; QNX player data | 4.3 priv-app/system app; A11 required | A11-CORE |  |
| root/priv-app/SettingsProvider/SettingsProvider.apk | apk | 1388702 | A11 privileged app (SettingsProvider.apk) | Android PM/permissions; QNX player data | 4.3 priv-app/system app; A11 required | A11-CORE |  |
| root/priv-app/Shell/Shell.apk | apk | 420300 | A11 privileged app (Shell.apk) | Android PM/permissions; QNX player data | 4.3 priv-app/system app; A11 required | A11-CORE |  |
| root/system_ext/etc/permissions/com.android.launcher3.xml | file | 1083 | A11 system_ext (com.android.launcher3.xml) | Android system extension | 4.3 system_ext absent; A11-specific | A11-CORE |  |
| root/system_ext/etc/permissions/com.android.systemui.xml | file | 4434 | A11 system_ext (com.android.systemui.xml) | Android system extension | 4.3 system_ext absent; A11-specific | A11-CORE |  |
| root/tzdata/etc/tz/telephonylookup.xml | file | 248 | A11 timezone data (telephonylookup.xml) | Android tzdata | 4.3 usr/share/zoneinfo; A11-specific | A11-CORE |  |
| root/tzdata/etc/tz/tz_version | file | 17 | A11 timezone data (tz_version) | Android tzdata | 4.3 usr/share/zoneinfo; A11-specific | A11-CORE |  |
| root/tzdata/etc/tz/tzdata | file | 471223 | A11 timezone data (tzdata) | Android tzdata | 4.3 usr/share/zoneinfo; A11-specific | A11-CORE |  |
| root/tzdata/etc/tz/tzlookup.xml | file | 32176 | A11 timezone data (tzlookup.xml) | Android tzdata | 4.3 usr/share/zoneinfo; A11-specific | A11-CORE |  |
