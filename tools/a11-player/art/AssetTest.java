import android.content.res.AssetManager;
import android.content.res.Configuration;
import android.content.res.Resources;
import android.content.res.XmlResourceParser;
import android.util.DisplayMetrics;

public class AssetTest {
    public static void check(String path) {
        System.out.println("ASSETTEST start " + path);
        try {
            AssetManager am = new AssetManager();
            int cookie = am.addAssetPath(path);
            System.out.println("ASSETTEST cookie=" + cookie);
            XmlResourceParser p = am.openXmlResourceParser(cookie,
                    "AndroidManifest.xml");
            System.out.println("ASSETTEST parser=" + p);
            DisplayMetrics dm = new DisplayMetrics();
            dm.setToDefaults();
            Resources r = new Resources(am, dm, new Configuration());
            System.out.println("ASSETTEST resources=" + r);
            int id = r.getIdentifier("config_mobile_hotspot_provision_app",
                    "string", "android");
            System.out.println("ASSETTEST id=" + id);
            if (id != 0)
                System.out.println("ASSETTEST value=" + r.getString(id));
            try {
                android.content.pm.PackageParser.PackageLite lite =
                        android.content.pm.PackageParser.parsePackageLite(
                                new java.io.File(path), 0);
                System.out.println("ASSETTEST lite=" + lite);
            } catch (Throwable t) {
                System.out.println("ASSETTEST parsePackageLite FAILED");
                t.printStackTrace();
            }
            try {
                android.content.pm.PackageParser pp =
                        new android.content.pm.PackageParser();
                Object pkg = pp.parsePackage(new java.io.File(path), 0);
                System.out.println("ASSETTEST package=" + pkg);
            } catch (Throwable t) {
                System.out.println("ASSETTEST parsePackage FAILED");
                t.printStackTrace();
            }
            try {
                System.out.println("ASSETTEST ppu begin");
                Class<?> pti = Class.forName(
                        "android.content.pm.parsing.result.ParseTypeImpl");
                Object input = pti.getMethod("forParsingWithoutPlatformCompat")
                        .invoke(null);
                Class<?> ppu = Class.forName(
                        "android.content.pm.parsing.ParsingPackageUtils");
                Class<?> cbCls = Class.forName(
                        "android.content.pm.parsing.ParsingPackageUtils$Callback");
                Class<?> pi = Class.forName(
                        "android.content.pm.parsing.result.ParseInput");
                Class<?> ppi = Class.forName(
                        "android.content.pm.parsing.ParsingPackageImpl");
                java.lang.reflect.Constructor<?> pctor = null;
                for (java.lang.reflect.Constructor<?> c : ppi.getConstructors()) {
                    if (c.getParameterCount() == 4) { pctor = c; break; }
                }
                System.out.println("ASSETTEST ppi ctor=" + pctor);
                final java.lang.reflect.Constructor<?> pc = pctor;
                Object cb = java.lang.reflect.Proxy.newProxyInstance(
                        ppu.getClassLoader(), new Class<?>[] { cbCls },
                        new java.lang.reflect.InvocationHandler() {
                            public Object invoke(Object proxy,
                                    java.lang.reflect.Method method, Object[] args) {
                                try {
                                    if ("hasFeature".equals(method.getName()))
                                        return Boolean.FALSE;
                                    if ("startParsingPackage".equals(method.getName()))
                                        return pc.newInstance(args[0], args[1],
                                                args[2], args[3]);
                                } catch (Throwable t) {
                                    System.out.println("ASSETTEST cb error");
                                    t.printStackTrace();
                                }
                                return null;
                            }
                        });
                java.lang.reflect.Constructor<?> ctor = ppu.getConstructor(
                        boolean.class, String[].class,
                        android.util.DisplayMetrics.class, cbCls);
                Object parser = ctor.newInstance(false, new String[0],
                        new android.util.DisplayMetrics(), cb);
                System.out.println("ASSETTEST ppu parser=" + parser);
                java.lang.reflect.Method parse = ppu.getMethod("parsePackage",
                        pi, java.io.File.class, int.class);
                parse.invoke(parser, input, new java.io.File(path), 0);
                boolean ok = (Boolean) pti.getMethod("isSuccess").invoke(input);
                System.out.println("ASSETTEST ppu success=" + ok);
                if (!ok) {
                    System.out.println("ASSETTEST ppu msg="
                            + pti.getMethod("getErrorMessage").invoke(input));
                    Exception e = (Exception) pti.getMethod("getException")
                            .invoke(input);
                    if (e != null)
                        e.printStackTrace();
                }            } catch (Throwable t) {
                System.out.println("ASSETTEST ppu FAILED");
                t.printStackTrace();
            }
            try {
                System.out.println("ASSETTEST verify begin");
                Class<?> asv = Class.forName(
                        "android.util.apk.ApkSignatureVerifier");
                int scheme = 3;
                try {
                    scheme = (Integer) asv.getMethod(
                            "getMinimumSignatureSchemeVersionForTargetSdk",
                            int.class).invoke(null, 30);
                } catch (Throwable t) { }
                System.out.println("ASSETTEST verify scheme=" + scheme);
                Object sd = asv.getMethod("verify", String.class, int.class)
                        .invoke(null, path, scheme);
                System.out.println("ASSETTEST verify ok " + sd);
            } catch (Throwable t) {
                System.out.println("ASSETTEST verify FAILED");
                t.printStackTrace();
            }
        } catch (Throwable t) {
            t.printStackTrace();
        }
        System.out.println("ASSETTEST done");
    }
    public static void checkWhenReady(final String path) {
        new Thread(new Runnable() {
            public void run() {
                System.out.println("ASSETTEST async thread start");
                try {
                    Object binder = null;
                    for (int i = 0; i < 1200; i++) {
                        binder = android.os.ServiceManager.checkService("permissionmgr");
                        if (binder != null)
                            break;
                        try { Thread.sleep(500); } catch (InterruptedException e) { }
                    }
                    System.out.println("ASSETTEST permissionmgr binder=" + binder);
                    if (binder != null) {
                        Class<?> stub = Class.forName("android.permission.IPermissionManager$Stub");
                        java.lang.reflect.Method asI = stub.getMethod("asInterface",
                                android.os.IBinder.class);
                        Object proxy = asI.invoke(null, binder);
                        java.lang.reflect.Field f = android.app.ActivityThread.class
                                .getDeclaredField("sPermissionManager");
                        f.setAccessible(true);
                        f.set(null, proxy);
                        System.out.println("ASSETTEST pm now="
                                + android.app.ActivityThread.getPermissionManager());
                    }
                } catch (Throwable t) {
                    System.out.println("ASSETTEST pm setup failed");
                    t.printStackTrace();
                }
                System.out.println("ASSETTEST async starting parse");
                check(path);
            }
        }).start();
    }
}