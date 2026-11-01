import android.content.Intent;
import java.lang.reflect.Method;
import java.util.ArrayList;
import java.util.List;

/** In-process HOME-resolution diagnostic (no binder), loaded from faketest.jar. */
public class PkgDiag2 {
    private static void p(String s) {
        System.err.println("PKGDIAG2 " + s);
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
            Intent home = new Intent(Intent.ACTION_MAIN);
            home.addCategory(Intent.CATEGORY_HOME);
            try {
                Method q = pmic.getMethod("queryIntentActivities",
                        Intent.class, String.class, int.class, int.class,
                        int.class);
                Object r = q.invoke(pmi, home, null, 0, 0, 1000);
                List<?> list = (List<?>) r;
                p("homeCount=" + (list == null ? -1 : list.size()));
                if (list != null) {
                    for (int i = 0; i < list.size() && i < 8; i++)
                        p("home[" + i + "]=" + list.get(i));
                }
            } catch (Throwable t) {
                p("queryIntentActivities threw " + t);
            }
            try {
                Method gh = pmic.getMethod("getHomeActivitiesAsUser",
                        List.class, int.class);
                Object cn = gh.invoke(pmi, new ArrayList<Object>(), 0);
                p("homeComponent=" + cn);
            } catch (Throwable t) {
                p("getHomeActivitiesAsUser threw " + t);
            }
            try {
                Method gp = pmic.getMethod("getPackageInfo",
                        String.class, int.class, int.class);
                Object pi = gp.invoke(pmi, "com.android.launcher3", 0, 0);
                p("pkgInfo=" + pi);
            } catch (Throwable t) {
                p("getPackageInfo threw " + t);
            }
            p("done");
        } catch (Throwable t) {
            t.printStackTrace();
        }
    }
}
