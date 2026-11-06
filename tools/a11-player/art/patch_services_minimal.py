# Minimal A11 services.jar patch for the QNX container.
#
# Disables the default notification assistant binding.  ExtServices is a
# manifest-only stub in this profile; without this patch NotificationManager
# still starts an empty ExtServices process, which costs memory and crashes
# under the 3 GB budget.
#
# Usage: python patch_services_minimal.py <in.jar> <out.jar>
import os
import subprocess
import sys

here = os.path.dirname(os.path.abspath(__file__))
tool = os.path.join(here, "patch_services_method.py")
cls = "Lcom/android/server/notification/NotificationManagerService$NotificationAssistants;"

if len(sys.argv) != 3:
    print("usage: patch_services_minimal.py <in.jar> <out.jar>")
    raise SystemExit(2)

src, dst = sys.argv[1], sys.argv[2]
tmp = dst + ".tmp"

subprocess.check_call([
    sys.executable, tool, src, tmp, cls,
    "loadDefaultsFromConfig", "()V", "void",
])
subprocess.check_call([
    sys.executable, tool, tmp, dst, cls,
    "resetDefaultAssistantsIfNecessary", "()V", "void",
])
os.remove(tmp)
