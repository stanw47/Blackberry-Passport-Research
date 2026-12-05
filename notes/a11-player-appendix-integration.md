# Appendix E - A11 integration/deployment scripts

| Script | Bytes | Role | Mapping | Disposition |
|---|---|---|---|---|
| player_apps/a11_player_start.sh | 2596 | A11 integration script (player_apps/a11_player_start.sh) | in-place player wrapper experiment; do not use final | A11-LEGACY |
| player_apps/a11_registrar.sh | 3909 | A11 integration script (player_apps/a11_registrar.sh) | stock installer/Apk2Bar + card staging; A11-INTEG | A11-INTEG |
| player_apps/a11_sync_cards.sh | 2693 | A11 integration script (player_apps/a11_sync_cards.sh) | stock installer/Apk2Bar + card staging; A11-INTEG | A11-INTEG |
| player_apps/finish_player_hook.sh | 1147 | A11 integration script (player_apps/finish_player_hook.sh) | in-place mapping/recovery experiment; not final | A11-LEGACY |
| player_apps/install_player_apps.sh | 3956 | A11 integration script (player_apps/install_player_apps.sh) | A11 validation/deployment helper | A11-SUPPORT |
| player_apps/rewrite_hook.sh | 1001 | A11 integration script (player_apps/rewrite_hook.sh) | in-place mapping/recovery experiment; not final | A11-LEGACY |
| player_apps/run_zygote.sh | 2247 | A11 integration script (player_apps/run_zygote.sh) | A11 env/zygote; devuser/on-demand; A11-CORE | A11-CORE |
| inplace/a11_init_player.sh | 2500 | A11 integration script (inplace/a11_init_player.sh) | A11 validation/deployment helper | A11-SUPPORT |
| inplace/add_pathtrust.sh | 495 | A11 integration script (inplace/add_pathtrust.sh) | pathtrust marks for modified player binaries; only for in-place experiment | A11-SUPPORT |
| inplace/check_pathtrust.sh | 439 | A11 integration script (inplace/check_pathtrust.sh) | pathtrust marks for modified player binaries; only for in-place experiment | A11-SUPPORT |
| inplace/fix_a11_init.sh | 684 | A11 integration script (inplace/fix_a11_init.sh) | in-place mapping/recovery experiment; not final | A11-LEGACY |
| inplace/install_pathtrust_addon.sh | 867 | A11 integration script (inplace/install_pathtrust_addon.sh) | pathtrust marks for modified player binaries; only for in-place experiment | A11-SUPPORT |
| inplace/map_a11_player.sh | 9865 | A11 integration script (inplace/map_a11_player.sh) | in-place mapping/recovery experiment; not final | A11-LEGACY |
| inplace/mark_a11_tree.sh | 665 | A11 integration script (inplace/mark_a11_tree.sh) | pathtrust marks for modified player binaries; only for in-place experiment | A11-SUPPORT |
| inplace/mark_check_pathtrust.sh | 300 | A11 integration script (inplace/mark_check_pathtrust.sh) | pathtrust marks for modified player binaries; only for in-place experiment | A11-SUPPORT |
| inplace/restore_player_libs.sh | 2884 | A11 integration script (inplace/restore_player_libs.sh) | in-place mapping/recovery experiment; not final | A11-LEGACY |
| inplace/show_a11_log.sh | 362 | A11 integration script (inplace/show_a11_log.sh) | A11 validation/deployment helper | A11-SUPPORT |
| player_legacy/a11_player_start.sh | 3235 | A11 integration script (player_legacy/a11_player_start.sh) | in-place player wrapper experiment; do not use final | A11-LEGACY |
| player_legacy/a11_registrar.sh | 3911 | A11 integration script (player_legacy/a11_registrar.sh) | stock installer/Apk2Bar + card staging; A11-INTEG | A11-INTEG |
| player_legacy/a11_sync_cards.sh | 2695 | A11 integration script (player_legacy/a11_sync_cards.sh) | stock installer/Apk2Bar + card staging; A11-INTEG | A11-INTEG |
| player_legacy/install_player_hook.sh | 3889 | A11 integration script (player_legacy/install_player_hook.sh) | in-place player wrapper experiment; do not use final | A11-LEGACY |
| player_legacy/uninstall_player_hook.sh | 543 | A11 integration script (player_legacy/uninstall_player_hook.sh) | in-place player wrapper experiment; do not use final | A11-LEGACY |
| art/control_relay.sh | 2663 | A11 root/relay script (control_relay.sh) | correct parallel/on-demand architecture; root relay -> devuser A11 | A11-CORE |
| art/a11_on_demand.sh | 1689 | A11 root/relay script (a11_on_demand.sh) | correct parallel/on-demand architecture; root relay -> devuser A11 | A11-CORE |
| art/a11_boot.sh | 769 | A11 root/relay script (a11_boot.sh) | devuser headless boot; validation only | A11-OPT |
| art/a11_incoming.sh | 726 | A11 root/relay script (a11_incoming.sh) | validation/restore helper | A11-SUPPORT |
| art/a11_restore_43.sh | 765 | A11 root/relay script (a11_restore_43.sh) | validation/restore helper | A11-SUPPORT |
| art/a11boot_start.sh | 1241 | A11 root/relay script (a11boot_start.sh) | AutoRoot /var/addons addon; optional/legacy; not final stock-card path | A11-OPT |
| art/a11_boot_hook_install.sh | 1291 | A11 root/relay script (a11_boot_hook_install.sh) | validation/restore helper | A11-SUPPORT |
| art/a11_boot_hook_uninstall.sh | 481 | A11 root/relay script (a11_boot_hook_uninstall.sh) | validation/restore helper | A11-SUPPORT |
| art/install_navigatorshell_shim.sh | 897 | A11 root/relay script (install_navigatorshell_shim.sh) | validation/restore helper | A11-SUPPORT |
| art/restore_navigatorshell.sh | 422 | A11 root/relay script (restore_navigatorshell.sh) | validation/restore helper | A11-SUPPORT |
