# Recovery state (must reboot to continue)

The unsigned system-player BAR install invalidated the launcher signature
check; AutoRoot root depends on the player start chain, so root is gone.
Recovery is staged but **not executed** (only the user reboots):

1. `/accounts/devuser/a11bar/sys.android.exact.213.bar` - 88,614,961 B,
   1,084 assets, 0 asset digest mismatches against the stock MANIFEST,
   original RDK/AUTHOR signatures, version 10.3.3.213.
2. `/var/rootdata/install.sh` - AutoRoot boot script modified to write an
   installer `action::install` job for the exact BAR as uid 100131000 before
   its normal work; fallback `action::uninstall` + retry if the installer
   refuses the downgrade.
3. On next boot the installer restores the signed stock player; the launcher
   verify path should accept it; AutoRoot/root should return; the QNX UI
   should be back.

Do not modify the player start path again without an independent root path.
