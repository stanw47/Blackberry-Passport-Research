# Patch services.jar so PowerManagerService.shutdownOrRebootInternal()
# is a no-op.  Android must never power-cycle the retail QNX device; the
# reboot path also aborts in the shutdown dialog (VirtualRefBasePtr.nIncStrong).
#
#   com.android.server.power.PowerManagerService.shutdownOrRebootInternal
#   classes2.dex @ 0x38f9b0
#   old: 1b 00 4a 1d 01 00   const-string/jumbo v0, "userspace"
#   new: 0e 00 00 00 00 00   return-void; nop; nop
#
# Usage: python patch_services_no_reboot.py <in.jar> <out.jar>
import os
import subprocess
import sys

here = os.path.dirname(os.path.abspath(__file__))
tool = os.path.join(here, "patch_framework_dex_bytes.py")

if len(sys.argv) != 3:
    print("usage: patch_services_no_reboot.py <in.jar> <out.jar>")
    raise SystemExit(2)

subprocess.check_call([
    sys.executable, tool, sys.argv[1], sys.argv[2],
    "classes2.dex", "0x38f9b0", "0e0000000000",
])
