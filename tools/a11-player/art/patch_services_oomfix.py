# Patch services.jar for the QNX A11 bring-up:
#
# 1. OomAdjuster.updateUidsLocked() -> no-op.  A null UidRecord in the
#    temporary active-UID array otherwise kills the android.display thread.
# 2. ProcessList$KillHandler.handleMessage() -> no-op.  The lmkd reconnect
#    message retries every second and floods the log/CPU because QNX cannot
#    create Android's SOCK_SEQPACKET local socket.
#
# A11 does not rely on AMS OOM/kill bookkeeping: the QNX-side guard owns
# memory protection.
#
# Usage: python patch_services_oomfix.py <in.jar> <out.jar>
import os
import subprocess
import sys

here = os.path.dirname(os.path.abspath(__file__))
tool = os.path.join(here, "patch_services_method.py")

if len(sys.argv) != 3:
    print("usage: patch_services_oomfix.py <in.jar> <out.jar>")
    raise SystemExit(2)

src, dst = sys.argv[1], sys.argv[2]
tmp = dst + ".tmp"

subprocess.check_call([
    sys.executable, tool, src, tmp,
    "Lcom/android/server/am/OomAdjuster;",
    "updateUidsLocked",
    "(Lcom/android/server/am/ActiveUids;J)V",
    "void",
])
subprocess.check_call([
    sys.executable, tool, tmp, dst,
    "Lcom/android/server/am/ProcessList$KillHandler;",
    "handleMessage",
    "(Landroid/os/Message;)V",
    "void",
])
os.remove(tmp)
