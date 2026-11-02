import android.content.Intent;
import java.lang.reflect.Field;
import java.lang.reflect.Method;
import java.util.ArrayList;
import java.util.List;

/** In-process HOME-resolution diagnostic (no binder), loaded from faketest.jar. */
public class PkgDiag2 {
    private static void p(String s) {
        System.err.println("PKGDIAG2 " + s);
    }

    private static void dumpUserState(Object us) {
        if (us == null) {
            p("us=null");
            return;
        }
        try {
            for (Field f : us.getClass().getFields()) {
                String n = f.getName();
                if (n.equals("installed") || n.equals("enabled")
                        || n.equals("stopped") || n.equals("hidden")
                        || n.equals("suspended")
                        || n.equals("blockUninstall")) {
                    p("us." + n + "=" + f.get(us));
                }
            }
        } catch (Throwable t) {
            p("userState fields threw " + t);
        }
    }

    public static void dump(ClassLoader cl) {
        try {
            Class<?> pmic = Class.forName(
                    "android.content.pm.PackageManagerInternal", true, cl);
            Class<?> lsc = Class.forName("com.android.server.LocalServices", true, cl);
            Object pmi = lsc.getMethod("getService", Class.class)
                    .invoke(null, pmic);
            p("pmi=" + pmi);
            if (pmi == null) {
                p("done (no pmi)");
                return;
            }
            try {
                Method gp = pmic.getMethod("getPackage", String.class);
                Object pkg = gp.invoke(pmi, "a11.home");
                p("a11pkg=" + pkg);
                pkg = gp.invoke(pmi, "com.android.launcher3");
                p("pkg=" + pkg);
                if (pkg != null) {
                    Method ga = pkg.getClass().getMethod("getActivities");
                    Object acts = ga.invoke(pkg);
                    p("activities=" + (acts instanceof List
                            ? ((List<?>) acts).size() : acts));
                }
            } catch (Throwable t) {
                p("getPackage threw " + t);
            }
            try {
                Method gps = pmic.getMethod("getPackageSetting", String.class);
                Object ps = gps.invoke(pmi, "com.android.launcher3");
                p("setting=" + ps);
                if (ps != null) {
                    Method rus = ps.getClass().getMethod("readUserState", int.class);
                    dumpUserState(rus.invoke(ps, 0));
                }
            } catch (Throwable t) {
                p("getPackageSetting threw " + t);
            }
            Intent home = new Intent(Intent.ACTION_MAIN);
            home.addCategory(Intent.CATEGORY_HOME);
            Intent launcher = new Intent(Intent.ACTION_MAIN);
            launcher.addCategory(Intent.CATEGORY_LAUNCHER);
            try {
                Method q = pmic.getMethod("queryIntentActivities",
                        Intent.class, String.class, int.class, int.class,
                        int.class);
                Object r = q.invoke(pmi, home, null, 0, 0, 1000);
                List<?> list = (List<?>) r;
                p("homeCount=" + (list == null ? -1 : list.size()));
                if (list != null) {
                    for (int i = 0; i < list.size() && i < 5; i++)
                        p("home[" + i + "]=" + list.get(i));
                }
                Object rl = q.invoke(pmi, launcher, null, 0, 0, 1000);
                List<?> ll = (List<?>) rl;
                p("launcherCount=" + (ll == null ? -1 : ll.size()));
                Object r2 = q.invoke(pmi, home, null, 0x00020000, 0, 1000);
                List<?> l2 = (List<?>) r2;
                p("homeAllCount=" + (l2 == null ? -1 : l2.size()));
            } catch (Throwable t) {
                p("queryIntentActivities threw " + t);
            }
            try {
                Method gh = pmic.getMethod("getHomeActivitiesAsUser",
                        List.class, int.class);
                ArrayList<Object> out = new ArrayList<Object>();
                Object cn = gh.invoke(pmi, out, 0);
                p("homeComponent=" + cn + " list=" + out);
            } catch (Throwable t) {
                p("getHomeActivitiesAsUser threw " + t);
            }
            p("done");
        } catch (Throwable t) {
            t.printStackTrace();
        }
    }
}
