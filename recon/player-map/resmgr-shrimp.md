# android_resmgr / shrimp — internals

## `android_resmgr`

- size: 39,408 B
- imported symbols: 119
- QNX/resmgr API imports: `MsgReply`, `MsgReply_r`, `MsgReplyv`, `MsgSendnc`, `MsgSendvnc`, `devctl`, `dispatch_block`, `dispatch_context_alloc`, `dispatch_context_free`, `dispatch_create`, `dispatch_destroy`, `dispatch_handler`, `dispatch_unblock`, `iofunc_attr_init`, `iofunc_client_info_ext`, `iofunc_client_info_ext_free`, `iofunc_func_init`, `iofunc_notify`, `iofunc_notify_remove`, `iofunc_notify_trigger`, `iofunc_open_default`, `iofunc_read_verify`, `iofunc_write_verify`, `pps_decoder_cleanup`, `pps_decoder_get_string`, `pps_decoder_initialize`, `pps_decoder_parse_pps_str`, `pps_decoder_push`, `resmgr_attach`, `resmgr_detach`, `resmgr_endian_context`, `resmgr_msgread`, `resmgr_ocb`, `thread_pool_create`, `thread_pool_destroy`, `thread_pool_start`

### dev

- `/dev/alarm`
- `/dev/android/data`
- `/dev/android/eventfd`
- `/dev/android/extsd`
- `/dev/android/sd`
- `/dev/android/system`
- `/dev/zero`

### pps

- `/pps/services/carriermanager/config_status`

### path

- `/accounts/1000/appdata/sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata`
- `/accounts/1000/removable/sdcard`
- `/accounts/1000/shared/misc/android`
- `/proc/cpuinfo`
- `/proc/meminfo`
- `/proc/mounts`
- `/proc/net/arp`
- `/proc/net/dev`
- `/proc/net/route`
- `/proc/net/tcp`
- `/proc/net/tcp6`
- `/proc/net/udp`
- `/proc/net/udp6`
- `/proc/stat`
- `/proc/version`
- `/system/cpu/cpu0/cpufreq/cpuinfo_max_freq`
- `/system/cpu/cpu0/cpufreq/stats/time_in_state`
- `/system/cpu/cpu1/cpufreq/cpuinfo_max_freq`
- `/system/cpu/cpu1/cpufreq/stats/time_in_state`
- `/system/cpu/online`
- `/system/cpu/possible`
- `/system/cpu/present`
- `/system/etc/amzn.apps.ref`
- `/system/etc/amzn.mshop.properties`


## `shrimp`

- size: 71,808 B
- imported symbols: 150
- QNX/resmgr API imports: `pps_decoder_flags`, `pps_decoder_get_string`, `pps_decoder_initialize`, `pps_decoder_name`, `pps_decoder_parse_pps_str`, `pps_decoder_pop`, `pps_decoder_push`, `pps_decoder_status`, `pps_encoder_add_int`, `pps_encoder_add_json`, `pps_encoder_add_string`, `pps_encoder_buffer`, `pps_encoder_cleanup`, `pps_encoder_initialize`, `pps_encoder_length`, `pps_encoder_reset`, `pps_encoder_set_option`, `procmgr_ability`

### pps

- `/pps/services/android`
- `/pps/services/android/shrimp`
- `/pps/system/navigator/control`

### path

- `/accounts/1000/appdata/sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/system/qnx`
- `/accounts/1000/appdata/sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/system/qnx/shrimp.pid`
- `/accounts/1000/appdata/sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/system/qnx/shrimp.sqlite`
- `/system/navigator/control`
- `/system/qnx`
- `/system/qnx/shrimp.pid`
- `/system/qnx/shrimp.sqlite`
- `/system/shrimp/appmanager.cpp`
- `/system/shrimp/main.cpp`
- `/system/shrimp/navigatorpolltask.cpp`
- `/system/shrimp/pollmanager.cpp`
- `/system/shrimp/pushclient.cpp`
- `/system/shrimp/shrimppolltask.cpp`

