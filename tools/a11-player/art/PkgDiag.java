import android.content.Intent;
import android.content.pm.PackageInfo;
import android.content.pm.ResolveInfo;
import java.lang.reflect.Method;
import java.util.List;

/** Boot-time package-resolution diagnostic, called from the native watcher. */
public class PkgDiag {
    private static void p(String s) {
        System.err.println("PKGDIAG " + s);
    }

    public static void dump() {
        try {
            Class<?> ag = Class.forName("android.app.AppGlobals");
            Object ipm = ag.getMethod("getPackageManager").invoke(null);
            p("ipm=" + ipm);
            if (ipm != null) {
                Class<?> ipmc = Class.forName("android.content.pm.IPackageManager");
                try {
                    Method gi = ipmc.getMethod("getPackageInfo",
                            String.class, int.class, int.class);
                    Object pi = gi.invoke(ipm, "com.android.launcher3", 0, 0);
                    p("getPackageInfo=" + pi);
                    if (pi instanceof PackageInfo) {
                        PackageInfo info = (PackageInfo) pi;
                        p("pkg=" + info.packageName + " acts="
                                + (info.activities == null ? -1
                                        : info.activities.length));
                        if (info.activities != null) {
                            for (int i = 0; i < info.activities.length
                                    && i < 6; i++) {
                                p("act[" + i + "]="
                                        + info.activities[i].name
                                        + " enabled="
                                        + info.activities[i].enabled
                                        + " exported="
                                        + info.activities[i].exported);
                            }
                        }
                    }
                } catch (Throwable t) {
                    p("getPackageInfo threw " + t);
                }
                Intent home = new Intent(Intent.ACTION_MAIN);
                home.addCategory(Intent.CATEGORY_HOME);
                try {
                    Method qi = ipmc.getMethod("queryIntentActivities",
                            Intent.class, String.class, int.class, int.class);
                    Object r = qi.invoke(ipm, home, null, 0, 0);
                    List<?> list = (List<?>) r;
                    p("homeCount=" + (list == null ? -1 : list.size()));
                    if (list != null) {
                        for (int i = 0; i < list.size() && i < 8; i++) {
                            ResolveInfo ri = (ResolveInfo) list.get(i);
                            p("home[" + i + "]="
                                    + ri.activityInfo.packageName + "/"
                                    + ri.activityInfo.name);
                        }
                    }
                } catch (Throwable t) {
                    p("queryIntentActivities threw " + t);
                }
                try {
                    Class<?> amc = Class.forName("android.app.ActivityManager");
                    Method gs = amc.getMethod("getService");
                    Object am = gs.invoke(null);
                    p("am=" + am);
                } catch (Throwable t) {
                    p("am threw " + t);
                }
            }
            p("done");
        } catch (Throwable t) {
            t.printStackTrace();
        }
    }
}
