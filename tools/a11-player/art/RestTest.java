import java.lang.reflect.*;

public class RestTest {
    static Method declared(Class<?> c, String name, Class<?>... p) throws Exception {
        Method m = c.getDeclaredMethod(name, p);
        m.setAccessible(true);
        return m;
    }

    public static void threadTest() {
        Thread t = new Thread(new Runnable() { public void run() { System.out.println("CHILDTHREAD start"); for (int i = 0; i < 5; i++) System.out.println("CHILDTHREAD " + i + " hello" + i); } });
        t.start();
        try { t.join(); } catch (InterruptedException e) { }
        try {
            Class<?> dc = Class.forName("android.os.Debug");
            System.out.println("DBG " + dc.getMethod("isDebuggerConnected").invoke(null));
            Class<?> sc = Class.forName("android.os.SystemClock");
            System.out.println("CLK " + sc.getMethod("uptimeMillis").invoke(null));
            Class<?> bc = Class.forName("android.os.Binder");
            java.lang.reflect.Method bm = bc.getDeclaredMethod("blockUntilThreadAvailable");
            bm.setAccessible(true);
            bm.invoke(null);
            System.out.println("BND ok");
        } catch (Throwable tt) { System.out.println("REFTEST FAIL " + tt); }
        System.gc();
        System.out.println("CHILDTHREAD gc done");
        System.out.println("CHILDTHREAD done");
    }

    public static void main(String[] args) {
        try {
            String path = "/accounts/devuser/a11art/a11res.apk";
            Class<?> aaC = Class.forName("android.content.res.ApkAssets");
            Method load = declared(aaC, "loadFromPath", String.class, int.class);
            Object aa = load.invoke(null, path, 1);
            System.out.println("RESTEST: ApkAssets=" + aa);

            Object arr = Array.newInstance(aaC, 1);
            Array.set(arr, 0, aa);

            Class<?> amC = Class.forName("android.content.res.AssetManager");
            Field sys = amC.getDeclaredField("sSystemApkAssets");
            sys.setAccessible(true);
            sys.set(null, arr);
            Class<?> asC = Class.forName("android.util.ArraySet");
            Object aset = asC.getDeclaredConstructor().newInstance();
            Field sysset = amC.getDeclaredField("sSystemApkAssetsSet");
            sysset.setAccessible(true);
            sysset.set(null, aset);
            Constructor<?> ctor = amC.getDeclaredConstructor(boolean.class);
            ctor.setAccessible(true);
            Object am = ctor.newInstance(true);
            Object empty = Array.newInstance(aaC, 0);
            Method set = declared(amC, "setApkAssets", arr.getClass(), boolean.class);
            set.invoke(am, empty, false);
            System.out.println("RESTEST: setApkAssets ok");
            try {
            Class<?> dc = Class.forName("android.os.Debug");
            System.out.println("DBG " + dc.getMethod("isDebuggerConnected").invoke(null));
            Class<?> sc = Class.forName("android.os.SystemClock");
            System.out.println("CLK " + sc.getMethod("uptimeMillis").invoke(null));
            Class<?> bc = Class.forName("android.os.Binder");
            java.lang.reflect.Method bm = bc.getDeclaredMethod("blockUntilThreadAvailable");
            bm.setAccessible(true);
            bm.invoke(null);
            System.out.println("BND ok");
        } catch (Throwable tt) { System.out.println("REFTEST FAIL " + tt); }
        System.gc();
            System.out.println("RESTEST: GC done");

            Class<?> tvC = Class.forName("android.util.TypedValue");
            Object tv = tvC.getDeclaredConstructor().newInstance();
            Method get = declared(amC, "getResourceValue",
                                  int.class, int.class, tvC, boolean.class);
            Thread tt = new Thread(new Runnable() { public void run() { System.out.println("THREADSTART"); for (int i = 0; i < 5; i++) System.out.println("THREAD " + i + " hello" + i); } });
            tt.start(); tt.join();
            int[] ids = {0x0111002d, 0x01010000, 0x01040000, 0x7f010000};
            for (int id : ids) {
                Object r = get.invoke(am, id, 0, tv, true);
                System.out.println("RESTEST: id=0x" + Integer.toHexString(id)
                                   + " -> " + r + " tv=" + tv);
            }
        } catch (Throwable t) {
            System.out.println("RESTEST: FAILED");
            t.printStackTrace();
        }
    }
}
