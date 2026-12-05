import android.content.ComponentName;
import android.content.Context;
import android.content.Intent;
import android.content.pm.ActivityInfo;
import android.content.pm.ApplicationInfo;
import android.content.pm.PackageInfo;
import android.content.pm.PackageManager;
import android.content.res.AssetManager;
import android.content.res.Configuration;
import android.content.res.Resources;
import android.graphics.Bitmap;
import android.graphics.Canvas;
import android.graphics.Color;
import android.graphics.Paint;
import android.graphics.Typeface;
import android.graphics.drawable.Drawable;
import android.os.Binder;
import android.os.Bundle;
import android.os.Handler;
import android.os.IBinder;
import android.os.IInterface;
import android.os.Looper;
import android.os.Parcel;
import android.os.Parcelable;
import android.os.Process;
import android.os.RemoteException;
import android.os.UserHandle;
import android.util.Base64;
import android.util.DisplayMetrics;
import android.view.View;

import java.io.ByteArrayOutputStream;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.File;
import java.io.FileDescriptor;
import java.io.FileInputStream;
import java.io.FileOutputStream;
import java.io.IOException;
import java.io.InputStream;
import java.lang.reflect.Constructor;
import java.lang.reflect.Field;
import java.lang.reflect.InvocationHandler;
import java.lang.reflect.InvocationTargetException;
import java.lang.reflect.Method;
import java.lang.reflect.Proxy;
import java.net.InetAddress;
import java.net.ServerSocket;
import java.net.Socket;
import java.net.URLDecoder;
import java.security.MessageDigest;
import java.util.ArrayList;
import java.util.Enumeration;
import java.util.HashMap;
import java.util.List;
import java.util.Locale;
import java.util.Map;
import java.util.concurrent.atomic.AtomicBoolean;
import java.util.zip.ZipEntry;
import java.util.zip.ZipFile;

/**
 * Minimal socket bridge for the one cross-process Binder flow that matters for
 * bringing up an app on QNX:
 *
 *   app child: IActivityManager.attachApplication(IApplicationThread, long)
 *   system_server: ActivityManagerService.attachApplicationLocked(...)
 *   system_server -> app: IApplicationThread.bindApplication(...)
 *                                       .scheduleLaunchActivity(...)
 *
 * The app's IApplicationThread is a local Binder object; it is kept in the app
 * process.  system_server gets a java.lang.reflect.Proxy for it whose calls are
 * serialized as Parcel values over 127.0.0.1:4461.  The app side rebuilds the
 * arguments and invokes its local ApplicationThread.  No other Binder
 * transactions are bridged.
 */
public class A11Bridge {
    private static final int PORT = 4461;
    private static final String AM_DESCRIPTOR = "android.app.IActivityManager";
    private static final ClassLoader CL = A11Bridge.class.getClassLoader();
    /* The Passport card is 1440x1440.  Render the Android surface at the
     * native square size; the whole app must fill the card even if distorted.
     * Memory pressure is handled by trimming services, not by changing the
     * app's layout/aspect ratio. */
    private static final int FRAME_W = 1440;
    private static final int FRAME_H = 1440;

    private static boolean sServerStarted;
    private static boolean sAppInstalled;
    private static volatile Object sAppThread;
    private static volatile DataOutputStream sAppOut;
    private static volatile DataInputStream sAppIn;
    private static IBinder sLocalBinder;
    private static Class<?> sIat;
    private static int sAttachCode = -1;

    private static void say(String s) {
        System.err.println("A11BRIDGE " + s);
    }

    private static Class<?> iat() {
        if (sIat == null) {
            try {
                sIat = Class.forName("android.app.IApplicationThread");
            } catch (Throwable t) {
                say("no IApplicationThread: " + t);
            }
        }
        return sIat;
    }

    private static Method findMethod(Class<?> c, String name, int nargs) {
        for (Class<?> k = c; k != null; k = k.getSuperclass()) {
            for (Method m : k.getDeclaredMethods()) {
                if (m.getName().equals(name) && m.getParameterTypes().length == nargs) {
                    return m;
                }
            }
        }
        return null;
    }

    private static Method findIatMethod(String name, int nargs) {
        Class<?> c = iat();
        if (c == null) {
            return null;
        }
        for (Method m : c.getMethods()) {
            if (m.getName().equals(name) && m.getParameterTypes().length == nargs) {
                return m;
            }
        }
        return null;
    }

    private static Object defaultValue(Class<?> t) {
        if (t == void.class) return null;
        if (t == boolean.class) return Boolean.FALSE;
        if (t == byte.class) return Byte.valueOf((byte) 0);
        if (t == short.class) return Short.valueOf((short) 0);
        if (t == int.class) return Integer.valueOf(0);
        if (t == long.class) return Long.valueOf(0L);
        if (t == float.class) return Float.valueOf(0f);
        if (t == double.class) return Double.valueOf(0d);
        if (t == char.class) return Character.valueOf((char) 0);
        return null;
    }

    private static String currentProcessName() {
        try {
            Class<?> at = Class.forName("android.app.ActivityThread");
            Method m = at.getMethod("currentProcessName");
            Object s = m.invoke(null);
            if (s != null) {
                return (String) s;
            }
        } catch (Throwable ignored) {
        }
        return "a11.home";
    }

    private static void writeArg(Parcel p, Object a, boolean nullIt) {
        if (nullIt || a == null) {
            p.writeValue(null);
            return;
        }
        if (a.getClass().isArray() || a instanceof Parcelable || a instanceof String
                || a instanceof Number || a instanceof Boolean || a instanceof List
                || a instanceof Bundle) {
            p.writeValue(a);
            return;
        }
        /* Interfaces (IInstrumentationWatcher, IUiAutomationConnection,
         * IVoiceInteractor) and Map<String,IBinder> have no generic Parcel
         * representation; the app can start without them. */
        p.writeValue(null);
    }

    private static byte[] buildFrame(String name, Object[] args) {
        Parcel p = Parcel.obtain();
        try {
            p.writeString(name);
            int n = args == null ? 0 : args.length;
            p.writeInt(n);
            for (int i = 0; i < n; i++) {
                boolean nullIt = false;
                if ("bindApplication".equals(name) && (i == 6 || i == 7 || i == 15)) {
                    nullIt = true;
                }
                if ("scheduleLaunchActivity".equals(name) && (i == 1 || i == 8
                        || i == 12 || i == 13)) {
                    nullIt = true;
                }
                writeArg(p, args[i], nullIt);
            }
            byte[] b = p.marshall();
            say("send " + name + " frame=" + b.length);
            return b;
        } finally {
            p.recycle();
        }
    }

    private interface FrameSink {
        void send(String name, Object[] args);
    }

    private static final class StreamSink implements FrameSink {
        private final DataOutputStream out;

        StreamSink(DataOutputStream o) {
            out = o;
        }

        @Override
        public void send(String name, Object[] args) {
            byte[] b = buildFrame(name, args);
            try {
                synchronized (out) {
                    out.writeInt(b.length);
                    out.write(b);
                    out.flush();
                }
            } catch (IOException e) {
                say("send " + name + ": " + e);
            }
        }
    }

    private static final class NativeSink implements FrameSink {
        @Override
        public void send(String name, Object[] args) {
            nativeSendFrame(buildFrame(name, args));
        }
    }

    /* The ClientTransaction parcel contains system_server-local Binder
     * objects (the activity token, the assist token, the voice interactor,
     * and the client IApplicationThread).  They cannot cross the socket
     * without a binder driver, so null the ones the app can substitute or
     * ignore before the Parcel is built. */
    private static void nullLaunchBinders(Object item) {
        if (item == null) {
            return;
        }
        say("transaction item " + item.getClass().getName());
        if (!item.getClass().getName().endsWith("LaunchActivityItem")) {
            return;
        }
        String[] names = {"mVoiceInteractor", "mAssistToken", "mProfilerInfo"};
        for (int i = 0; i < names.length; i++) {
            try {
                Field f = findField(item.getClass(), names[i]);
                if (f != null) {
                    f.setAccessible(true);
                    f.set(item, null);
                }
            } catch (Throwable t) {
                say("null " + names[i] + ": " + t);
            }
        }
    }

    private static void prepareTransaction(Object tx) {
        try {
            if (tx == null) {
                return;
            }
            Field f = findField(tx.getClass(), "mActivityToken");
            if (f != null) {
                f.setAccessible(true);
                f.set(tx, null);
            }
            Method gc = tx.getClass().getMethod("getCallbacks");
            Object callbacks = gc.invoke(tx);
            if (callbacks instanceof List) {
                List<?> list = (List<?>) callbacks;
                for (int i = 0; i < list.size(); i++) {
                    nullLaunchBinders(list.get(i));
                }
            }
            Method gl = tx.getClass().getMethod("getLifecycleStateRequest");
            nullLaunchBinders(gl.invoke(tx));
        } catch (Throwable t) {
            say("prepareTransaction: " + t);
        }
    }

    private static final class Handler implements InvocationHandler {
        private final FrameSink out;

        Handler(FrameSink o) {
            out = o;
        }

        @Override
        public Object invoke(Object proxy, Method method, Object[] args)
                throws Throwable {
            String n = method.getName();
            if ("asBinder".equals(n)) {
                if (sLocalBinder == null) {
                    sLocalBinder = new TokenBinder();
                }
                return sLocalBinder;
            }
            if ("bindApplication".equals(n) || "scheduleLaunchActivity".equals(n)) {
                out.send(n, args);
                return null;
            }
            if ("scheduleTransaction".equals(n)) {
                if (args != null && args.length == 1) {
                    prepareTransaction(args[0]);
                }
                out.send(n, args);
                return null;
            }
            say("proxy call " + n + "/" + (args == null ? 0 : args.length));
            return defaultValue(method.getReturnType());
        }
    }

    /* ---------------- system_server side ---------------- */

    /* Java ServerSocket/InetAddress is unusable in this process: the libcore
     * socket path returns EAFNOSUPPORT (errno 247).  The probe registers these
     * natives, which use a plain QNX socket for both listen and frame I/O. */
    private static native int nativeStartServer();

    private static native void nativeSendFrame(byte[] b);

    private static volatile String sTargetPackage;
    private static volatile String sTargetActivity;
    private static volatile boolean sTargetStarted;
    private static volatile boolean sDirectLaunchDone;
    private static boolean sLaunchWatcherStarted;
    private static IBinder sPackageBinder;
    /* Single-process app player: no system_server, no zygote fork, no Home.
     * A11_PLAYER=1 selects local direct launch and suppresses the bridge
     * attach to a non-existent ActivityManagerService. */
    private static volatile boolean sPlayerMode;
    private static volatile boolean sPlayerStarted;

    private static String readLaunchUri() {
        String data = System.getenv("ANDROID_DATA");
        String[] paths = new String[] {
                "/dev/shmem/a11_launch_uri",
                data != null ? data + "/a11_launch_uri" : null
        };
        for (int i = 0; i < paths.length; i++) {
            if (paths[i] == null)
                continue;
            try {
                FileInputStream in = new FileInputStream(paths[i]);
                byte[] b = new byte[4096];
                int n = in.read(b);
                in.close();
                if (n > 0) {
                    String s = new String(b, 0, n, "UTF-8").trim();
                    if (s.length() > 0)
                        return s;
                }
            } catch (Throwable ignored) {
            }
        }
        return null;
    }

    private static Context systemContext() {
        try {
            Class<?> at = Class.forName("android.app.ActivityThread");
            Method cur = at.getDeclaredMethod("currentActivityThread");
            cur.setAccessible(true);
            Object t = cur.invoke(null);
            Method gs = at.getDeclaredMethod("getSystemContext");
            gs.setAccessible(true);
            Object c = gs.invoke(t);
            if (c instanceof Context)
                return (Context) c;
            say("systemContext: getSystemContext null");
        } catch (InvocationTargetException e) {
            Throwable c = e.getCause();
            say("systemContext getSystemContext threw " + c);
            if (c != null) {
                c.printStackTrace();
                if (c.getCause() != null) {
                    say("systemContext getSystemContext cause "
                            + c.getCause());
                    c.getCause().printStackTrace();
                }
            }
        } catch (Throwable t) {
            say("systemContext getSystemContext: " + t);
            t.printStackTrace();
        }
        try {
            Class<?> at = Class.forName("android.app.ActivityThread");
            Method cur = at.getDeclaredMethod("currentActivityThread");
            cur.setAccessible(true);
            Object t = cur.invoke(null);
            Class<?> ci = Class.forName("android.app.ContextImpl");
            Method cs = ci.getDeclaredMethod("createSystemContext", at);
            cs.setAccessible(true);
            Object c = cs.invoke(null, t);
            if (c instanceof Context) {
                say("systemContext: created ContextImpl");
                return (Context) c;
            }
        } catch (InvocationTargetException e) {
            Throwable c = e.getCause();
            say("systemContext createSystemContext threw " + c);
            if (c != null) {
                c.printStackTrace();
                if (c.getCause() != null) {
                    say("systemContext createSystemContext cause "
                            + c.getCause());
                    c.getCause().printStackTrace();
                }
            }
        } catch (Throwable t) {
            say("systemContext createSystemContext: " + t);
            t.printStackTrace();
        }
        try {
            Object am = FakeServiceManager.peek("activity");
            Field f = findField(am.getClass(), "mContext");
            if (f != null) {
                f.setAccessible(true);
                Object c = f.get(am);
                if (c instanceof Context)
                    return (Context) c;
            }
        } catch (Throwable ignored) {
        }
        return null;
    }

    private static boolean isInstalledPackage(String pkg) {
        try {
            Context ctx = systemContext();
            if (ctx == null)
                return false;
            ctx.getPackageManager().getPackageInfo(pkg, 0);
            return true;
        } catch (Throwable t) {
            return false;
        }
    }

    private static void copyFile(File src, File dst) throws IOException {
        FileInputStream in = new FileInputStream(src);
        FileOutputStream out = new FileOutputStream(dst);
        byte[] b = new byte[65536];
        int n;
        try {
            while ((n = in.read(b)) > 0)
                out.write(b, 0, n);
        } finally {
            try {
                in.close();
            } catch (Throwable ignored) {
            }
            try {
                out.close();
            } catch (Throwable ignored) {
            }
        }
        dst.setReadable(true, false);
    }

    private static void extractNativeLibs(File apk, File libDir) {
        try {
            libDir.mkdirs();
            ZipFile z = new ZipFile(apk);
            try {
                Enumeration<? extends ZipEntry> e = z.entries();
                while (e.hasMoreElements()) {
                    ZipEntry ze = e.nextElement();
                    String name = ze.getName();
                    if (!name.startsWith("lib/armeabi-v7a/")
                            || ze.isDirectory())
                        continue;
                    String base = name.substring("lib/armeabi-v7a/".length());
                    if (base.indexOf('/') >= 0 || base.length() == 0)
                        continue;
                    File out = new File(libDir, base);
                    InputStream in = z.getInputStream(ze);
                    FileOutputStream fo = new FileOutputStream(out);
                    byte[] b = new byte[65536];
                    int n;
                    try {
                        while ((n = in.read(b)) > 0)
                            fo.write(b, 0, n);
                    } finally {
                        try {
                            in.close();
                        } catch (Throwable ignored) {
                        }
                        try {
                            fo.close();
                        } catch (Throwable ignored) {
                        }
                    }
                    out.setReadable(true, false);
                    out.setExecutable(true, false);
                }
            } finally {
                z.close();
            }
        } catch (Throwable t) {
            say("PMINSTALL libs: " + t);
        }
    }

    private static void createAppDataDirs(String dataRoot, String pkg) {
        File base = new File(dataRoot, "data/" + pkg);
        String[] sub = {"", "files", "cache", "databases", "shared_prefs",
                "no_backup", "code_cache", "app_webview", "lib"};
        for (int i = 0; i < sub.length; i++) {
            File d = new File(base, sub[i]);
            d.mkdirs();
            d.setReadable(true, false);
            d.setWritable(true, false);
            d.setExecutable(true, false);
        }
    }

    /* A card installed by the stock BB10 installer keeps its APK under
     * /apps/<dname>/android/<name>.apk, not in the A11 staging index.  Find
     * it by parsing the APK package name so first launch can install it into
     * A11's PackageManager. */
    private static File findCardApk(String pkg) {
        try {
            File apps = new File("/apps");
            File[] dirs = apps.listFiles();
            if (dirs == null)
                return null;
            for (int i = 0; i < dirs.length; i++) {
                if (!dirs[i].isDirectory())
                    continue;
                /* /apps/<dname> starts with the card Package-Name.  Skip the
                 * huge Amazon/Appstore cards instead of parsing every APK. */
                String dn = dirs[i].getName();
                if (!dn.startsWith(pkg + "."))
                    continue;
                File android = new File(dirs[i], "android");
                File[] fs = android.listFiles();
                if (fs == null)
                    continue;
                File candidate = null;
                for (int j = 0; j < fs.length; j++) {
                    if (!fs[j].isFile()
                            || !fs[j].getName().endsWith(".apk"))
                        continue;
                    candidate = fs[j];
                    try {
                        Object p = parseApkPackage(fs[j]);
                        if (p != null && pkg.equals(getField(p, "packageName"))) {
                            say("CARDAPK " + pkg + " -> " + fs[j]);
                            return fs[j];
                        }
                    } catch (Throwable ignored) {
                    }
                }
                /* Large/modern APKs (Telegram) can make PackageParser fail
                 * inside the A11 app child even though the APK is valid.  The
                 * stock installer names the card directory
                 * <package>.<application-id>, so the prefix match is
                 * authoritative enough to hand the APK to LoadedApk. */
                if (candidate != null) {
                    say("CARDAPK prefix " + pkg + " -> " + candidate);
                    return candidate;
                }
            }
        } catch (Throwable t) {
            say("CARDAPK " + pkg + ": " + t);
        }
        return null;
    }

    /* Keep a launch copy outside /system/app and /data/app.  The app child's
     * direct launch runs this APK inside the Home process, avoiding the
     * second A11 app process that exhausts Passport memory. */
    private static void stageRootApp(String pkg, File apk) {
        try {
            String root = System.getenv("ANDROID_ROOT");
            if (root == null || root.length() == 0)
                root = "/accounts/devuser/a11art/root";
            File stagedDir = new File(root, "a11staged/" + pkg);
            stagedDir.mkdirs();
            File dst = new File(stagedDir, pkg + ".apk");
            copyFile(apk, dst);
            dst.setReadable(true, false);
            String act = null;
            try {
                Object p = parseApkPackage(apk);
                act = launcherActivity(p, pkg);
            } catch (Throwable t) {
                say("STAGEROOT parse " + pkg + ": " + t);
            }
            if (act == null || act.length() == 0)
                act = pkg + ".MainActivity";
            File idx = new File(root, "app/index.txt");
            File idxDir = idx.getParentFile();
            if (idxDir != null)
                idxDir.mkdirs();
            boolean found = false;
            try {
                java.io.BufferedReader r = new java.io.BufferedReader(
                        new java.io.FileReader(idx));
                String line;
                while ((line = r.readLine()) != null) {
                    if (line.startsWith(pkg + "|")) {
                        found = true;
                        break;
                    }
                }
                r.close();
            } catch (Throwable ignored) {
            }
            if (!found) {
                FileOutputStream fo = new FileOutputStream(idx, true);
                try {
                    fo.write((pkg + "|" + act + "|"
                            + dst.getAbsolutePath() + "\n").getBytes("UTF-8"));
                } finally {
                    try {
                        fo.close();
                    } catch (Throwable ignored) {
                    }
                }
                idx.setReadable(true, false);
            }
            say("STAGEROOT pkg=" + pkg + " apk=" + dst + " act=" + act);
        } catch (Throwable t) {
            say("STAGEROOT " + pkg + ": " + t);
        }
    }

    /* 4.3-style install: copy into the A11 package store, extract the native
     * libs, create the data dirs, and ask PackageManagerService to scan it.
     * The card URI then launches through ActivityManager, not direct launch. */
    public static String installStagedPackage(String pkg) {
        File apk = indexedApkFor(pkg);
        if (apk == null)
            apk = findCardApk(pkg);
        if (isInstalledPackage(pkg)) {
            say("PMINSTALL already installed pkg=" + pkg
                    + " apk=" + apk);
            if (apk != null)
                stageRootApp(pkg, apk);
            return "ok";
        }
        if (apk == null)
            return "no-apk";
        String dataRoot = System.getenv("ANDROID_DATA");
        if (dataRoot == null || dataRoot.length() == 0)
            dataRoot = "/data";
        try {
            File appDir = new File(dataRoot, "app");
            appDir.mkdirs();
            File dst = new File(appDir, pkg + "-1.apk");
            copyFile(apk, dst);
            extractNativeLibs(apk, new File(dataRoot, "app-lib/" + pkg));
            createAppDataDirs(dataRoot, pkg);
            Object pms = FakeServiceManager.peek("package");
            if (pms == null) {
                say("PMINSTALL no package manager");
                return "no-pm";
            }
            say("PMINSTALL pkg=" + pkg + " apk=" + dst);
            Method[] ms = pms.getClass().getDeclaredMethods();
            boolean found = false;
            for (int i = 0; i < ms.length; i++) {
                Method m = ms[i];
                String mn = m.getName();
                if (!"scanPackageTracedLI".equals(mn)
                        && !"scanPackageLI".equals(mn))
                    continue;
                Class<?>[] pt = m.getParameterTypes();
                if (pt.length < 2)
                    continue;
                found = true;
                try {
                    m.setAccessible(true);
                    Object[] args = new Object[pt.length];
                    for (int j = 0; j < pt.length; j++) {
                        Class<?> c = pt[j];
                        if (c == File.class)
                            args[j] = dst;
                        else if (c == int.class)
                            args[j] = 0;
                        else if (c == long.class)
                            args[j] = System.currentTimeMillis();
                        else if (c == boolean.class)
                            args[j] = Boolean.FALSE;
                        else if ("android.os.UserHandle".equals(c.getName()))
                            args[j] = Process.myUserHandle();
                        else
                            args[j] = null;
                    }
                    say("PMINSTALL invoke " + m);
                    Object r = m.invoke(pms, args);
                    say("PMINSTALL result " + r);
                    forcePackageManager(systemContext());
                    if (isInstalledPackage(pkg)) {
                        stageRootApp(pkg, apk);
                        return "ok";
                    }
                } catch (Throwable t) {
                    say("PMINSTALL " + m + ": " + t);
                    if (t instanceof InvocationTargetException) {
                        Throwable cause = ((InvocationTargetException) t)
                                .getCause();
                        if (cause != null)
                            say("PMINSTALL cause: " + cause);
                    }
                }
            }
            if (!found) {
                for (int i = 0; i < ms.length; i++) {
                    String mn = ms[i].getName().toLowerCase();
                    if (mn.contains("scan") || mn.contains("install"))
                        say("PMM " + ms[i]);
                }
            }
            return "failed";
        } catch (Throwable t) {
            say("PMINSTALL failed: " + t);
            return "error:" + t;
        }
    }

    /* ---------------- QNX installer manifest registrar ----------------
     *
     * The stock BB10 install handler creates an unpacked BAR directory under
     * /var/android/<name> with the APK at android/<apk>, then writes
     *   apk::create_manifest
     *   uri::file:///var/android/<name>
     * to /pps/system/android/upd/current/apk_manifest_<id> and waits for
     *   apk::done_manifest
     *   result::success
     *   uri::...
     * The old 4.3 framework implemented this with Apk2Bar.  A11 has no such
     * service, so the bridge generates the same MANIFEST.MF and icons. */

    private static final String MANIFEST_REQUEST = "/dev/shmem/a11_manifest_request";
    private static final String MANIFEST_RESPONSE = "/dev/shmem/a11_manifest_response";
    /* 48x48 and 144x144 solid blue PNGs, used when the APK has no launcher PNG. */
    private static final String SOLID_PNG =
            "iVBORw0KGgoAAAANSUhEUgAAADAAAAAwCAYAAABXAvmHAAAAaElEQVR4nNXOURUAEADAwFkNmRRTmhA+vF2CG3PtQ5jESZzESZzESZzESZzESZzESZzESZzESZzESZzESZzESZzESZzESZzESZzESZzESZzESZzESZzESZzESZzESZzESZy/A68uLJQCUWy7Hl0AAAAASUVORK5CYII=";
    private static final String SOLID_PNG_144 =
            "iVBORw0KGgoAAAANSUhEUgAAAJAAAACQCAYAAADnRuK4AAABeUlEQVR4nO3UMREAIQADQXgbaMIYph8PXLvbp7vJXPv8Ax59r0MQEJkHIhEQiYBIBEQiIBIBkQiIREAkAiIREImASAREIiASAZEIiERAJAIiERCJgEgERCIgEgGRCIhEQCQCIhEQiYBIBEQiIBIBkQiIREAkAiIREImASAREIiASAZEIiERAJAIiERCJgEgERCIgEgGRCIhEQCQCIhEQiYBIBEQiIBIBkQiIREAkAiIREImASAREIiASAZEIiERAJAIiERCJgEgERCIgEgGRCIhEQCQCIhEQiYBIBEQiIBIBkQiIREAkAiIREImASAREIiASAZEIiERAJAIiERCJgEgERCIgEgGRCIhEQCQCIhEQiYBIBEQiIBIBkQiIREAkAiIREImASAREIiASAZEIiERAJAIiERCJgEgERCIgEgGRCIhEQCQCIhEQiYBIBEQiIBIBkQiIREAkAiIREImASAREIiASAZEIiERAJAIiERCJgEgERCIgRnEBGoMDER1xyu4AAAAASUVORK5CYII=";
    private static volatile boolean sManifestWatcherStarted;

    private static Context appContext() {
        try {
            View v = sHomeView;
            if (v != null) {
                Context c = v.getContext();
                if (c != null)
                    return c;
            }
        } catch (Throwable ignored) {
        }
        return systemContext();
    }

    /* /dev/shmem is not readable from the A11 namespace.  The launch-URI
     * handoff already writes both locations; the manifest handoff uses
     * $ANDROID_DATA as the primary path and /dev/shmem only as a fallback. */
    /* Debug/validation switch: force the normal ActivityManager launch and
     * keep the app child's INPROC watcher out of the way.  The eventual
     * target is to remove the in-process Home fallback when memory allows. */
    private static boolean forceAms() {
        /* Opt-in only.  The old A11_FORCE_AMS name is intentionally ignored:
         * the lean on-demand path must use the in-process direct launch. */
        return "1".equals(System.getenv("A11_USE_AMS"));
    }

    private static String dataPath(String name) {
        String data = System.getenv("ANDROID_DATA");
        if (data == null || data.length() == 0)
            data = "/data";
        return data + "/" + name;
    }

    private static String readTextFile(File f) {
        try {
            FileInputStream in = new FileInputStream(f);
            ByteArrayOutputStream out = new ByteArrayOutputStream();
            byte[] b = new byte[4096];
            int n;
            while ((n = in.read(b)) > 0)
                out.write(b, 0, n);
            in.close();
            return new String(out.toByteArray(), "UTF-8");
        } catch (Throwable t) {
            return null;
        }
    }

    private static void writeTextFile(File f, String text) throws IOException {
        File tmp = new File(f.getAbsolutePath() + ".tmp");
        FileOutputStream out = new FileOutputStream(tmp);
        try {
            out.write(text.getBytes("UTF-8"));
        } finally {
            try {
                out.close();
            } catch (Throwable ignored) {
            }
        }
        if (f.exists() && !f.delete()) {
            copyFile(tmp, f);
            tmp.delete();
        } else if (!tmp.renameTo(f)) {
            copyFile(tmp, f);
            tmp.delete();
        }
        f.setReadable(true, false);
    }

    private static String requestField(String text, String key) {
        if (text == null)
            return null;
        String[] lines = text.split("\n");
        for (int i = 0; i < lines.length; i++) {
            String s = lines[i].trim();
            if (s.startsWith(key + "="))
                return s.substring(key.length() + 1).trim();
        }
        return null;
    }

    private static void startManifestWatcher() {
        if (sManifestWatcherStarted)
            return;
        sManifestWatcherStarted = true;
        try {
            File lock = new File(dataPath("a11_manifest.lock"));
            if (lock.exists()) {
                long age = System.currentTimeMillis() - lock.lastModified();
                String pid = readTextFile(lock);
                if (age < 120000L
                        && pid != null && pid.trim().length() > 0
                        && new File("/proc/" + pid.trim()).exists()) {
                    say("MANIFEST watcher already owned by pid " + pid.trim());
                    return;
                }
                lock.delete();
            }
            if (!lock.createNewFile()) {
                say("MANIFEST watcher lock busy");
                return;
            }
            writeTextFile(lock, "" + Process.myPid());
        } catch (Throwable t) {
            say("MANIFEST lock: " + t);
        }
        Thread t = new Thread(new Runnable() {
            @Override
            public void run() {
                String last = "";
                say("MANIFEST watcher started pid=" + Process.myPid());
                for (;;) {
                    try {
                        File req = new File(dataPath("a11_manifest_request"));
                        if (!req.exists())
                            req = new File(MANIFEST_REQUEST);
                        if (req.exists()) {
                            String text = readTextFile(req);
                            String id = requestField(text, "id");
                            String dir = requestField(text, "dir");
                            if (id != null && dir != null && !id.equals(last)) {
                                last = id;
                                String result;
                                try {
                                    result = generateManifestForDir(dir);
                                } catch (Throwable e) {
                                    result = "failure 4";
                                    say("MANIFEST exception: " + e);
                                }
                                String resp = "id=" + id + "\nresult="
                                        + result + "\n";
                                writeTextFile(new File(dataPath(
                                        "a11_manifest_response")), resp);
                                try {
                                    writeTextFile(new File(MANIFEST_RESPONSE),
                                            resp);
                                } catch (Throwable ignored) {
                                }
                                say("MANIFEST id=" + id + " dir=" + dir
                                        + " -> " + result);
                            }
                        }
                    } catch (Throwable e) {
                        say("MANIFEST watcher: " + e);
                    }
                    try {
                        Thread.sleep(400);
                    } catch (InterruptedException ignored) {
                    }
                }
            }
        }, "a11-manifest-watcher");
        t.setDaemon(true);
        t.start();
    }

    private static Object parseApkPackage(File apk) throws Exception {
        Class<?> ppCls = Class.forName("android.content.pm.PackageParser");
        Object pp = ppCls.getDeclaredConstructor().newInstance();
        try {
            Method parse = ppCls.getMethod("parsePackage",
                    File.class, int.class, boolean.class);
            parse.setAccessible(true);
            return parse.invoke(pp, apk, 0, Boolean.FALSE);
        } catch (NoSuchMethodException e) {
            Method parse = ppCls.getMethod("parsePackage", File.class, int.class);
            parse.setAccessible(true);
            return parse.invoke(pp, apk, 0);
        }
    }

    private static String launcherActivity(Object pkg, String pkgName) {
        try {
            List<?> acts = (List<?>) getField(pkg, "activities");
            if (acts == null)
                return null;
            String first = null;
            for (int i = 0; i < acts.size(); i++) {
                Object a = acts.get(i);
                Object ai = getField(a, "info");
                if (ai == null)
                    ai = a;
                Object en = getField(ai, "enabled");
                if (en instanceof Boolean && !((Boolean) en).booleanValue())
                    continue;
                String cn = (String) getField(a, "className");
                if (cn == null)
                    cn = (String) getField(ai, "name");
                if (cn != null && cn.startsWith("."))
                    cn = pkgName + cn;
                /* <activity-alias> entries carry the real launch target in
                 * ActivityInfo.targetActivity (Telegram uses org.telegram.
                 * messenger.DefaultIcon -> org.telegram.ui.LaunchActivity).
                 * The card URI must name the real activity so
                 * ActivityManager can resolve it. */
                Object tgt = getField(ai, "targetActivity");
                String target = tgt instanceof String
                        && ((String) tgt).length() > 0
                        ? (String) tgt : null;
                if (first == null && target == null)
                    first = cn;
                List<?> intents = (List<?>) getField(a, "intents");
                if (intents == null)
                    continue;
                for (int j = 0; j < intents.size(); j++) {
                    Object ii = intents.get(j);
                    if (!(ii instanceof android.content.IntentFilter))
                        continue;
                    android.content.IntentFilter f =
                            (android.content.IntentFilter) ii;
                    if (f.hasAction(Intent.ACTION_MAIN)
                            && f.hasCategory(Intent.CATEGORY_LAUNCHER))
                        return target != null ? target : cn;
                }
            }
            return first;
        } catch (Throwable t) {
            say("MANIFEST activity: " + t);
            return null;
        }
    }

    private static String userActions(Object pkg) {
        StringBuilder b = new StringBuilder(
                "access_shared,access_internet,play_audio,post_notification");
        try {
            List<?> perms = (List<?>) getField(pkg, "requestedPermissions");
            if (perms != null) {
                for (int i = 0; i < perms.size(); i++) {
                    String p = String.valueOf(perms.get(i));
                    String add = null;
                    if ("android.permission.CAMERA".equals(p))
                        add = "use_camera";
                    else if ("android.permission.RECORD_AUDIO".equals(p))
                        add = "record_audio";
                    else if (p.indexOf("LOCATION") >= 0)
                        add = "access_location_services";
                    else if (p.indexOf("CONTACTS") >= 0)
                        add = "access_pimdomain_contacts";
                    if (add != null && b.indexOf(add) < 0) {
                        b.append(',');
                        b.append(add);
                    }
                }
            }
        } catch (Throwable ignored) {
        }
        return b.toString();
    }

    private static Bitmap drawableToBitmap(Drawable d) {
        if (d == null)
            return null;
        try {
            if (d instanceof android.graphics.drawable.BitmapDrawable) {
                Bitmap b = ((android.graphics.drawable.BitmapDrawable) d)
                        .getBitmap();
                if (b != null)
                    return scaleIcon(b, 144);
            }
            Bitmap b = Bitmap.createBitmap(144, 144, Bitmap.Config.ARGB_8888);
            Canvas c = new Canvas(b);
            /* Modern adaptive icons are best rendered as their two layers:
             * drawing AdaptiveIconDrawable directly applies the launcher mask
             * and can leave the card icon mostly empty. */
            if (d instanceof android.graphics.drawable.AdaptiveIconDrawable) {
                android.graphics.drawable.AdaptiveIconDrawable ai =
                        (android.graphics.drawable.AdaptiveIconDrawable) d;
                c.drawColor(Color.rgb(255, 255, 255));
                Drawable bg = ai.getBackground();
                Drawable fg = ai.getForeground();
                if (bg != null) {
                    bg.setBounds(0, 0, 144, 144);
                    bg.draw(c);
                }
                if (fg != null) {
                    fg.setBounds(0, 0, 144, 144);
                    fg.draw(c);
                }
            } else {
                c.drawColor(Color.WHITE);
                d.setBounds(0, 0, 144, 144);
                d.draw(c);
            }
            if (bitmapBlank(b)) {
                /* Some adaptive icons have transparent layer bounds; try the
                 * generic draw path before giving up. */
                Bitmap b2 = Bitmap.createBitmap(144, 144,
                        Bitmap.Config.ARGB_8888);
                Canvas c2 = new Canvas(b2);
                c2.drawColor(Color.WHITE);
                d.setBounds(0, 0, 144, 144);
                d.draw(c2);
                if (!bitmapBlank(b2))
                    return b2;
                say("MANIFEST icon drawable blank " + d.getClass().getName());
                return null;
            }
            return b;
        } catch (Throwable t) {
            say("MANIFEST icon: " + t);
            return null;
        }
    }

    private static Bitmap scaleIcon(Bitmap src, int size) {
        if (src == null || size <= 0)
            return src;
        if (src.getWidth() == size && src.getHeight() == size)
            return src;
        try {
            return Bitmap.createScaledBitmap(src, size, size, true);
        } catch (Throwable t) {
            return src;
        }
    }

    private static boolean bitmapBlank(Bitmap b) {
        if (b == null || b.getWidth() <= 0 || b.getHeight() <= 0)
            return true;
        int w = b.getWidth();
        int h = b.getHeight();
        int first = 0;
        int diff = 0;
        boolean have = false;
        int stepX = Math.max(1, w / 16);
        int stepY = Math.max(1, h / 16);
        for (int y = 0; y < h; y += stepY) {
            for (int x = 0; x < w; x += stepX) {
                int c = b.getPixel(x, y);
                if (!have) {
                    first = c;
                    have = true;
                } else if (c != first) {
                    diff++;
                }
            }
        }
        return diff < 2;
    }

    private static Bitmap letterIcon(String label) {
        Bitmap b = Bitmap.createBitmap(144, 144, Bitmap.Config.ARGB_8888);
        Canvas c = new Canvas(b);
        c.drawColor(Color.rgb(27, 77, 138));
        Paint p = new Paint(Paint.ANTI_ALIAS_FLAG);
        p.setColor(Color.WHITE);
        p.setTextSize(88);
        p.setTextAlign(Paint.Align.CENTER);
        p.setTypeface(Typeface.DEFAULT_BOLD);
        String ch = (label == null || label.length() == 0)
                ? "?" : label.substring(0, 1).toUpperCase(Locale.US);
        c.drawText(ch, 72, 104, p);
        return b;
    }

    private static String formatId(String prefix, String value) {
        try {
            MessageDigest md = MessageDigest.getInstance("MD5");
            byte[] h = md.digest(value.getBytes("UTF-8"));
            String b = Base64.encodeToString(h,
                    Base64.URL_SAFE | Base64.NO_WRAP).replace("=", "");
            b = b.replace('-', '.');
            String s = prefix + b;
            if (s.length() > 27)
                s = s.substring(0, 27);
            while (s.length() < 27)
                s = s + "0";
            return s;
        } catch (Throwable t) {
            return (prefix + "00000000000000000000000").substring(0, 27);
        }
    }

    private static String sha512(File f) throws Exception {
        MessageDigest md = MessageDigest.getInstance("SHA-512");
        FileInputStream in = new FileInputStream(f);
        byte[] b = new byte[65536];
        int n;
        try {
            while ((n = in.read(b)) > 0)
                md.update(b, 0, n);
        } finally {
            try {
                in.close();
            } catch (Throwable ignored) {
            }
        }
        return Base64.encodeToString(md.digest(),
                Base64.URL_SAFE | Base64.NO_WRAP);
    }

    /* Pull a launcher PNG directly out of the APK.  This avoids Android's
     * Bitmap/Canvas/AssetManager path, which can hang or crash inside the
     * A11 app child.  The same PNG is used for all four card sizes; BB10
     * scales the icon in the drawer. */
    private static byte[] findIconBytes(File apk) {
        try {
            ZipFile z = new ZipFile(apk);
            try {
                byte[] best = null;
                Enumeration<? extends ZipEntry> e = z.entries();
                while (e.hasMoreElements()) {
                    ZipEntry ze = e.nextElement();
                    if (ze.isDirectory())
                        continue;
                    String n = ze.getName().toLowerCase(Locale.US);
                    if (!n.endsWith(".png"))
                        continue;
                    boolean named = n.indexOf("ic_launcher") >= 0
                            || n.indexOf("app_icon") >= 0
                            || n.indexOf("launcher") >= 0
                            || n.indexOf("icon") >= 0;
                    InputStream in = z.getInputStream(ze);
                    ByteArrayOutputStream out = new ByteArrayOutputStream();
                    byte[] b = new byte[16384];
                    int r;
                    try {
                        while ((r = in.read(b)) > 0)
                            out.write(b, 0, r);
                    } finally {
                        try {
                            in.close();
                        } catch (Throwable ignored) {
                        }
                    }
                    byte[] data = out.toByteArray();
                    if (data.length < 32 || data.length > 4 * 1024 * 1024)
                        continue;
                    if (!named && best != null)
                        continue;
                    if (best == null || data.length > best.length)
                        best = data;
                }
                return best;
            } finally {
                z.close();
            }
        } catch (Throwable t) {
            say("MANIFEST icon zip: " + t);
            return null;
        }
    }

    private static int[] pngSize(byte[] png) {
        int[] r = {0, 0};
        if (png == null || png.length < 24)
            return r;
        if ((png[0] & 0xff) != 0x89 || png[1] != 0x50
                || png[2] != 0x4e || png[3] != 0x47)
            return r;
        r[0] = ((png[16] & 0xff) << 24) | ((png[17] & 0xff) << 16)
                | ((png[18] & 0xff) << 8) | (png[19] & 0xff);
        r[1] = ((png[20] & 0xff) << 24) | ((png[21] & 0xff) << 16)
                | ((png[22] & 0xff) << 8) | (png[23] & 0xff);
        if (r[0] <= 0 || r[1] <= 0 || r[0] > 4096 || r[1] > 4096) {
            r[0] = 0;
            r[1] = 0;
        }
        return r;
    }

    private static String generateManifestForDir(String dir) {
        File target = new File(dir);
        File android = new File(target, "android");
        File apk = null;
        File[] fs = android.listFiles();
        if (fs != null) {
            for (int i = 0; i < fs.length; i++) {
                if (fs[i].isFile() && fs[i].getName().endsWith(".apk")) {
                    apk = fs[i];
                    break;
                }
            }
        }
        if (apk == null) {
            say("MANIFEST no apk under " + android);
            return "failure 2";
        }
        say("MANIFEST begin dir=" + dir + " apk=" + apk);
        try {
            Object pkg = parseApkPackage(apk);
            if (pkg == null)
                return "failure 3";
            String pkgName = (String) getField(pkg, "packageName");
            if (pkgName == null || pkgName.length() == 0)
                return "failure 3";
            Object av = getField(pkg, "mVersionCode");
            int versionCode = av instanceof Integer ? ((Integer) av).intValue() : 0;
            Object nv = getField(pkg, "mVersionName");
            String versionName = nv == null ? "1.0" : String.valueOf(nv);
            Object appObj = getField(pkg, "applicationInfo");
            ApplicationInfo app = appObj instanceof ApplicationInfo
                    ? (ApplicationInfo) appObj : null;
            if (app != null) {
                app.sourceDir = apk.getAbsolutePath();
                app.publicSourceDir = apk.getAbsolutePath();
            }
            /* Do not call PackageManager.loadLabel/loadIcon here.  In the
             * app child those paths can enter the AssetManager/PM resource
             * loader and crash inside libart.  Use the manifest's
             * non-localized label or the APK filename, and a generated icon;
             * a later pass can extract a real launcher PNG from the ZIP. */
            String label = null;
            Bitmap iconBitmap = null;
            /* Resolve label/icon resources from the APK itself.  The old
             * path used nonLocalizedLabel/filename and a ZIP PNG search, which
             * gives "skytube.apk"/a random PNG for modern resource/adaptive
             * icons.  Create a target-APK Resources object directly instead of
             * PackageManager.loadLabel/loadIcon (which crashed in the app
             * child). */
            try {
                AssetManager am = AssetManager.class
                        .getDeclaredConstructor().newInstance();
                Method addAssetPath = AssetManager.class
                        .getMethod("addAssetPath", String.class);
                addAssetPath.setAccessible(true);
                /* Adaptive/vector icons inflate framework attributes, so the
                 * target APK cannot be the only asset path. */
                File fw = new File("/accounts/devuser/a11art/root/framework/"
                        + "framework-res.apk");
                if (fw.exists())
                    addAssetPath.invoke(am, fw.getAbsolutePath());
                addAssetPath.invoke(am, apk.getAbsolutePath());
                DisplayMetrics dm = new DisplayMetrics();
                dm.setToDefaults();
                /* Resolve PNG fallbacks at xxhdpi; adaptive/vector drawables
                 * are density independent but a 160dpi default made modern
                 * APKs pick tiny mipmap assets. */
                dm.densityDpi = 480;
                dm.density = 3.0f;
                dm.scaledDensity = 3.0f;
                dm.widthPixels = 1440;
                dm.heightPixels = 1440;
                Configuration cfg = new Configuration();
                cfg.setToDefaults();
                cfg.densityDpi = 480;
                Constructor<Resources> rc = Resources.class
                        .getDeclaredConstructor(AssetManager.class,
                                DisplayMetrics.class, Configuration.class);
                rc.setAccessible(true);
                Resources res = rc.newInstance(am, dm, cfg);
                if (app != null) {
                    if (app.labelRes != 0) {
                        CharSequence cs = res.getText(app.labelRes);
                        if (cs != null)
                            label = cs.toString();
                    }
                    int iconRes = app.icon;
                    if (iconRes == 0) {
                        try {
                            Field rf = ApplicationInfo.class
                                    .getDeclaredField("roundIcon");
                            rf.setAccessible(true);
                            Object rv = rf.get(app);
                            if (rv instanceof Integer
                                    && ((Integer) rv).intValue() != 0)
                                iconRes = ((Integer) rv).intValue();
                        } catch (Throwable ignored) {
                        }
                    }
                    if (iconRes != 0) {
                        Drawable d = res.getDrawable(iconRes, null);
                        iconBitmap = drawableToBitmap(d);
                    }
                }
            } catch (Throwable t) {
                say("MANIFEST resources: " + t);
            }
            if (label == null && app != null
                    && app.nonLocalizedLabel != null)
                label = app.nonLocalizedLabel.toString();
            if (label == null || label.length() == 0) {
                String n = apk.getName();
                if (n.endsWith(".apk"))
                    n = n.substring(0, n.length() - 4);
                label = n.length() > 0 ? n : pkgName;
            }

            String activity = launcherActivity(pkg, pkgName);
            if (activity == null || activity.length() == 0)
                activity = pkgName + ".MainActivity";
            say("MANIFEST parsed pkg=" + pkgName + " act=" + activity
                    + " label=" + label);

            int[] sizes = {48, 72, 96, 144};
            String[] dpi = {"160", "240", "320", "480"};
            String[] rels = new String[4];
            byte[] icon = null;
            byte[][] resIcons = new byte[4][];
            int iconW = 144;
            int iconH = 144;
            /* Prefer the resource-resolved adaptive/vector/PNG icon.  The old
             * code always overwrote it with a raw ZIP PNG, which is why
             * modern apps got a small, unrelated icon. */
            if (iconBitmap != null) {
                try {
                    iconBitmap = scaleIcon(iconBitmap, 144);
                    ByteArrayOutputStream bos = new ByteArrayOutputStream();
                    iconBitmap.compress(Bitmap.CompressFormat.PNG, 100, bos);
                    icon = bos.toByteArray();
                    iconW = iconBitmap.getWidth();
                    iconH = iconBitmap.getHeight();
                    for (int si = 0; si < sizes.length; si++) {
                        Bitmap sb = scaleIcon(iconBitmap, sizes[si]);
                        ByteArrayOutputStream sbos = new ByteArrayOutputStream();
                        sb.compress(Bitmap.CompressFormat.PNG, 100, sbos);
                        resIcons[si] = sbos.toByteArray();
                    }
                    say("MANIFEST icon bitmap " + iconW + "x" + iconH
                            + " bytes=" + icon.length);
                } catch (Throwable t) {
                    say("MANIFEST icon encode: " + t);
                }
            }
            if (icon == null) {
                icon = findIconBytes(apk);
                if (icon == null) {
                    icon = Base64.decode(SOLID_PNG_144, Base64.DEFAULT);
                } else {
                    int[] sz = pngSize(icon);
                    if (sz[0] > 0) {
                        iconW = sz[0];
                        iconH = sz[1];
                    }
                }
                for (int si = 0; si < sizes.length; si++)
                    resIcons[si] = icon;
                say("MANIFEST icon fallback " + iconW + "x" + iconH
                        + " bytes=" + icon.length);
            }
            for (int i = 0; i < 4; i++) {
                File out = new File(android, "res/" + dpi[i]
                        + "/ic_launcher.png");
                File parent = out.getParentFile();
                if (parent != null)
                    parent.mkdirs();
                FileOutputStream fo = new FileOutputStream(out);
                try {
                    fo.write(resIcons[i] != null ? resIcons[i] : icon);
                } finally {
                    try {
                        fo.close();
                    } catch (Throwable ignored) {
                    }
                }
                out.setReadable(true, false);
                rels[i] = "android/res/" + dpi[i] + "/ic_launcher.png";
            }
            String nativeRel = "native/icon.png";
            File nativeDir = new File(target, "native");
            nativeDir.mkdirs();
            File nativeIcon = new File(nativeDir, "icon.png");
            FileOutputStream nfo = new FileOutputStream(nativeIcon);
            try {
                nfo.write(icon);
            } finally {
                try {
                    nfo.close();
                } catch (Throwable ignored) {
                }
            }
            nativeIcon.setReadable(true, false);

            String apkRel = "android/" + apk.getName();
            /* BB10 package versions are four numeric components and the
             * catalog rejects five-digit parts (Telegram versionCode 72809).
             * Prefer the APK's dotted versionName, then fall back to a capped
             * versionCode. */
            String ver = null;
            try {
                if (versionName != null
                        && versionName.matches("[0-9]+(\\.[0-9]+){0,3}")) {
                    String[] vp = versionName.split("\\.");
                    int[] vv = new int[4];
                    boolean vok = true;
                    for (int vi = 0; vi < vp.length; vi++) {
                        int x = Integer.parseInt(vp[vi]);
                        if (x < 0 || x > 9999) {
                            vok = false;
                            break;
                        }
                        vv[vi] = x;
                    }
                    if (vok)
                        ver = vv[0] + "." + vv[1] + "." + vv[2] + "."
                                + vv[3];
                }
            } catch (Throwable ignored) {
            }
            if (ver == null) {
                int vc = versionCode > 0 ? versionCode : 0;
                if (vc > 9999)
                    vc = 9999;
                ver = "1.0.0." + vc;
            }
            StringBuilder b = new StringBuilder();
            b.append("Archive-Manifest-Version: 1.5\n");
            b.append("Archive-Created-By: Embedded Apk2Bar version 1.0\n\n");
            b.append("Package-Author: ").append(label).append('\n');
            b.append("Package-Author-Id: ")
                    .append(formatId("andrA", label)).append('\n');
            b.append("Package-Name: ").append(pkgName).append('\n');
            b.append("Package-Description: ").append(pkgName).append('\n');
            b.append("Package-Id: ")
                    .append(formatId("andrB", pkgName)).append('\n');
            b.append("Package-Version: ").append(ver).append('\n');
            b.append("Package-Version-Id: ")
                    .append(formatId("andrC", pkgName + ":" + versionCode))
                    .append('\n');
            b.append("Package-Type: application\n");
            b.append("Package-Architecture: armle-v7\n\n");
            b.append("Application-Name: ").append(label).append('\n');
            b.append("Application-Description: ").append(label)
                    .append(' ').append(versionName).append('\n');
            b.append("Application-Id: ")
                    .append(formatId("andrD", pkgName)).append('\n');
            b.append("Application-Version: ").append(ver).append('\n');
            b.append("Application-Version-Id: ")
                    .append(formatId("andrE", pkgName + ":" + versionCode))
                    .append('\n');
            b.append('\n');
            b.append("Entry-Point-Name: ").append(label).append('\n');
            b.append("Entry-Point-Icon: {").append(iconW).append('x')
                    .append(iconH).append('}').append(nativeRel)
                    .append('\n');
            b.append("Entry-Point-Type: Qnx/Android\n");
            b.append("Entry-Point: android://").append(pkgName)
                    .append("?activity-name=").append(activity).append('\n');
            b.append("Entry-Point-User-Actions: ")
                    .append(userActions(pkg)).append('\n');
            /* Intentionally no Entry-Point-System-Actions for a user app. */
            String[] assets = {rels[0], rels[1], rels[2], rels[3],
                    nativeRel, apkRel};
            for (int i = 0; i < assets.length; i++) {
                File f = new File(target, assets[i]);
                b.append('\n');
                b.append("Archive-Asset-Name: ").append(assets[i]).append('\n');
                b.append("Archive-Asset-SHA-512-Digest: ")
                        .append(sha512(f)).append('\n');
            }
            say("MANIFEST writing " + target);
            File meta = new File(target, "META-INF");
            meta.mkdirs();
            File mf = new File(meta, "MANIFEST.MF");
            writeTextFile(mf, b.toString());
            mf.setReadable(true, false);
            say("MANIFEST wrote " + mf + " pkg=" + pkgName
                    + " act=" + activity + " label=" + label);
            return "success";
        } catch (Throwable t) {
            say("MANIFEST generate " + dir + ": " + t);
            return "failure 3";
        }
    }

    private static void ensureUidRecordForPackage(String pkg) {
        try {
            Context ctx = systemContext();
            if (ctx == null)
                return;
            PackageInfo pi = ctx.getPackageManager()
                    .getPackageInfo(pkg, 0);
            if (pi != null && pi.applicationInfo != null) {
                Object am = FakeServiceManager.peek("activity");
                if (am != null)
                    ensureUidRecord(am, pi.applicationInfo.uid, -1);
            }
        } catch (Throwable ignored) {
        }
    }

    private static boolean handleLaunchUri(String uri) {
        try {
            String decoded = URLDecoder.decode(uri, "UTF-8");
            if (decoded.startsWith("a11-install://")) {
                String ipkg = decoded.substring("a11-install://".length());
                say("A11INSTALL pkg=" + ipkg);
                String r = installStagedPackage(ipkg);
                say("A11INSTALL result=" + r);
                return true;
            }
            String rest = decoded.startsWith("android://")
                    ? decoded.substring("android://".length()) : decoded;
            int q = rest.indexOf('?');
            String pkg = q >= 0 ? rest.substring(0, q) : rest;
            String query = q >= 0 ? rest.substring(q + 1) : "";
            String act = null;
            String[] parts = query.split("&");
            for (int i = 0; i < parts.length; i++) {
                if (parts[i].startsWith("activity-name=")) {
                    act = parts[i].substring("activity-name=".length());
                }
            }
            if (pkg.length() == 0)
                return false;
            sTargetPackage = pkg;
            sTargetActivity = act;
            say("A11LAUNCH pkg=" + pkg + " act=" + act);
            if ("a11.home".equals(pkg))
                return true;
            /* Prefer the staged in-process launch: a second A11 app process
             * started by ActivityManager exhausts Passport memory. */
            if (stagedApkFor(pkg) == null) {
                File card = findCardApk(pkg);
                if (card != null) {
                    say("A11LAUNCH card APK; install/stage");
                    String r = installStagedPackage(pkg);
                    say("A11LAUNCH card install " + r);
                }
            }
            if (!forceAms() && stagedApkFor(pkg) != null) {
                if (sPlayerMode) {
                    String playerAct = resolveActivity(pkg, act);
                    say("A11LAUNCH staged APK; player local direct launch "
                            + pkg + "/" + playerAct);
                    directLaunch(pkg, playerAct);
                } else {
                    say("A11LAUNCH staged APK; direct launch");
                    sendDirectLaunch(pkg, act);
                }
                return true;
            }
            if (isInstalledPackage(pkg))
                say("A11LAUNCH installed package; ActivityManager");
            Context ctx = systemContext();
            if (ctx == null) {
                say("A11LAUNCH no system context; direct launch");
                sendDirectLaunch(pkg, act);
                return true;
            }
            Intent in = new Intent(Intent.ACTION_MAIN);
            if (act != null && act.length() > 0)
                in.setClassName(pkg, act);
            else
                in.setPackage(pkg);
            in.addFlags(Intent.FLAG_ACTIVITY_NEW_TASK);
            try {
                ensureUidRecordForPackage(pkg);
                ctx.startActivity(in);
                say("A11LAUNCH startActivity sent");
                return true;
            } catch (Throwable st) {
                say("A11LAUNCH startActivity failed: " + st);
                sendDirectLaunch(pkg, act);
                return true;
            }
        } catch (Throwable t) {
            say("A11LAUNCH failed: " + t);
            t.printStackTrace();
            return false;
        }
    }

    /* The system_server has no ActivityThread, so the target must be started
     * in the already-running Home app child.  Send it a compact launch
     * command over the kept bridge connection. */
    private static void sendDirectLaunch(String pkg, String act) {
        try {
            Parcel p = Parcel.obtain();
            p.writeString("directLaunch");
            p.writeInt(2);
            /* deliverFrame decodes every argument with readValue(CL), so the
             * payload must be written as typed values, not raw strings. */
            p.writeValue(pkg);
            p.writeValue(act == null ? "" : act);
            byte[] b = p.marshall();
            p.recycle();
            nativeSendFrame(b);
            say("DIRECTLAUNCH sent " + pkg + "/" + act
                    + " n=" + b.length);
        } catch (Throwable t) {
            say("DIRECTLAUNCH send: " + t);
            t.printStackTrace();
        }
    }

    private static void startDirectWatchdog() {
        Thread t = new Thread(new Runnable() {
            @Override
            public void run() {
                try {
                    Thread.sleep(15000);
                } catch (InterruptedException ignored) {
                }
                if (sDirectLaunchDone)
                    return;
                try {
                    Thread mt = Looper.getMainLooper().getThread();
                    say("DIRECTLAUNCH STUCK pid=" + Process.myPid()
                            + " state=" + mt.getState());
                    StackTraceElement[] st = mt.getStackTrace();
                    int lim = Math.min(st.length, 24);
                    for (int i = 0; i < lim; i++)
                        say("DIRECTLAUNCH   at " + st[i]);
                } catch (Throwable t) {
                    say("DIRECTLAUNCH watchdog: " + t);
                }
            }
        }, "a11directwatch");
        t.setDaemon(true);
        t.start();
    }

    /* bindApplication calls ServiceManager.initServiceCache() with the
     * system_server service map, which overwrites the local PackageManager
     * binder installed by installApp().  Force the caches back to the local
     * fake before any staged-package lookup so AppCompatDelegate and friends
     * see our ActivityInfo instead of a dead binder. */
    private static void forcePackageManager(Context ctx) {
        try {
            Class<?> at = Class.forName("android.app.ActivityThread");
            Field sp = findField(at, "sPackageManager");
            if (sp != null) {
                sp.setAccessible(true);
                sp.set(null, null);
            }
            Field sx = findField(at, "sPermissionManager");
            if (sx != null) {
                sx.setAccessible(true);
                sx.set(null, null);
            }
            if (ctx != null) {
                Field mp = findField(ctx.getClass(), "mPackageManager");
                if (mp != null) {
                    mp.setAccessible(true);
                    mp.set(ctx, null);
                }
            }
            if (sPackageBinder != null) {
                Class<?> sm = Class.forName("android.os.ServiceManager");
                Field sc = sm.getDeclaredField("sCache");
                sc.setAccessible(true);
                Object cache = sc.get(null);
                if (cache instanceof Map) {
                    ((Map) cache).put("package", sPackageBinder);
                }
            }
            say("FORCE package manager local binder");
        } catch (Throwable t) {
            say("FORCE package manager: " + t);
        }
    }

    /* Runs in the Home app child: load the target APK and drive
     * handleLaunchActivity/handleResumeActivity directly, bypassing ATMS. */
    private static void directLaunch(final String pkg, final String act) {
        sTargetPackage = pkg;
        sTargetActivity = act;
        nativeMarkAttached();
        final android.os.Handler h =
                new android.os.Handler(Looper.getMainLooper());
        h.post(new Runnable() {
            @Override
            public void run() {
                try {
                    say("DIRECTLAUNCH begin " + pkg + "/" + act
                            + " pid=" + Process.myPid());
                    Object at = currentActivityThread();
                    if (at == null) {
                        say("DIRECTLAUNCH no ActivityThread");
                        return;
                    }
                    if (getField(at, "mInstrumentation") == null) {
                        say("DIRECTLAUNCH wait instrumentation");
                        h.postDelayed(this, 500);
                        return;
                    }
                    Context sys = systemContext();
                    if (sys == null) {
                        say("DIRECTLAUNCH no context");
                        return;
                    }
                    forcePackageManager(sys);
                    PackageManager pm = sys.getPackageManager();
                    ComponentName cn = new ComponentName(pkg, act);
                    ActivityInfo ai = null;
                    try {
                        ai = pm.getActivityInfo(cn, 0);
                    } catch (Throwable e) {
                        say("DIRECTLAUNCH getActivityInfo: " + e);
                    }
                    if (ai != null && (ai.applicationInfo == null
                            || !pkg.equals(ai.applicationInfo.packageName))) {
                        say("DIRECTLAUNCH PM returned foreign info; parsing");
                        ai = null;
                    }
                    if (ai == null) {
                        ai = parseStagedActivityInfo(pkg, act);
                        say("DIRECTLAUNCH parsed ai=" + ai);
                    }
                    if (ai == null) {
                        say("DIRECTLAUNCH no ActivityInfo");
                        return;
                    }
                    ApplicationInfo appInfo = ai.applicationInfo;
                    if (appInfo == null) {
                        say("DIRECTLAUNCH no ApplicationInfo");
                        return;
                    }
                    if (!"a11.home".equals(pkg))
                        prepareStagedAppInfo(appInfo, pkg);
                    if (sPlayerMode)
                        preparePlayerBind(at, appInfo);
                    say("DIRECTLAUNCH ai=" + ai.name + " app="
                            + appInfo.packageName + " cls="
                            + appInfo.className + " src="
                            + appInfo.sourceDir + " uid=" + appInfo.uid);
                    Class<?> ciClass = Class.forName(
                            "android.content.res.CompatibilityInfo");
                    Object compat = ciClass
                            .getField("DEFAULT_COMPATIBILITY_INFO")
                            .get(null);
                    Method gpc = at.getClass().getDeclaredMethod(
                            "getPackageInfoNoCheck",
                            ApplicationInfo.class, ciClass);
                    gpc.setAccessible(true);
                    Object loaded = gpc.invoke(at, appInfo, compat);
                    say("DIRECTLAUNCH LoadedApk " + loaded);
                    /* Preload app JNI libraries and run JNI_OnLoad before
                     * ApplicationLoaderImpl needs their natives. */
                    if (sPlayerMode) {
                        nativeSetSourceDir(appInfo.sourceDir);
                        try {
                            ClassLoader cl = (ClassLoader) loaded.getClass()
                                    .getMethod("getClassLoader").invoke(loaded);
                            Method glp = cl.getClass()
                                    .getMethod("getLdLibraryPath");
                            Object lp = glp.invoke(cl);
                            nativeSetLibraryPath(lp == null ? "" : lp.toString());
                        } catch (Throwable lt) {
                            say("DIRECTLAUNCH ldLibraryPath: " + lt);
                            nativeSetLibraryPath(appInfo.nativeLibraryDir == null
                                    ? "" : appInfo.nativeLibraryDir);
                        }
                        runAppJniHelper(appInfo, loaded);
                    }
                    try {
                        Object instr = getField(at, "mInstrumentation");
                        Method ma = findMethod(loaded.getClass(),
                                "makeApplication", 2);
                        if (ma != null) {
                            ma.setAccessible(true);
                            Object appObj = ma.invoke(loaded,
                                    Boolean.FALSE, instr);
                            say("DIRECTLAUNCH makeApplication -> " + appObj
                                    + " cls=" + (appObj == null ? "null"
                                            : appObj.getClass().getName()));
                            if (sPlayerMode && appObj != null)
                                setField(at, "mInitialApplication", appObj);
                        } else {
                            say("DIRECTLAUNCH no makeApplication");
                        }
                    } catch (Throwable t) {
                        say("DIRECTLAUNCH makeApplication: " + t);
                        t.printStackTrace();
                        if (sPlayerMode) {
                            runAppJniHelper(appInfo, loaded);
                            try {
                                Field mf = findField(loaded.getClass(),
                                        "mApplication");
                                if (mf != null) {
                                    mf.setAccessible(true);
                                    mf.set(loaded, null);
                                }
                                Object instr2 = getField(at,
                                        "mInstrumentation");
                                if (instr2 == null) {
                                    instr2 = Class.forName(
                                            "android.app.Instrumentation")
                                            .getDeclaredConstructor()
                                            .newInstance();
                                    setField(instr2, "mThread", at);
                                    setField(at, "mInstrumentation", instr2);
                                }
                                Method ma2 = findMethod(loaded.getClass(),
                                        "makeApplication", 2);
                                if (ma2 != null) {
                                    ma2.setAccessible(true);
                                    Object appObj2 = ma2.invoke(loaded,
                                            Boolean.FALSE, instr2);
                                    say("DIRECTLAUNCH makeApplication retry -> "
                                            + appObj2);
                                    if (appObj2 != null)
                                        setField(at, "mInitialApplication",
                                                appObj2);
                                }
                            } catch (Throwable t2) {
                                say("DIRECTLAUNCH makeApplication retry: "
                                        + t2);
                                t2.printStackTrace();
                            }
                        }
                    }
                    Intent in = new Intent(Intent.ACTION_MAIN);
                    in.setClassName(pkg, act);
                    in.addFlags(Intent.FLAG_ACTIVITY_NEW_TASK);
                    Class<?> recCls = Class.forName(
                            "android.app.ActivityThread$ActivityClientRecord");
                    Object rec = recCls.getDeclaredConstructor().newInstance();
                    Object token = new TokenBinder();
                    setField(rec, "token", token);
                    setField(rec, "ident", Integer.valueOf(1));
                    setField(rec, "intent", in);
                    setField(rec, "activityInfo", ai);
                    setField(rec, "packageInfo", loaded);
                    setField(rec, "compatInfo", compat);
                    setField(rec, "referrer", null);
                    Method hl = findMethod(at.getClass(),
                            "handleLaunchActivity", 3);
                    if (hl == null) {
                        say("DIRECTLAUNCH no handleLaunchActivity");
                        return;
                    }
                    hl.setAccessible(true);
                    sDirectLaunchDone = false;
                    startDirectWatchdog();
                    Object a = hl.invoke(at, rec, null, null);
                    say("DIRECTLAUNCH handleLaunchActivity -> " + a);
                    if (a == null) {
                        say("DIRECTLAUNCH null activity");
                        return;
                    }
                    /* In the single-process player there is no real
                     * WindowManagerService.  A failed resume must not prevent
                     * us from rendering the decor view offscreen. */
                    try {
                        Method hr = findMethod(at.getClass(),
                                "handleResumeActivity", 4);
                        if (hr != null) {
                            hr.setAccessible(true);
                            hr.invoke(at, token, Boolean.FALSE,
                                    Boolean.FALSE, "a11");
                            say("DIRECTLAUNCH handleResumeActivity ok");
                            scheduleIdleGc();
                        }
                    } catch (Throwable rt) {
                        say("DIRECTLAUNCH resume non-fatal: " + rt);
                        Throwable c = rt.getCause();
                        int depth = 0;
                        while (c != null && depth < 6) {
                            say("DIRECTLAUNCH resume cause[" + depth + "]: "
                                    + c);
                            c = c.getCause();
                            depth++;
                        }
                        if (rt.getCause() != null)
                            rt.getCause().printStackTrace();
                    }
                    Object w = a.getClass().getMethod("getWindow")
                            .invoke(a);
                    View decor = (View) w.getClass()
                            .getMethod("getDecorView").invoke(w);
                    setHomeView(contentOf(decor));
                    sDirectLaunchDone = true;
                    say("DIRECTLAUNCH display view set "
                            + a.getClass().getName());
                } catch (InvocationTargetException e) {
                    sDirectLaunchDone = true;
                    say("DIRECTLAUNCH threw " + e.getCause());
                    if (e.getCause() != null)
                        e.getCause().printStackTrace();
                } catch (Throwable t) {
                    sDirectLaunchDone = true;
                    say("DIRECTLAUNCH failed " + t);
                    t.printStackTrace();
                }
            }
        });
    }

    /* The direct-launch app runs inside the already-attached Home process.
     * Its AMS ProcessRecord is u0a39 (10039), but the process itself reports
     * uid 1000 because the direct fork never runs Zygote.setuid.  Using the
     * Home UID keeps ActivityThread, LoadedApk, and AMS's UidRecord consistent. */
    private static final int STAGED_APP_UID = 10039;

    private static int hostAppUid() {
        try {
            Object at = currentActivityThread();
            if (at != null) {
                Object data = getField(at, "mBoundApplication");
                if (data != null) {
                    Object ai = getField(data, "appInfo");
                    if (ai instanceof ApplicationInfo) {
                        int uid = ((ApplicationInfo) ai).uid;
                        if (uid >= 10000)
                            return uid;
                    }
                }
            }
        } catch (Throwable ignored) {
        }
        return STAGED_APP_UID;
    }

    private static String stagedDataDir(String pkg) {
        /* Use the container data root ($ANDROID_DATA) instead of the QNX
         * root /data.  The BB10 player's data partition already exists and
         * is writable; /data is only created by android_launcher, which is
         * not part of the manual/on-demand A11 path. */
        String root = System.getenv("ANDROID_DATA");
        if (root == null || root.length() == 0)
            root = "/data";
        return root + "/data/" + pkg;
    }

    /* There is no PackageManager install for staged APKs, so the normal
     * /data/data/<pkg> setup never happens.  The target Application calls
     * getSharedPreferences()/getFilesDir() in onCreate; without these
     * directories it dies before drawing anything. */
    private static void prepareStagedAppInfo(ApplicationInfo app, String pkg) {
        if (app == null)
            return;
        String base = stagedDataDir(pkg);
        String[] sub = {"", "files", "cache", "databases", "shared_prefs",
                "no_backup", "code_cache", "app_webview", "lib"};
        try {
            for (int i = 0; i < sub.length; i++) {
                File d = new File(base, sub[i]);
                if (!d.exists())
                    d.mkdirs();
                /* The app child runs as a different uid than this probe.
                 * The player data root is owned by 'apps'; make the staged
                 * app dirs writable by the app uid. */
                d.setReadable(true, false);
                d.setWritable(true, false);
                d.setExecutable(true, false);
            }
        } catch (Throwable t) {
            say("PREPARE dirs " + base + ": " + t);
        }
        app.packageName = pkg;
        app.uid = hostAppUid();
        app.dataDir = base;
        setField(app, "credentialProtectedDataDir", base);
        setField(app, "deviceProtectedDataDir", base);
        /* installStagedPackage extracts native libraries into
         * $ANDROID_DATA/app-lib/<pkg>, not data/<pkg>/lib.  Telegram's
         * libtmessages.49.so must be discoverable by System.loadLibrary. */
        String dataRoot = System.getenv("ANDROID_DATA");
        if (dataRoot == null || dataRoot.length() == 0)
            dataRoot = "/data";
        File appLibRoot = new File(dataRoot, "app-lib");
        if (!appLibRoot.exists())
            appLibRoot.mkdirs();
        appLibRoot.setReadable(true, false);
        appLibRoot.setWritable(true, false);
        appLibRoot.setExecutable(true, false);
        File appLib = new File(dataRoot, "app-lib/" + pkg);
        if (!appLib.exists())
            appLib.mkdirs();
        appLib.setReadable(true, false);
        appLib.setWritable(true, false);
        appLib.setExecutable(true, false);
        if (appLib.isDirectory())
            app.nativeLibraryDir = appLib.getAbsolutePath();
        else
            app.nativeLibraryDir = base + "/lib";
        setField(app, "primaryCpuAbi", "armeabi-v7a");
        if (app.processName == null)
            app.processName = pkg;
        say("PREPARE pkg=" + pkg + " uid=" + app.uid
                + " data=" + app.dataDir);
    }

    /* The app child's PackageManager is a fork-time copy and does not see
     * APKs staged after system_server started.  Parse the APK manifest
     * directly to obtain the ActivityInfo and ApplicationInfo. */
    private static File indexedApkFor(String pkg) {
        try {
            java.io.BufferedReader r = new java.io.BufferedReader(
                    new java.io.FileReader(
                            "/accounts/devuser/a11art/root/app/index.txt"));
            String line;
            while ((line = r.readLine()) != null) {
                String[] p = line.split("\\|");
                if (p.length >= 3 && pkg.equals(p[0])) {
                    File f = new File(p[2]);
                    if (f.exists()) {
                        r.close();
                        return f;
                    }
                }
            }
            r.close();
        } catch (Throwable ignored) {
        }
        return null;
    }

    private static File stagedApkFor(String pkg) {
        File indexed = indexedApkFor(pkg);
        if (indexed != null)
            return indexed;
        int dot = pkg.lastIndexOf('.');
        String leaf = dot >= 0 ? pkg.substring(dot + 1) : pkg;
        File guess = new File("/accounts/devuser/a11art/root/app/"
                + leaf + "/" + leaf + ".apk");
        if (guess.exists())
            return guess;
        return null;
    }

    private static ActivityInfo parseStagedActivityInfo(String pkg, String act) {
        try {
            java.util.ArrayList<File> apks = new java.util.ArrayList<File>();
            File indexed = indexedApkFor(pkg);
            if (indexed != null)
                apks.add(indexed);
            int dot = pkg.lastIndexOf('.');
            String leaf = dot >= 0 ? pkg.substring(dot + 1) : pkg;
            File guess = new File("/accounts/devuser/a11art/root/app/"
                    + leaf + "/" + leaf + ".apk");
            if (guess.exists() && !apks.contains(guess))
                apks.add(guess);
            File appDir = new File("/accounts/devuser/a11art/root/app");
            File[] dirs = appDir.listFiles();
            if (dirs != null) {
                for (int i = 0; i < dirs.length; i++) {
                    File[] fs = dirs[i].isDirectory()
                            ? dirs[i].listFiles() : null;
                    if (fs == null)
                        continue;
                    for (int j = 0; j < fs.length; j++) {
                        if (fs[j].getName().endsWith(".apk")
                                && !apks.contains(fs[j]))
                            apks.add(fs[j]);
                    }
                }
            }
            Class<?> ppCls = Class.forName("android.content.pm.PackageParser");
            Object pp = ppCls.getDeclaredConstructor().newInstance();
            Method parse = ppCls.getMethod("parsePackage", File.class, int.class);
            for (int i = 0; i < apks.size(); i++) {
                File f = apks.get(i);
                try {
                    say("PARSE try " + f.getAbsolutePath()
                            + " size=" + f.length());
                    Object p = parse.invoke(pp, f, 0);
                    if (p == null) {
                        say("PARSE null " + f.getName());
                        continue;
                    }
                    String pn = (String) getField(p, "packageName");
                    if (!pkg.equals(pn)) {
                        say("PARSE pkg " + f.getName() + " -> " + pn);
                        continue;
                    }
                    ApplicationInfo app =
                            (ApplicationInfo) getField(p, "applicationInfo");
                    List<?> acts = (List<?>) getField(p, "activities");
                    if (acts == null)
                        continue;
                    ActivityInfo ai = null;
                    for (int j = 0; j < acts.size(); j++) {
                        Object a = acts.get(j);
                        String cn = (String) getField(a, "className");
                        Object info = getField(a, "info");
                        if (act != null && !act.equals(cn))
                            continue;
                        if (info instanceof ActivityInfo)
                            ai = new ActivityInfo((ActivityInfo) info);
                        else {
                            Method gai = ppCls.getMethod(
                                    "generateActivityInfo",
                                    a.getClass(), int.class, int.class);
                            ai = (ActivityInfo) gai.invoke(pp, a, 0, 0);
                        }
                        break;
                    }
                    if (ai == null) {
                        say("PARSE no activity in " + f.getName());
                        continue;
                    }
                    if (app != null) {
                        app.sourceDir = f.getAbsolutePath();
                        app.publicSourceDir = f.getAbsolutePath();
                        prepareStagedAppInfo(app, pkg);
                    }
                    ai.applicationInfo = app;
                    ai.packageName = pkg;
                    say("PARSE apk=" + f.getAbsolutePath() + " ai=" + ai.name
                            + " app=" + (app != null) + " src="
                            + (app != null ? app.sourceDir : "null"));
                    return ai;
                } catch (Throwable t) {
                    say("PARSE " + f.getName() + ": " + t);
                }
            }
        } catch (Throwable t) {
            say("PARSE staged: " + t);
        }
        /* The official Telegram APK has a ZIP layout that PackageParser's
         * AssetManager rejects even though the payload is valid.  Build the
         * ActivityInfo from the staged index; LoadedApk reads the APK itself.
         * The Application class still comes from the APK when PackageParser
         * succeeds; this path is only for large/oddly-packed APKs. */
        try {
            File indexed = indexedApkFor(pkg);
            if (indexed != null && act != null && act.length() > 0) {
                ApplicationInfo app = new ApplicationInfo();
                app.packageName = pkg;
                app.sourceDir = indexed.getAbsolutePath();
                app.publicSourceDir = app.sourceDir;
                app.processName = pkg;
                app.targetSdkVersion = 30;
                app.minSdkVersion = 23;
                prepareStagedAppInfo(app, pkg);
                ActivityInfo ai = new ActivityInfo();
                ai.name = act;
                ai.packageName = pkg;
                ai.applicationInfo = app;
                ai.exported = true;
                ai.enabled = true;
                say("PARSE synthetic apk=" + app.sourceDir + " act=" + act);
                return ai;
            }
        } catch (Throwable t) {
            say("PARSE synthetic: " + t);
        }
        return null;
    }

    public static void launchFromUri(String uri) {
        if (sTargetStarted)
            return;
        sTargetStarted = handleLaunchUri(uri);
    }

    /* Called by A11Home's app-list buttons.  This runs in the Home app
     * child, where directLaunch can drive handleLaunchActivity directly. */
    public static void launchApp(String pkg, String act) {
        directLaunch(pkg, act);
    }

    private static void startLaunchWatcher() {
        if (sLaunchWatcherStarted)
            return;
        sLaunchWatcherStarted = true;
        long delayMs = 30000;
        try {
            String d = System.getenv("A11_LAUNCH_DELAY");
            if (d != null && d.length() > 0)
                delayMs = Long.parseLong(d) * 1000L;
        } catch (Throwable ignored) {
        }
        final long launchAt = System.currentTimeMillis() + delayMs;
        Thread t = new Thread(new Runnable() {
            @Override
            public void run() {
                String last = "";
                long lastTry = 0;
                for (;;) {
                    if (System.currentTimeMillis() < launchAt) {
                        try {
                            Thread.sleep(500);
                        } catch (InterruptedException ignored) {
                        }
                        continue;
                    }
                    try {
                        String uri = readLaunchUri();
                        if (uri != null && uri.length() > 0) {
                            long now = System.currentTimeMillis();
                            if (!uri.equals(last)
                                    || (!sTargetStarted
                                            && now - lastTry > 3000)) {
                                last = uri;
                                lastTry = now;
                                say("A11LAUNCH uri=" + uri);
                                sTargetStarted = handleLaunchUri(uri);
                            }
                        }
                    } catch (Throwable t) {
                        say("launch watcher: " + t);
                    }
                    try {
                        Thread.sleep(500);
                    } catch (InterruptedException ignored) {
                    }
                }
            }
        }, "a11-launch-watcher");
        t.setDaemon(true);
        t.start();
    }

    private static void setDexoptProperties() {
        try {
            Class<?> sp = Class.forName("android.os.SystemProperties");
            Method set = sp.getMethod("set", String.class, String.class);
            String[] keys = {
                    "pm.dexopt.install",
                    "pm.dexopt.first-boot",
                    "pm.dexopt.boot",
                    "pm.dexopt.bg-dexopt"
            };
            for (int i = 0; i < keys.length; i++)
                set.invoke(null, keys[i], "verify");
            say("DEXOPT properties set verify");
        } catch (Throwable t) {
            say("DEXOPT properties: " + t);
        }
    }

    public static synchronized void startServer() {
        if (sServerStarted) return;
        sServerStarted = true;
        setDexoptProperties();
        Thread t = new Thread(new Runnable() {
            @Override
            public void run() {
                try {
                    say("native server begin");
                    int rc = nativeStartServer();
                    say("native server rc=" + rc);
                } catch (Throwable t) {
                    say("native server: " + t);
                    t.printStackTrace();
                }
            }
        }, "a11bridge-server");
        t.setDaemon(true);
        t.start();
        say("server started");
        try {
            startLaunchWatcher();
        } catch (Throwable t2) {
            say("launch watcher start: " + t2);
        }
        /* The manifest watcher runs in the a11.home app child, not here:
         * PackageParser/PM can block on the system_server's PM lock while
         * Home is starting.  The app child has a normal Context/PM. */
        try {
            startUidRecordPrecreate();
        } catch (Throwable t2) {
            say("uidrec precreate start: " + t2);
        }
    }

    private static void setInt(Class<?> c, Object o, String name, int v) {
        try {
            Field f = findField(c, name);
            if (f != null) {
                f.setAccessible(true);
                f.setInt(o, v);
            }
        } catch (Throwable ignored) {
        }
    }

    private static Field findField(Class<?> c, String name) {
        for (Class<?> k = c; k != null; k = k.getSuperclass()) {
            try {
                return k.getDeclaredField(name);
            } catch (NoSuchFieldException ignored) {
            }
        }
        return null;
    }

    /* ActivityThread.main() was called with no "seq=" argument, so the app's
     * attach transaction carries startSeq=0.  AMS rejects that: its
     * mPidsSelfLocked record has the real non-zero startSeq and the mismatch
     * path cleans up/kills the process.  Read the real startSeq out of the
     * ProcessRecord and pass it to attachApplicationLocked. */
    private static int sRecordUid = 1000;

    private static long processStartSeq(Object am, int pid) {
        try {
            Field f = findField(am.getClass(), "mPidsSelfLocked");
            if (f == null) {
                say("no mPidsSelfLocked");
                return 0;
            }
            f.setAccessible(true);
            Object map = f.get(am);
            if (map == null) {
                say("mPidsSelfLocked null");
                return 0;
            }
            Object app = null;
            try {
                Method g = map.getClass().getDeclaredMethod("get", int.class);
                g.setAccessible(true);
                app = g.invoke(map, pid);
            } catch (NoSuchMethodException e) {
                Method g = map.getClass().getDeclaredMethod("get", Object.class);
                g.setAccessible(true);
                app = g.invoke(map, pid);
            }
            if (app == null) {
                say("no ProcessRecord for pid " + pid);
                return 0;
            }
            Field sf = findField(app.getClass(), "startSeq");
            if (sf == null) {
                say("ProcessRecord has no startSeq");
                return 0;
            }
            sf.setAccessible(true);
            long seq = sf.getLong(app);
            Field uf = findField(app.getClass(), "startUid");
            if (uf != null) {
                uf.setAccessible(true);
                sRecordUid = uf.getInt(app);
            }
            say("ProcessRecord pid=" + pid + " startSeq=" + seq
                    + " startUid=" + sRecordUid);
            return seq;
        } catch (Throwable t) {
            say("processStartSeq: " + t);
            return 0;
        }
    }

    private static String processNameForPid(Object am, int pid) {
        try {
            Field f = findField(am.getClass(), "mPidsSelfLocked");
            if (f == null)
                return null;
            f.setAccessible(true);
            Object map = f.get(am);
            if (map == null)
                return null;
            Object app = null;
            try {
                Method g = map.getClass().getDeclaredMethod("get", int.class);
                g.setAccessible(true);
                app = g.invoke(map, pid);
            } catch (NoSuchMethodException e) {
                Method g = map.getClass().getDeclaredMethod("get", Object.class);
                g.setAccessible(true);
                app = g.invoke(map, pid);
            }
            if (app == null)
                return null;
            Field nf = findField(app.getClass(), "processName");
            if (nf == null)
                return null;
            nf.setAccessible(true);
            Object v = nf.get(app);
            return v instanceof String ? (String) v : null;
        } catch (Throwable t) {
            say("processNameForPid: " + t);
            return null;
        }
    }

    /* The Home/app processes are forked directly by the probe, so AMS never
     * creates a UidRecord for them.  ProcessList.incrementProcStateSeq...
     * dereferences that record when the first activity starts; without this
     * pre-create the system_server dies in android.display. */
    private static int homeUid() {
        try {
            Context ctx = systemContext();
            if (ctx != null) {
                PackageInfo pi = ctx.getPackageManager()
                        .getPackageInfo("a11.home", 0);
                if (pi != null && pi.applicationInfo != null)
                    return pi.applicationInfo.uid;
            }
        } catch (Throwable ignored) {
        }
        /* a11.home is the sixth app in the lean image (u0a6). */
        return 10006;
    }

    private static Object processRecordForPid(Object am, int pid) {
        try {
            Field f = findField(am.getClass(), "mPidsSelfLocked");
            if (f == null)
                return null;
            f.setAccessible(true);
            Object map = f.get(am);
            if (map == null)
                return null;
            try {
                Method g = map.getClass().getDeclaredMethod("get", int.class);
                g.setAccessible(true);
                return g.invoke(map, pid);
            } catch (NoSuchMethodException e) {
                Method g = map.getClass().getDeclaredMethod("get",
                        Object.class);
                g.setAccessible(true);
                return g.invoke(map, pid);
            }
        } catch (Throwable t) {
            say("UIDREC process pid=" + pid + ": " + t);
            return null;
        }
    }

    private static void ensureUidRecord(Object am, int uid) {
        ensureUidRecord(am, uid, -1);
    }

    private static Object ensureUidRecord(Object am, int uid, int pid) {
        if (am == null || uid <= 0)
            return null;
        try {
            Object pl = getField(am, "mProcessList");
            if (pl == null) {
                say("UIDREC no mProcessList");
                return null;
            }
            Object active = getField(pl, "mActiveUids");
            if (active == null) {
                say("UIDREC no ActiveUids");
                return null;
            }
            Method get = active.getClass().getDeclaredMethod("get",
                    int.class);
            get.setAccessible(true);
            Object rec = get.invoke(active, uid);
            if (rec == null) {
                ClassLoader cl = am.getClass().getClassLoader();
                Class<?> ur = Class.forName("com.android.server.am.UidRecord",
                        false, cl);
                Constructor<?> ctor = ur.getDeclaredConstructor(int.class);
                ctor.setAccessible(true);
                rec = ctor.newInstance(uid);
                setField(rec, "uid", Integer.valueOf(uid));
                setField(rec, "numProcs", Integer.valueOf(1));
                setField(rec, "idle", Boolean.FALSE);
                setField(rec, "hasInternetPermission", Boolean.TRUE);
                Method put = active.getClass().getDeclaredMethod("put",
                        int.class, ur);
                put.setAccessible(true);
                put.invoke(active, uid, rec);
                say("UIDREC created uid=" + uid);
            } else {
                setField(rec, "uid", Integer.valueOf(uid));
            }
            setUidRecordOnProcesses(am, uid, rec);
            if (pid > 0) {
                Object app = processRecordForPid(am, pid);
                if (app != null)
                    setField(app, "uidRecord", rec);
            }
            return rec;
        } catch (Throwable t) {
            say("UIDREC uid=" + uid + ": " + t);
            return null;
        }
    }

    private static void setUidRecordOnProcesses(Object am, int uid,
            Object rec) {
        try {
            Object pl = getField(am, "mProcessList");
            Object lru = getField(pl, "mLruProcesses");
            if (!(lru instanceof List))
                return;
            List<?> list = (List<?>) lru;
            for (int i = 0; i < list.size(); i++) {
                Object p = list.get(i);
                Object u = getField(p, "uid");
                if (u instanceof Integer
                        && ((Integer) u).intValue() == uid) {
                    setField(p, "uidRecord", rec);
                }
            }
        } catch (Throwable ignored) {
        }
    }

    private static void startUidRecordPrecreate() {
        Thread t = new Thread(new Runnable() {
            @Override
            public void run() {
                for (int i = 0; i < 1800; i++) {
                    try {
                        Object am = FakeServiceManager.peek("activity");
                        if (am != null
                                && am instanceof Binder
                                && !am.getClass().getName().endsWith(
                                        "DeferredBinder")) {
                            ensureUidRecord(am, 10006);
                            int u = homeUid();
                            if (u > 0 && u != 10006)
                                ensureUidRecord(am, u);
                        } else if (i % 40 == 0) {
                            say("UIDREC wait "
                                    + (am == null ? "null"
                                            : am.getClass().getName()));
                        }
                    } catch (Throwable e) {
                        say("UIDREC precreate: " + e);
                    }
                    try {
                        Thread.sleep(100);
                    } catch (InterruptedException ignored) {
                    }
                }
            }
        }, "a11-uidrec");
        t.setDaemon(true);
        t.start();
    }

    /* Called by the native server reader after it parses "ATTACH <pid>".
     * Returns 1 when the connection should be kept for later app-side
     * commands (e.g. directLaunch), 0 when it can be closed. */
    public static int handleAttach(int pid) {
        try {
            say("attach request pid=" + pid);
            IBinder am = null;
            for (int i = 0; i < 1200; i++) {
                am = FakeServiceManager.peek("activity");
                if (am != null
                        && !am.getClass().getName().endsWith("DeferredBinder")) {
                    break;
                }
                try {
                    Thread.sleep(100);
                } catch (InterruptedException ignored) {
                }
            }
            if (am == null) {
                say("no ActivityManagerService");
                return 0;
            }
            String pname = processNameForPid(am, pid);
            if (pname != null && !"a11.home".equals(pname)
                    && !pname.equals(sTargetPackage)) {
                say("skip attach pid=" + pid + " name=" + pname);
                return 0;
            }
            Class<?> c = iat();
            if (c == null) {
                return 0;
            }
            Object thread = Proxy.newProxyInstance(CL, new Class<?>[]{c},
                    new Handler(new NativeSink()));
            Method m = findMethod(am.getClass(), "attachApplicationLocked", 4);
            if (m == null) {
                say("no attachApplicationLocked");
                return 0;
            }
            m.setAccessible(true);
            long startSeq = processStartSeq(am, pid);
            ensureUidRecord(am, sRecordUid, pid);
            for (int attempt = 0; attempt < 60; attempt++) {
                try {
                    Object r = m.invoke(am, thread, pid, sRecordUid, startSeq);
                    say("attach pid=" + pid + " uid=" + sRecordUid
                            + " seq=" + startSeq + " -> " + r);
                    return 1;
                } catch (InvocationTargetException e) {
                    say("attach attempt " + attempt + ": " + e.getCause());
                    try {
                        Thread.sleep(500);
                    } catch (InterruptedException ignored) {
                    }
                }
            }
        } catch (Throwable t) {
            say("handleAttach: " + t);
            t.printStackTrace();
        }
        return 0;
    }

    /* ---------------- app side ---------------- */

    private static final class TokenBinder implements IBinder {
        @Override
        public boolean transact(int code, Parcel data, Parcel reply, int flags) {
            return false;
        }

        @Override
        public String getInterfaceDescriptor() {
            return null;
        }

        @Override
        public boolean pingBinder() {
            return true;
        }

        @Override
        public boolean isBinderAlive() {
            return true;
        }

        @Override
        public IInterface queryLocalInterface(String descriptor) {
            return null;
        }

        @Override
        public void dump(FileDescriptor fd, String[] args) {
        }

        @Override
        public void dumpAsync(FileDescriptor fd, String[] args) {
        }

        @Override
        public void linkToDeath(IBinder.DeathRecipient recipient, int flags) {
        }

        @Override
        public boolean unlinkToDeath(IBinder.DeathRecipient recipient, int flags) {
            return true;
        }
    }

    private static final class ContentProviderBinder extends Binder {
        @Override
        protected boolean onTransact(int code, Parcel data, Parcel reply, int flags) {
            try {
                if (reply != null) {
                    reply.writeNoException();
                    reply.writeInt(0); /* null Bundle for Settings calls */
                }
                return true;
            } catch (Throwable t) {
                say("provider transact " + code + ": " + t);
                return false;
            }
        }
    }

    private static void writeSettingsHolder(Parcel reply) {
        try {
            Class<?> pic = Class.forName("android.content.pm.ProviderInfo");
            java.lang.reflect.Constructor<?> pc = pic.getDeclaredConstructor();
            pc.setAccessible(true);
            Object pi = pc.newInstance();
            setField(pi, "authority", "settings");
            setField(pi, "packageName", "android");
            setField(pi, "name", "SettingsProvider");
            setField(pi, "processName", "android");
            setField(pi, "enabled", Boolean.TRUE);
            setField(pi, "exported", Boolean.TRUE);
            Class<?> aic = Class.forName("android.content.pm.ApplicationInfo");
            java.lang.reflect.Constructor<?> ac = aic.getDeclaredConstructor();
            ac.setAccessible(true);
            Object ai = ac.newInstance();
            setField(ai, "packageName", "android");
            setField(ai, "uid", 1000);
            setField(pi, "applicationInfo", ai);
            Method wp = pic.getMethod("writeToParcel", Parcel.class, int.class);
            wp.invoke(pi, reply, 0);
        } catch (InvocationTargetException e) {
            say("settings holder threw " + e.getCause());
            if (e.getCause() != null) {
                e.getCause().printStackTrace();
            }
        } catch (Throwable t) {
            say("settings holder failed " + t.getClass().getName() + " " + t);
        }
        reply.writeStrongBinder(new ContentProviderBinder());
        reply.writeStrongBinder(null);
        reply.writeInt(1);
    }

    private static int sTransLog;

    private static final class AMBinder implements IBinder {
        @Override
        public boolean transact(int code, Parcel data, Parcel reply, int flags)
                throws RemoteException {
            if (sTransLog < 60) {
                sTransLog++;
                say("AM transact code=" + code);
            }
            if (code == attachCode()) {
                try {
                    /* The app-side Parcel and the system_server Parcel are not
                     * necessarily the same libbinder build, so
                     * Parcel.enforceInterface() rejects the interface token
                     * ("Expecting header 0x53595354 but found 0x0").  The
                     * token layout is still deterministic: strictPolicy,
                     * workSource, vendor header, String16 descriptor, then the
                     * IApplicationThread binder.  Walk the offsets instead of
                     * calling enforceInterface(). */
                    int size = data.dataSize();
                    data.setDataPosition(0);
                    int w0 = data.readInt();
                    int w1 = data.readInt();
                    int w2 = data.readInt();
                    say("attach parcel size=" + size + " words=" + w0 + "," + w1
                            + "," + Integer.toHexString(w2));
                    IBinder b = null;
                    int[] positions = new int[]{12, 8, 0};
                    for (int i = 0; i < positions.length; i++) {
                        try {
                            data.setDataPosition(positions[i]);
                            String d = data.readString();
                            if (d != null && d.endsWith("IActivityManager")) {
                                b = data.readStrongBinder();
                                data.readLong(); /* startSeq */
                                say("attach parsed at " + positions[i]
                                        + " desc=" + d + " binder=" + b);
                                break;
                            }
                            say("attach desc at " + positions[i] + " = " + d);
                        } catch (Throwable t) {
                            say("attach parse at " + positions[i] + ": " + t);
                        }
                    }
                    if (b != null) {
                        sAppThread = b;
                    }
                    if (reply != null) {
                        reply.writeNoException();
                    }
                    startAttach();
                    return true;
                } catch (Throwable t) {
                    say("attach transact: " + t);
                    t.printStackTrace();
                    if (reply != null) {
                        try {
                            reply.writeNoException();
                        } catch (Throwable ignored) {
                        }
                    }
                    startAttach();
                    return true;
                }
            }
            if (code == 22) { /* getContentProvider */
                if (reply != null) {
                    reply.writeNoException();
                    reply.writeInt(1); /* typed ContentProviderHolder follows */
                    writeSettingsHolder(reply);
                }
                return true;
            }
            if (reply != null) {
                reply.writeNoException();
            }
            return true;
        }

        @Override
        public String getInterfaceDescriptor() {
            return AM_DESCRIPTOR;
        }

        @Override
        public boolean pingBinder() {
            return true;
        }

        @Override
        public boolean isBinderAlive() {
            return true;
        }

        @Override
        public IInterface queryLocalInterface(String descriptor) {
            return null;
        }

        @Override
        public void dump(FileDescriptor fd, String[] args) {
        }

        @Override
        public void dumpAsync(FileDescriptor fd, String[] args) {
        }

        @Override
        public void linkToDeath(IBinder.DeathRecipient recipient, int flags) {
        }

        @Override
        public boolean unlinkToDeath(IBinder.DeathRecipient recipient, int flags) {
            return true;
        }
    }

    private static int attachCode() {
        if (sAttachCode < 0) {
            /* IActivityManager.Stub.TRANSACTION_attachApplication is hidden API
             * (MAX-TARGET-O); reflection is blocked in an app-target process.
             * The value is stable for the A11 framework.jar used here. */
            sAttachCode = 18;
            try {
                Class<?> st = Class.forName("android.app.IActivityManager$Stub");
                Field f = st.getField("TRANSACTION_attachApplication");
                sAttachCode = f.getInt(null);
            } catch (Throwable t) {
                say("attach transaction hardcoded 18 (" + t + ")");
            }
        }
        return sAttachCode;
    }

    private static IBinder sActivityBinder;

    private static synchronized IBinder activityBinder() {
        if (sActivityBinder == null) {
            sActivityBinder = new AMBinder();
        }
        return sActivityBinder;
    }

    /* The app child cannot use java.net.Socket here: libcore's InetAddress /
     * socket path calls a WS1 libc shim slot that has no QNX implementation
     * and spins forever (observed at libjavacore.so+0x198dd).  The probe
     * registers this native, which speaks the bridge protocol with a plain
     * QNX socket and calls deliverFrame() for every length-prefixed Parcel. */
    private static native int nativeAttachBridge(int pid, String proc);
    private static native int nativeReadTouch();

    private static void startAttach() {
        Thread t = new Thread(new Runnable() {
            @Override
            public void run() {
                try {
                    if (sAppThread == null) {
                        Object at = null;
                        for (int i = 0; i < 200; i++) {
                            at = Class.forName("android.app.ActivityThread")
                                    .getMethod("currentActivityThread")
                                    .invoke(null);
                            if (at != null) {
                                break;
                            }
                            Thread.sleep(50);
                        }
                        if (at != null) {
                            Field f = at.getClass().getDeclaredField("mAppThread");
                            f.setAccessible(true);
                            sAppThread = f.get(at);
                        }
                    }
                    say("startAttach appThread=" + sAppThread);
                    if (sPlayerMode) {
                        say("startAttach player: local AMS, no system_server bridge");
                        return;
                    }
                    int rc = nativeAttachBridge(Process.myPid(), currentProcessName());
                    say("nativeAttachBridge rc=" + rc);
                } catch (Throwable t) {
                    say("startAttach: " + t);
                    t.printStackTrace();
                }
            }
        }, "a11bridge-attach");
        t.setDaemon(true);
        t.start();
    }

    private static boolean sInProcWatcherStarted;

    /* Runs inside the Home app child.  It reads the launch URI directly and
     * creates the target activity in this already-running ActivityThread.
     * This avoids depending on the system_server -> app command channel. */
    private static void startInProcessLaunchWatcher() {
        if (sInProcWatcherStarted)
            return;
        sInProcWatcherStarted = true;
        String proc = currentProcessName();
        if (!"a11.home".equals(proc)) {
            say("INPROC skip proc=" + proc);
            return;
        }
        try {
            startManifestWatcher();
        } catch (Throwable t2) {
            say("MANIFEST watcher start: " + t2);
        }
        Thread t = new Thread(new Runnable() {
            @Override
            public void run() {
                String last = "";
                int poll = 0;
                boolean ams = forceAms();
                say("INPROC watcher started pid=" + Process.myPid()
                        + " ams=" + ams);
                for (;;) {
                    if (ams) {
                        try {
                            Thread.sleep(500);
                        } catch (InterruptedException ignored) {
                        }
                        continue;
                    }
                    try {
                        String uri = readLaunchUri();
                        if ((poll++ % 20) == 0) {
                            say("INPROC poll "
                                    + (uri == null ? "null" : ("" + uri.length())));
                        }
                        if (uri != null && uri.length() > 0
                                && !uri.equals(last)) {
                            last = uri;
                            say("INPROC uri=" + uri);
                            String decoded = URLDecoder.decode(uri, "UTF-8");
                            if (decoded.startsWith("a11-install://")) {
                                say("INPROC skip install request");
                                continue;
                            }
                            String rest = decoded.startsWith("android://")
                                    ? decoded.substring("android://".length())
                                    : decoded;
                            int q = rest.indexOf('?');
                            String pkg = q >= 0 ? rest.substring(0, q) : rest;
                            String query = q >= 0
                                    ? rest.substring(q + 1) : "";
                            String act = null;
                            String[] parts = query.split("&");
                            for (int i = 0; i < parts.length; i++) {
                                if (parts[i].startsWith("activity-name=")) {
                                    act = parts[i].substring(
                                            "activity-name=".length());
                                }
                            }
                            if (pkg.length() > 0 && !"a11.home".equals(pkg)) {
                                directLaunch(pkg, act);
                            }
                        }
                    } catch (Throwable e) {
                        say("INPROC watcher: " + e);
                    }
                    try {
                        Thread.sleep(500);
                    } catch (InterruptedException ignored) {
                    }
                }
            }
        }, "a11-inproc-launch");
        t.setDaemon(true);
        t.start();
    }

    private static boolean sInputStarted;

    private static volatile boolean sGcScheduled;

    /* The first touch allocates MotionEvents and can trigger a GC while the
     * main thread is inside dispatchTouchEvent.  ART's suspend-all then times
     * out on QNX ("Thread suspension timed out: main") and aborts the app.
     * Run one GC while the app is idle right after resume, so a later tap has
     * free heap and does not need a collection mid-dispatch. */
    private static void scheduleIdleGc() {
        if (sGcScheduled)
            return;
        sGcScheduled = true;
        Thread t = new Thread(new Runnable() {
            @Override
            public void run() {
                try {
                    Thread.sleep(8000);
                    say("IDLEGC begin");
                    System.gc();
                    say("IDLEGC done");
                } catch (Throwable e) {
                    say("IDLEGC " + e);
                }
            }
        }, "a11-idle-gc");
        t.setDaemon(true);
        t.start();
    }

    private static void startInput() {
        if (sInputStarted)
            return;
        sInputStarted = true;
        Thread t = new Thread(new Runnable() {
            @Override
            public void run() {
                say("INPUT thread start pid=" + Process.myPid());
                for (;;) {
                    int v = nativeReadTouch();
                    if (v < 0) {
                        try {
                            Thread.sleep(100);
                        } catch (InterruptedException ignored) {
                        }
                        continue;
                    }
                    int x = v & 0x7ff;
                    int y = (v >> 11) & 0x7ff;
                    int a = (v >> 22) & 0xf;
                    injectTouch(x, y, a);
                }
            }
        }, "a11-input");
        t.setDaemon(true);
        t.start();
    }

    public static void injectTouch(final int x, final int y, final int action) {
        say("INPUT touch " + x + "," + y + " a=" + action);
        Runnable dispatch = new Runnable() {
            @Override
            public void run() {
                View v = sCurrentView;
                if (v == null)
                    v = sHomeView;
                if (v == null)
                    return;
                say("INPUT dispatch begin a=" + action + " v=" + v
                        + " thread=" + Thread.currentThread().getName());
                long now = android.os.SystemClock.uptimeMillis();
                android.view.MotionEvent e =
                        android.view.MotionEvent.obtain(now, now, action,
                                (float) x, (float) y, 0);
                say("INPUT event obtained a=" + action);
                boolean handled;
                try {
                    handled = v.dispatchTouchEvent(e);
                } catch (Throwable t) {
                    say("INPUT dispatch error: " + t);
                    t.printStackTrace();
                    e.recycle();
                    return;
                }
                e.recycle();
                sDisplayDirty = true;
                say("INPUT dispatched " + x + "," + y + " handled="
                        + handled + " view=" + v);
            }
        };
        if (Looper.myLooper() == Looper.getMainLooper()) {
            dispatch.run();
        } else {
            new android.os.Handler(Looper.getMainLooper()).post(dispatch);
        }
    }

    private static native int nativeDisplayInit();

    private static native void nativeDisplayPresent(int[] pixels, int w, int h);

    private static native void nativePatchHandleBind();

    /* Calls ActivityThread.handleBindApplication on the main thread via JNI,
     * bypassing H.dispatchMessage and Java reflection so a real pending
     * exception (and its stack) can be observed. */
    private static native void nativeHandleBind(Object at, Object data);

    /* Tell the native app-child watchdog that a direct launch is a valid
     * app lifecycle even though bindApplication never runs. */
    private static native void nativeMarkAttached();

    /* Explicitly run JNI_OnLoad for an app native library.  The reserved-
     * address loader used by this runtime does not always invoke it. */
    private static native void nativeJniOnLoad(String path);

    private static native void nativeRegisterJniHelper(Class<?> helper);

    private static native long nativeOpenNativeLibrary(String path,
            ClassLoader loader, String searchPath);

    private static native void nativeSetSourceDir(String dir);

    private static native void nativeSetLibraryPath(String path);

    private static void runAppJniHelper(ApplicationInfo ai, Object loaded) {
        if (!sPlayerMode || ai == null || loaded == null)
            return;
        try {
            File jar = new File("/accounts/devuser/a11art/a11helper.jar");
            if (!jar.exists()) {
                say("JNIHELPER jar missing");
                return;
            }
            ClassLoader parent = (ClassLoader) loaded.getClass()
                    .getMethod("getClassLoader").invoke(loaded);
            dalvik.system.DexClassLoader dcl =
                    new dalvik.system.DexClassLoader(
                            jar.getAbsolutePath(),
                            ai.dataDir + "/code_cache",
                            ai.nativeLibraryDir, parent);
            Class<?> hc = Class.forName("a11.JniHelper", true, dcl);
            nativeRegisterJniHelper(hc);
            Method run = hc.getMethod("run", String.class);
            String[] dirs = new String[] {
                    ai.nativeLibraryDir,
                    ai.dataDir == null ? null : ai.dataDir + "/files/lib"
            };
            for (int i = 0; i < dirs.length; i++) {
                if (dirs[i] == null)
                    continue;
                File[] fs = new File(dirs[i]).listFiles();
                if (fs == null)
                    continue;
                for (int j = 0; j < fs.length; j++) {
                    if (!fs[j].getName().endsWith(".so"))
                        continue;
                    String fname = fs[j].getName();
                    try {
                        Object r = run.invoke(null,
                                fs[j].getAbsolutePath());
                        say("JNIHELPER run " + fname + " -> " + r);
                    } catch (InvocationTargetException e) {
                        say("JNIHELPER run " + fname + ": "
                                + e.getCause());
                    }
                }
            }
            say("JNIHELPER done");
        } catch (Throwable t) {
            say("JNIHELPER: " + t);
            t.printStackTrace();
        }
    }

    private static void jniOnLoadNativeLibraries(ApplicationInfo ai) {
        if (!sPlayerMode || ai == null)
            return;
        String[] dirs = new String[] {
                ai.nativeLibraryDir,
                ai.dataDir == null ? null : ai.dataDir + "/files/lib"
        };
        for (int i = 0; i < dirs.length; i++) {
            if (dirs[i] == null)
                continue;
            File[] fs = new File(dirs[i]).listFiles();
            if (fs == null)
                continue;
            for (int j = 0; j < fs.length; j++) {
                if (!fs[j].getName().endsWith(".so"))
                    continue;
                try {
                    say("JNI_ONLOAD call " + fs[j].getAbsolutePath());
                    nativeJniOnLoad(fs[j].getAbsolutePath());
                } catch (Throwable t) {
                    say("JNI_ONLOAD " + fs[j].getName() + ": " + t);
                }
            }
        }
    }

    private static boolean sDisplayStarted;
    private static final AtomicBoolean sRenderQueued = new AtomicBoolean();
    private static volatile boolean sDisplayDirty = true;
    private static int sDisplayPollLog;
    private static String sLastMainTop;
    private static int sMainStuck;
    private static int sMainDumps;
    private static final String[] sTraceRing = new String[256];
    private static int sTraceIdx;

    private static String stackLine(StackTraceElement[] st) {
        StringBuilder sb = new StringBuilder();
        int n = st.length < 8 ? st.length : 8;
        for (int i = 0; i < n; i++) {
            sb.append(st[i].toString()).append(" <- ");
        }
        return sb.toString();
    }

    private static void startMainSampler() {
        Thread t = new Thread(new Runnable() {
            @Override
            public void run() {
                while (Looper.getMainLooper() == null) {
                    try {
                        Thread.sleep(50);
                    } catch (InterruptedException ignored) {
                    }
                }
                Thread mt = Looper.getMainLooper().getThread();
                while (true) {
                    try {
                        StackTraceElement[] st = mt.getStackTrace();
                        if (st.length > 0) {
                            synchronized (sTraceRing) {
                                sTraceRing[sTraceIdx++ & 255] =
                                        mt.getState() + " " + stackLine(st);
                            }
                        }
                    } catch (Throwable ignored) {
                    }
                    try {
                        Thread.sleep(10);
                    } catch (InterruptedException ignored) {
                    }
                }
            }
        }, "a11sampler");
        t.setDaemon(true);
        t.start();
    }

    private static void dumpTraceRing() {
        synchronized (sTraceRing) {
            int n = sTraceIdx < 256 ? sTraceIdx : 256;
            if (n > 100) {
                n = 100;
            }
            int start = sTraceIdx - n;
            for (int i = 0; i < n; i++) {
                int idx = (start + i) & 255;
                String s = sTraceRing[idx];
                if (s != null) {
                    say("TRACE " + s);
                }
            }
        }
    }
    private static volatile View sHomeView;
    private static volatile View sCurrentView;
    private static Bitmap sDisplayBitmap;
    private static Canvas sDisplayCanvas;
    private static int sRenderLog;
    private static int sFrameDump;
    private static long sLastPresentSum;
    private static int sLastPresentNz;
    private static boolean sHavePresented;

    private static View contentOf(View decor) {
        try {
            View c = decor.findViewById(android.R.id.content);
            return c != null ? c : decor;
        } catch (Throwable t) {
            return decor;
        }
    }

    /* The compact A11 window is not shown by BlackBerry's window manager.  Its
     * ViewRoot still tries to lay out and draw the same views that we render
     * offscreen, which keeps the main thread busy and delays touch dispatch.
     * Hide the framework decor and render the content view directly. */
    private static void hideFrameworkDecor(View v) {
        try {
            final View decor = v.getRootView();
            if (decor != null && decor != v) {
                decor.setVisibility(View.GONE);
                new android.os.Handler(Looper.getMainLooper()).postDelayed(new Runnable() {
                    @Override
                    public void run() {
                        try {
                            decor.setVisibility(View.GONE);
                        } catch (Throwable ignored) {
                        }
                    }
                }, 500);
            }
        } catch (Throwable t) {
            say("DISPLAY hide decor: " + t);
        }
    }

    public static void setHomeView(View v) {
        sHomeView = v;
        sCurrentView = v;
        sHavePresented = false;
        sFrameDump = 1; /* debug PPM dump disabled; it costs 6 MB per launch */
        sDisplayDirty = true;
        hideFrameworkDecor(v);
        say("DISPLAY home view set " + v);
        startDisplay();
    }

    private static Object currentActivityThread() {
        try {
            Class<?> c = Class.forName("android.app.ActivityThread");
            Object at = c.getMethod("currentActivityThread").invoke(null);
            if (at != null) {
                return at;
            }
        } catch (Throwable t) {
            say("DISPLAY currentActivityThread: " + t);
        }
        try {
            Class<?> c = Class.forName("android.app.ActivityThread");
            Field f = findField(c, "sCurrentActivityThread");
            if (f != null) {
                f.setAccessible(true);
                return f.get(null);
            }
        } catch (Throwable t) {
            say("DISPLAY sCurrentActivityThread: " + t);
        }
        return null;
    }

    private static int activityCount(Object at) {
        try {
            Field f = findField(at.getClass(), "mActivities");
            if (f == null) {
                return -1;
            }
            f.setAccessible(true);
            Object map = f.get(at);
            if (map == null) {
                return -2;
            }
            return ((Integer) map.getClass().getMethod("size").invoke(map)).intValue();
        } catch (Throwable t) {
            return -3;
        }
    }

    private static Object findActivity(Object at) throws Exception {
        Field f = findField(at.getClass(), "mActivities");
        if (f == null) {
            return null;
        }
        f.setAccessible(true);
        Object map = f.get(at);
        if (map == null) {
            return null;
        }
        Method size = map.getClass().getMethod("size");
        Method valueAt = map.getClass().getMethod("valueAt", int.class);
        int n = ((Integer) size.invoke(map)).intValue();
        for (int i = 0; i < n; i++) {
            Object rec = valueAt.invoke(map, i);
            if (rec == null) {
                continue;
            }
            Field af = findField(rec.getClass(), "activity");
            if (af == null) {
                continue;
            }
            af.setAccessible(true);
            Object a = af.get(rec);
            if (a != null) {
                return a;
            }
        }
        return null;
    }

    private static Bitmap sFallbackBitmap;
    private static Canvas sFallbackCanvas;
    private static android.graphics.Paint sFallbackPaint;
    private static boolean sRawHomeLogged;

    /* Dependency-free home frame: fills an int[] directly and posts it to the
     * QNX screen.  Used when the framework Activity path is unavailable, so
     * the display path can still be verified end to end. */
    private static void renderRawHome(int w, int h, int[] px) {
        for (int y = 0; y < h; y++) {
            int row = y * w;
            for (int x = 0; x < w; x++) {
                int c;
                if (y < 56) {
                    c = 0xFF101010;
                } else if (y >= h - 72) {
                    c = 0xFF0D47A1;
                } else {
                    int gx = (x - 40) / 200;
                    int gy = (y - 100) / 220;
                    int lx = (x - 40) % 200;
                    int ly = (y - 100) % 220;
                    if (x >= 40 && gy >= 0 && gy < 2 && gx >= 0 && gx < 6
                            && lx < 140 && ly < 140) {
                        c = 0xFFE0E0E0;
                    } else {
                        c = 0xFF202124;
                    }
                }
                px[row + x] = c;
            }
        }
        nativeDisplayPresent(px, w, h);
        if (!sRawHomeLogged) {
            sRawHomeLogged = true;
            say("DISPLAY raw home frame " + w + "x" + h);
        }
    }

    private static void renderFallback(int w, int h, int[] pixels) {
        try {
            if (sFallbackBitmap == null) {
                sFallbackBitmap = Bitmap.createBitmap(w, h, Bitmap.Config.ARGB_8888);
                sFallbackCanvas = new Canvas(sFallbackBitmap);
                sFallbackPaint = new android.graphics.Paint();
                sFallbackPaint.setAntiAlias(true);
            }
            sFallbackCanvas.drawColor(0xFFF2F2F2);
            sFallbackPaint.setColor(0xFF202020);
            sFallbackPaint.setTextSize(54);
            sFallbackCanvas.drawText("Android 11 on QNX", 64, 150, sFallbackPaint);
            sFallbackPaint.setTextSize(30);
            sFallbackCanvas.drawText("system_server + ART running", 64, 220, sFallbackPaint);
            sFallbackCanvas.drawText("QNX screen frame", 64, 270, sFallbackPaint);
            sFallbackBitmap.getPixels(pixels, 0, w, 0, 0, w, h);
            nativeDisplayPresent(pixels, w, h);
        } catch (Throwable t) {
            say("DISPLAY fallback: " + t);
        }
    }

    private static void renderView(View view, int w, int h, int[] pixels) {
        try {
            /* Render the content view itself.  The framework decor is hidden;
             * calling getRootView() here would measure/draw the hidden decor
             * and reintroduce the duplicate traversal. */
            View root = view;
            root.measure(View.MeasureSpec.makeMeasureSpec(w, View.MeasureSpec.EXACTLY),
                    View.MeasureSpec.makeMeasureSpec(h, View.MeasureSpec.EXACTLY));
            root.layout(0, 0, w, h);
            if (sDisplayBitmap == null) {
                sDisplayBitmap = Bitmap.createBitmap(w, h, Bitmap.Config.ARGB_8888);
                sDisplayCanvas = new Canvas(sDisplayBitmap);
            }
            sDisplayCanvas.drawColor(Color.WHITE);
            root.draw(sDisplayCanvas);
            sDisplayBitmap.getPixels(pixels, 0, w, 0, 0, w, h);
            long sum = 0;
            int nz = 0;
            for (int i = 0; i < pixels.length; i += 31) {
                int v = pixels[i];
                sum = sum * 31 + v;
                if ((v & 0x00FFFFFF) != 0) {
                    nz++;
                }
            }
            /* A 1440x1440 ARGB frame is 7.9 MB.  Sending it every 250 ms
             * overwhelms a11dispd and grows native memory until bad_alloc.
             * Present only when the rendered pixels actually changed. */
            if (sHavePresented && sum == sLastPresentSum
                    && nz == sLastPresentNz) {
                return;
            }
            sLastPresentSum = sum;
            sLastPresentNz = nz;
            sHavePresented = true;
            nativeDisplayPresent(pixels, w, h);
            sRenderLog++;
            if ((sRenderLog % 20) == 1) {
                say("DISPLAY render view sum=" + sum + " nz=" + nz
                        + " n=" + sRenderLog);
            }
            if (sFrameDump == 0) {
                sFrameDump = 1;
                try {
                    java.io.FileOutputStream fo = new java.io.FileOutputStream(
                            "/accounts/devuser/a11art/homescreen.ppm");
                    fo.write(("P6\n" + w + " " + h + "\n255\n")
                            .getBytes("ISO-8859-1"));
                    byte[] row = new byte[w * 3];
                    for (int y = 0; y < h; y++) {
                        for (int x = 0; x < w; x++) {
                            int v = pixels[y * w + x];
                            row[x * 3] = (byte) ((v >> 16) & 0xff);
                            row[x * 3 + 1] = (byte) ((v >> 8) & 0xff);
                            row[x * 3 + 2] = (byte) (v & 0xff);
                        }
                        fo.write(row);
                    }
                    fo.close();
                    say("DISPLAY frame dumped");
                } catch (Throwable t2) {
                    say("DISPLAY dump: " + t2);
                }
            }
        } catch (Throwable t) {
            say("DISPLAY render: " + t);
            t.printStackTrace();
        }
    }

    private static void renderActivity(Object activity, int w, int h, int[] pixels) {
        try {
            Object window = activity.getClass().getMethod("getWindow").invoke(activity);
            View decor = (View) window.getClass().getMethod("getDecorView").invoke(window);
            renderView(contentOf(decor), w, h, pixels);
        } catch (Throwable t) {
            say("DISPLAY render activity: " + t);
        }
    }

    /* Software rendering at 1440x1440 can take longer than the poll interval.
     * Never queue a second render while one is still running on the UI
     * thread: the backlog otherwise exhausts native and Java memory. */
    private static void postDisplayRender(Runnable r) {
        if (!sRenderQueued.compareAndSet(false, true)) {
            return;
        }
        new android.os.Handler(Looper.getMainLooper()).post(new Runnable() {
            @Override
            public void run() {
                try {
                    r.run();
                } finally {
                    sRenderQueued.set(false);
                }
            }
        });
    }

    private static void startDisplay() {
        if (sDisplayStarted) {
            return;
        }
        sDisplayStarted = true;
        Thread t = new Thread(new Runnable() {
            @Override
            public void run() {
                final int w = FRAME_W;
                final int h = FRAME_H;
                final int[] pixels = new int[w * h];
                try {
                    say("DISPLAY init rc=" + nativeDisplayInit());
                } catch (Throwable t) {
                    say("DISPLAY init: " + t);
                }
                Thread mainWatch = new Thread(new Runnable() {
                    @Override
                    public void run() {
                        try {
                            Thread.sleep(12000);
                        } catch (InterruptedException ignored) {
                        }
                        if (sAppThread != null) {
                            return;
                        }
                        try {
                            java.util.Map<Thread, StackTraceElement[]> all =
                                    Thread.getAllStackTraces();
                            for (java.util.Map.Entry<Thread, StackTraceElement[]> e
                                    : all.entrySet()) {
                                if (!"main".equals(e.getKey().getName())) {
                                    continue;
                                }
                                say("DISPLAY main pre-attach state="
                                        + e.getKey().getState());
                                StackTraceElement[] st = e.getValue();
                                for (int i = 0; i < st.length; i++) {
                                    say("DISPLAY main   at " + st[i]);
                                }
                            }
                        } catch (Throwable t) {
                            say("DISPLAY main watch: " + t);
                        }
                    }
                }, "a11mainwatch");
                mainWatch.setDaemon(true);
                mainWatch.start();
                while (true) {
                    try {
                        final View hv = sHomeView;
                        if (hv != null) {
                            if (sDisplayDirty) {
                                postDisplayRender(new Runnable() {
                                    @Override
                                    public void run() {
                                        sDisplayDirty = false;
                                        renderView(hv, w, h, pixels);
                                    }
                                });
                            }
                        } else {
                            Object at = currentActivityThread();
                            Object activity = at == null ? null : findActivity(at);
                            int count = at == null ? -1 : activityCount(at);
                            if (sAppThread != null && count == 0
                                    && (sDisplayPollLog % 100) == 0) {
                                renderRawHome(w, h, pixels);
                            }
                            try {
                                Thread mt = Looper.getMainLooper() == null ? null
                                        : Looper.getMainLooper().getThread();
                                if (mt != null) {
                                    StackTraceElement[] mst = mt.getStackTrace();
                                    String top = mst.length > 0
                                            ? mst[0].toString() : "(empty)";
                                    if (!top.equals(sLastMainTop)) {
                                        sLastMainTop = top;
                                        sMainStuck = 0;
                                        say("MAINTRACE " + mt.getState()
                                                + " top=" + top + " | "
                                                + (mst.length > 1
                                                        ? mst[1].toString() : "-"));
                                    } else {
                                        sMainStuck++;
                                    }
                                    if (sMainStuck == 40 && sMainDumps < 4) {
                                        sMainDumps++;
                                        say("MAINDUMP pid=" + Process.myPid()
                                                + " state=" + mt.getState()
                                                + " frames=" + mst.length);
                                        int lim = Math.min(mst.length, 18);
                                        for (int i = 0; i < lim; i++) {
                                            say("MAINDUMP   at " + mst[i]);
                                        }
                                    }
                                }
                            } catch (Throwable ignored) {
                            }
                            if (sDisplayPollLog < 50
                                    || (sDisplayPollLog % 20) == 0) {
                                say("DISPLAY poll pid=" + Process.myPid()
                                        + " at=" + (at != null)
                                        + " n=" + count
                                        + " act=" + (activity != null));
                            }
                            sDisplayPollLog++;
                            if (activity != null && sDisplayDirty) {
                                final Object a = activity;
                                postDisplayRender(new Runnable() {
                                    @Override
                                    public void run() {
                                        sDisplayDirty = false;
                                        renderActivity(a, w, h, pixels);
                                    }
                                });
                            }
                        }
                    } catch (Throwable t) {
                        say("DISPLAY poll: " + t);
                    }
                    try {
                        Thread.sleep(500);
                    } catch (InterruptedException ignored) {
                    }
                }
            }
        }, "a11display");
        t.setDaemon(true);
        t.start();
    }

    private static void connectAndAttach(int pid, String proc) {
        try {
            if (sAppOut == null) {
                Socket s = new Socket("127.0.0.1", PORT);
                s.setTcpNoDelay(true);
                sAppIn = new DataInputStream(s.getInputStream());
                sAppOut = new DataOutputStream(s.getOutputStream());
                startReader(s, sAppIn);
                sAppOut.writeBytes("ATTACH " + pid + " " + proc + "\n");
                sAppOut.flush();
                say("connected as pid=" + pid + " " + proc);
            }
        } catch (Throwable t) {
            say("connect: " + t);
            t.printStackTrace();
        }
    }

    private static void startReader(final Socket s, final DataInputStream in) {
        Thread t = new Thread(new Runnable() {
            @Override
            public void run() {
                readLoop(in);
            }
        }, "a11bridge-reader");
        t.setDaemon(true);
        t.start();
    }

    private static void readLoop(DataInputStream in) {
        while (true) {
            try {
                int len = in.readInt();
                if (len < 0 || len > (8 << 20)) {
                    say("bad frame " + len);
                    return;
                }
                byte[] b = new byte[len];
                in.readFully(b);
                deliverFrame(b);
            } catch (Throwable t) {
                say("readLoop: " + t);
                t.printStackTrace();
                return;
            }
        }
    }

    /* Called from the native QNX-socket reader thread (and from readLoop). */
    /* Build ActivityThread.AppBindData from the bindApplication arguments and
     * invoke handleBindApplication through nativeHandleBind on the main
     * thread.  This avoids both H.dispatchMessage and Method.invoke, which
     * currently surface a corrupted pending-exception object. */
    private static Object sLoadedApk;

    /* Minimal bind: set just enough ActivityThread/Instrumentation state for
     * performLaunchActivity, without running handleBindApplication (which
     * still dies in the QNX/ART exception path). */
    private static void minimalBind(final Object at, final Object data) {
        try {
            Object instr = Class.forName("android.app.Instrumentation")
                    .getDeclaredConstructor().newInstance();
            setField(instr, "mThread", at);
            setField(at, "mInstrumentation", instr);
            setField(at, "mBoundApplication", data);
            Object cfg = getField(data, "config");
            if (cfg != null) {
                setField(at, "mConfiguration", cfg);
                setField(at, "mCompatConfiguration", cfg);
                say("MINIBIND config installed");
            }
            say("MINIBIND instrumentation ok");
            if (sLoadedApk != null) {
                Method ma = sLoadedApk.getClass().getMethod("makeApplication",
                        boolean.class,
                        Class.forName("android.app.Instrumentation"));
                Object app = ma.invoke(sLoadedApk, Boolean.FALSE, instr);
                setField(at, "mInitialApplication", app);
                say("MINIBIND app=" + app);
            } else {
                say("MINIBIND no LoadedApk");
            }
        } catch (InvocationTargetException e) {
            say("MINIBIND threw " + e.getCause());
            if (e.getCause() != null) {
                e.getCause().printStackTrace();
            }
        } catch (Throwable t) {
            say("MINIBIND failed " + t.getClass().getName() + " " + t);
            t.printStackTrace();
        }
    }

    private static void deliverBind(final Object[] args) {
        try {
            Class<?> dc = Class.forName("android.app.ActivityThread$AppBindData");
            java.lang.reflect.Constructor<?> ctor = dc.getDeclaredConstructor();
            ctor.setAccessible(true);
            final Object data = ctor.newInstance();
            setField(data, "processName", args.length > 0 ? args[0] : null);
            setField(data, "appInfo", args.length > 1 ? args[1] : null);
            Object pl = args.length > 2 ? args[2] : null;
            setField(data, "providers", pl == null ? null : callGet(pl, "getList"));
            setField(data, "instrumentationName", args.length > 3 ? args[3] : null);
            setField(data, "initProfilerInfo", args.length > 4 ? args[4] : null);
            setField(data, "instrumentationArgs", args.length > 5 ? args[5] : null);
            setField(data, "instrumentationWatcher", args.length > 6 ? args[6] : null);
            setField(data, "instrumentationUiAutomationConnection",
                    args.length > 7 ? args[7] : null);
            setField(data, "debugMode", args.length > 8 ? args[8] : null);
            setField(data, "enableBinderTracking", args.length > 9 ? args[9] : null);
            setField(data, "trackAllocation", args.length > 10 ? args[10] : null);
            setField(data, "restrictedBackupMode", args.length > 11 ? args[11] : null);
            setField(data, "persistent", args.length > 12 ? args[12] : null);
            setField(data, "config", args.length > 13 ? args[13] : null);
            setField(data, "compatInfo", args.length > 14 ? args[14] : null);
            if (args.length > 17) {
                setField(data, "buildSerial", args[17]);
            }
            if (args.length > 18) {
                setField(data, "autofillOptions", args[18]);
            }
            if (args.length > 19) {
                setField(data, "contentCaptureOptions", args[19]);
            }
            if (args.length > 20) {
                setField(data, "disabledCompatChanges", args[20]);
            }
            final Object at = currentActivityThread();
            final Object bindAppInfo = args.length > 1 ? args[1] : null;
            final Object bindCompat = args.length > 14 ? args[14] : null;
            try {
                if (bindAppInfo != null && "a11.home".equals(
                        getField(bindAppInfo, "packageName"))) {
                    startInProcessLaunchWatcher();
                    startInput();
                }
            } catch (Throwable ignored) {
            }
            /* ApplicationThread.bindApplication normally posts H.SET_CORE_SETTINGS
             * before H.BIND_APPLICATION.  We bypass both messages, so install
             * the Bundle directly or handleBindApplication NPEs at line 6489. */
            if (at != null && args.length > 16 && args[16] != null) {
                try {
                    Field cf = findField(at.getClass(), "mCoreSettings");
                    if (cf != null) {
                        cf.setAccessible(true);
                        cf.set(at, args[16]);
                        say("BIND core settings installed");
                    }
                } catch (Throwable t) {
                    say("BIND core settings: " + t);
                }
            }
            say("BIND build pid=" + Process.myPid() + " at=" + (at != null)
                    + " app=" + (args.length > 1 ? args[1] : null));
            if (at == null) {
                return;
            }
            android.os.Handler h = new android.os.Handler(Looper.getMainLooper());
            try {
                final Class<?> aiClass =
                        Class.forName("android.content.pm.ApplicationInfo");
                final Class<?> ciClass =
                        Class.forName("android.content.res.CompatibilityInfo");
                final java.lang.reflect.Method gpc =
                        at.getClass().getDeclaredMethod("getPackageInfoNoCheck",
                                aiClass, ciClass);
                gpc.setAccessible(true);
                h.post(new Runnable() {
                    @Override
                    public void run() {
                        try {
                            say("PREBIND uid=" + Process.myUid());
                            Object l = gpc.invoke(at, bindAppInfo, bindCompat);
                            sLoadedApk = l;
                            say("PREBIND LoadedApk ok " + l);
                        } catch (InvocationTargetException e) {
                            say("PREBIND LoadedApk threw " + e.getCause());
                            if (e.getCause() != null) {
                                e.getCause().printStackTrace();
                            }
                        } catch (Throwable t) {
                            say("PREBIND LoadedApk failed "
                                    + t.getClass().getName() + " " + t);
                            t.printStackTrace();
                        }
                    }
                });
            } catch (Throwable t) {
                say("PREBIND setup: " + t);
            }
            h.post(new Runnable() {
                @Override
                public void run() {
                    try {
                        Class<?> dmg = Class.forName(
                                "android.hardware.display.DisplayManagerGlobal");
                        Method gi = dmg.getMethod("getInstance");
                        Object inst = gi.invoke(null);
                        say("PREBIND DisplayManagerGlobal ok " + inst);
                        Method gdi = dmg.getMethod("getDisplayInfo", int.class);
                        Object info = gdi.invoke(inst, 0);
                        say("PREBIND DisplayInfo ok " + info);
                    } catch (InvocationTargetException e) {
                        say("PREBIND DisplayManagerGlobal threw " + e.getCause());
                        if (e.getCause() != null) {
                            e.getCause().printStackTrace();
                        }
                    } catch (Throwable t) {
                        say("PREBIND DisplayManagerGlobal failed "
                                + t.getClass().getName() + " " + t);
                        t.printStackTrace();
                    }
                }
            });
            h.post(new Runnable() {
                @Override
                public void run() {
                    minimalBind(at, data);
                }
            });
        } catch (Throwable t) {
            say("deliverBind: " + t);
            t.printStackTrace();
        }
    }

    public static void deliverFrame(byte[] b) {
        try {
            Parcel p = Parcel.obtain();
            String name;
            int n;
            Object[] args;
            try {
                p.unmarshall(b, 0, b.length);
                p.setDataPosition(0);
                name = p.readString();
                n = p.readInt();
                args = new Object[n];
                for (int i = 0; i < n; i++) {
                    args[i] = p.readValue(CL);
                }
            } finally {
                p.recycle();
            }
            if ("bindApplication".equals(name)) {
                deliverBind(args);
                return;
            }
            if ("directLaunch".equals(name) && n == 2) {
                directLaunch((String) args[0], (String) args[1]);
                return;
            }
            if ("scheduleTransaction".equals(name) && n == 1 && args[0] != null) {
                try {
                    Field f = findField(args[0].getClass(), "mActivityToken");
                    if (f != null) {
                        f.setAccessible(true);
                        f.set(args[0], new TokenBinder());
                        say("APP token=" + f.get(args[0]));
                    } else {
                        say("APP no mActivityToken field");
                    }
                    Method gc = args[0].getClass().getMethod("getCallbacks");
                    Method gl = args[0].getClass().getMethod(
                            "getLifecycleStateRequest");
                    say("APP transaction callbacks=" + gc.invoke(args[0])
                            + " lifecycle=" + gl.invoke(args[0]));
                } catch (Throwable t) {
                    say("set transaction token: " + t);
                }
                if (launchItemOf(args[0]) != null) {
                    say("APP launch transaction intercepted pid="
                            + Process.myPid());
                    postLaunch(args[0]);
                    return;
                }
                say("APP drop transaction pid=" + Process.myPid()
                        + " " + args[0]);
                return;
            }
            Method m = findIatMethod(name, n);
            if (m == null) {
                say("no method " + name + "/" + n);
                return;
            }
            if ("bindApplication".equals(name) && n > 20 && args[20] == null) {
                args[20] = new long[0]; /* AppCompatCallbacks requires non-null */
            }
            if ("scheduleLaunchActivity".equals(name) && n > 0
                    && args[0] == null) {
                args[0] = new TokenBinder(); /* activity token */
            }
            Object target = sAppThread;
            if (target == null) {
                say("no app thread for " + name);
                return;
            }
            m.invoke(target, args);
            say("invoked " + name);
            if ("scheduleTransaction".equals(name) && args.length == 1
                    && args[0] != null) {
                diagnoseTransaction(args[0]);
            }
        } catch (InvocationTargetException e) {
            say("app call threw " + e.getCause());
            e.getCause().printStackTrace();
        } catch (Throwable t) {
            say("deliverFrame: " + t);
            t.printStackTrace();
        }
    }

    private static Object callGet(Object o, String name) {
        try {
            Method m = o.getClass().getMethod(name);
            return m.invoke(o);
        } catch (Throwable t) {
            return null;
        }
    }

    private static Object launchItemOf(Object tx) {
        try {
            Object callbacks = callGet(tx, "getCallbacks");
            if (callbacks instanceof java.util.List) {
                java.util.List<?> list = (java.util.List<?>) callbacks;
                for (int i = 0; i < list.size(); i++) {
                    Object o = list.get(i);
                    if (o != null && o.getClass().getName().endsWith(
                            "LaunchActivityItem")) {
                        return o;
                    }
                }
            }
        } catch (Throwable ignored) {
        }
        return null;
    }

    private static boolean setField(Object o, String name, Object v) {
        try {
            Field f = findField(o.getClass(), name);
            if (f == null) {
                return false;
            }
            f.setAccessible(true);
            f.set(o, v);
            return true;
        } catch (Throwable t) {
            return false;
        }
    }

    private static Object getField(Object o, String name) {
        try {
            Field f = findField(o.getClass(), name);
            if (f == null) {
                return null;
            }
            f.setAccessible(true);
            return f.get(o);
        } catch (Throwable t) {
            return null;
        }
    }

    /* Build an ActivityClientRecord from the LaunchActivityItem and run
     * handleLaunchActivity/handleResumeActivity on the main thread.  This
     * bypasses the H EXECUTE_TRANSACTION dispatch, whose exception handling
     * corrupts the pending exception object in this ART/QNX mix. */
    private static void postLaunch(final Object tx) {
        try {
            final Object item = launchItemOf(tx);
            final Object at = currentActivityThread();
            if (item == null || at == null) {
                say("LAUNCH no item/at " + item + " " + at);
                return;
            }
            say("LAUNCH item pid=" + Process.myPid() + " intent="
                    + getField(item, "mIntent") + " info="
                    + getField(item, "mInfo"));
            android.os.Handler h = new android.os.Handler(Looper.getMainLooper());
            h.post(new Runnable() {
                @Override
                public void run() {
                    try {
                        Class<?> recCls = Class.forName(
                                "android.app.ActivityThread$ActivityClientRecord");
                        Object rec = recCls.getDeclaredConstructor().newInstance();
                        Object token = new TokenBinder();
                        setField(rec, "token", token);
                        setField(rec, "ident",
                                getField(item, "mIdent"));
                        setField(rec, "intent", getField(item, "mIntent"));
                        setField(rec, "activityInfo", getField(item, "mInfo"));
                        setField(rec, "referrer", getField(item, "mReferrer"));
                        setField(rec, "procState",
                                getField(item, "mProcState"));
                        setField(rec, "state", getField(item, "mState"));
                        setField(rec, "pendingResults",
                                getField(item, "mPendingResults"));
                        setField(rec, "pendingNewIntents",
                                getField(item, "mPendingNewIntents"));
                        setField(rec, "overrideConfig",
                                getField(item, "mOverrideConfig"));
                        Method hl = findMethod(at.getClass(),
                                "handleLaunchActivity", 3);
                        if (hl == null) {
                            say("LAUNCH no handleLaunchActivity");
                            return;
                        }
                        hl.setAccessible(true);
                        Object a = hl.invoke(at, rec, null, null);
                        say("LAUNCH handleLaunchActivity -> " + a
                                + " n=" + activityCount(at));
                        Method hr = findMethod(at.getClass(),
                                "handleResumeActivity", 4);
                        if (hr != null) {
                            hr.setAccessible(true);
                            hr.invoke(at, token, Boolean.FALSE,
                                    Boolean.FALSE, "a11");
                            say("LAUNCH handleResumeActivity ok n="
                                    + activityCount(at));
                        }
                        if (sHomeView == null && a != null) {
                            try {
                                Object w = a.getClass().getMethod("getWindow")
                                        .invoke(a);
                                View decor = (View) w.getClass()
                                        .getMethod("getDecorView").invoke(w);
                                setHomeView(contentOf(decor));
                                say("LAUNCH display view set "
                                        + a.getClass().getName());
                            } catch (Throwable t) {
                                say("LAUNCH display: " + t);
                            }
                        }
                    } catch (InvocationTargetException e) {
                        say("LAUNCH threw " + e.getCause());
                        if (e.getCause() != null) {
                            e.getCause().printStackTrace();
                        }
                    } catch (Throwable t) {
                        say("LAUNCH failed " + t);
                        t.printStackTrace();
                    }
                }
            });
        } catch (Throwable t) {
            say("postLaunch: " + t);
        }
    }

    /* Run the ClientTransaction on the main thread and report what happens.
     * If the queued H message does not create the Activity, execute it
     * directly and dump any Throwable instead of silently idling. */
    private static void diagnoseTransaction(final Object tx) {
        try {
            final Object at = currentActivityThread();
            if (at == null) {
                say("DIAG no ActivityThread");
                return;
            }
            android.os.Handler h = new android.os.Handler(Looper.getMainLooper());
            h.postDelayed(new Runnable() {
                @Override
                public void run() {
                    try {
                        say("DIAG pid=" + Process.myPid()
                                + " n0=" + activityCount(at)
                                + " callbacks=" + tx);
                        if (activityCount(at) > 0) {
                            say("DIAG activity already created");
                            return;
                        }
                        int what = -1;
                        try {
                            Class<?> hc = Class.forName("android.app.ActivityThread$H");
                            Field wf = findField(hc, "EXECUTE_TRANSACTION");
                            if (wf != null) {
                                wf.setAccessible(true);
                                what = wf.getInt(null);
                            }
                        } catch (Throwable ignored) {
                        }
                        if (what >= 0) {
                            try {
                                Field mhf = findField(at.getClass(), "mH");
                                if (mhf != null) {
                                    mhf.setAccessible(true);
                                    Object mh = mhf.get(at);
                                    Method rm = mh.getClass().getMethod(
                                            "removeMessages", int.class);
                                    rm.invoke(mh, what);
                                    say("DIAG removed H messages " + what);
                                }
                            } catch (Throwable t) {
                                say("DIAG remove: " + t);
                            }
                        }
                        Field ef = findField(at.getClass(), "mTransactionExecutor");
                        if (ef == null) {
                            say("DIAG no mTransactionExecutor");
                            return;
                        }
                        ef.setAccessible(true);
                        Object ex = ef.get(at);
                        Class<?> txc = Class.forName(
                                "android.app.servertransaction.ClientTransaction");
                        Method em = ex.getClass().getMethod("execute", txc);
                        em.invoke(ex, tx);
                        say("DIAG direct execute ok n=" + activityCount(at));
                    } catch (InvocationTargetException e) {
                        say("DIAG execute threw " + e.getCause());
                        if (e.getCause() != null) {
                            e.getCause().printStackTrace();
                        }
                    } catch (Throwable t) {
                        say("DIAG failed " + t);
                        t.printStackTrace();
                    }
                }
            }, 1500);
        } catch (Throwable t) {
            say("diagnoseTransaction: " + t);
        }
    }

    /* Called instead of ActivityThread.main so a Java exception is printed
     * with a real stack trace, and so the process (bridge reader + display)
     * stays alive if the runtime main loop dies. */
    private static void selfTest(String cls, String name, Class<?>[] types,
                                 Object[] args) {
        try {
            Method m = Class.forName(cls).getDeclaredMethod(name, types);
            m.setAccessible(true);
            m.invoke(null, args);
            say("SELFTEST " + cls + "." + name + " ok");
        } catch (InvocationTargetException e) {
            say("SELFTEST " + cls + "." + name + " threw " + e.getCause());
            if (e.getCause() != null) {
                e.getCause().printStackTrace();
            }
        } catch (Throwable t) {
            say("SELFTEST " + cls + "." + name + " failed "
                    + t.getClass().getName() + " " + t);
        }
    }

    private static String resolveActivity(String pkg, String act) {
        if (act != null && act.length() > 0)
            return act;
        try {
            ActivityInfo ai = parseStagedActivityInfo(pkg, null);
            if (ai != null && ai.name != null && ai.name.length() > 0)
                return ai.name;
        } catch (Throwable t) {
            say("PLAYER resolveActivity: " + t);
        }
        return act;
    }

    /* Seed the ActivityThread state that handleBindApplication normally
     * creates, without booting system_server. */
    private static void preparePlayerBind(Object at, ApplicationInfo appInfo) {
        try {
            Class<?> dc = Class.forName("android.app.ActivityThread$AppBindData");
            Constructor<?> ctor = dc.getDeclaredConstructor();
            ctor.setAccessible(true);
            Object data = ctor.newInstance();
            setField(data, "processName", appInfo.processName != null
                    ? appInfo.processName : appInfo.packageName);
            setField(data, "appInfo", appInfo);
            Object cfg = Class.forName("android.content.res.Configuration")
                    .getDeclaredConstructor().newInstance();
            setField(data, "config", cfg);
            Object compat = Class.forName(
                    "android.content.res.CompatibilityInfo")
                    .getField("DEFAULT_COMPATIBILITY_INFO").get(null);
            setField(data, "compatInfo", compat);
            setField(data, "debugMode", Boolean.FALSE);
            setField(data, "enableBinderTracking", Boolean.FALSE);
            setField(data, "trackAllocation", Boolean.FALSE);
            setField(data, "restrictedBackupMode", Boolean.FALSE);
            setField(data, "persistent", Boolean.FALSE);
            setField(at, "mBoundApplication", data);
            setField(at, "mConfiguration", cfg);
            setField(at, "mCompatConfiguration", cfg);
            say("PLAYERBIND app=" + appInfo.packageName
                    + " cls=" + appInfo.className);
        } catch (Throwable t) {
            say("PLAYERBIND: " + t);
        }
    }

    /* Start the single-process app player.  There is no system_server and no
     * zygote: ActivityThread.main() attaches to the local fake AMBinder, and
     * the launch watcher drives the target Activity directly. */
    public static synchronized void startPlayer() {
        if (sPlayerStarted)
            return;
        sPlayerStarted = true;
        sPlayerMode = true;
        say("PLAYER start pid=" + Process.myPid());
        Thread t = new Thread(new Runnable() {
            @Override
            public void run() {
                try {
                    Object at = null;
                    for (int i = 0; i < 900; i++) {
                        at = currentActivityThread();
                        if (at != null && Looper.getMainLooper() != null)
                            break;
                        try {
                            Thread.sleep(100);
                        } catch (InterruptedException ignored) {
                        }
                    }
                    say("PLAYER thread at=" + at + " looper="
                            + Looper.getMainLooper());
                    if (at == null)
                        return;
                    Object instr = Class.forName("android.app.Instrumentation")
                            .getDeclaredConstructor().newInstance();
                    setField(instr, "mThread", at);
                    setField(at, "mInstrumentation", instr);
                    Object cfg = Class.forName(
                            "android.content.res.Configuration")
                            .getDeclaredConstructor().newInstance();
                    setField(at, "mConfiguration", cfg);
                    setField(at, "mCompatConfiguration", cfg);
                    Field pf = findField(at.getClass(), "mProfiler");
                    if (pf != null) {
                        pf.setAccessible(true);
                        if (pf.get(at) == null) {
                            Class<?> pcls = Class.forName(
                                    "android.app.ActivityThread$Profiler");
                            Constructor<?> pc = pcls.getDeclaredConstructor();
                            pc.setAccessible(true);
                            pf.set(at, pc.newInstance());
                        }
                    }
                    startInput();
                    startLaunchWatcher();
                    if ("1".equals(System.getenv("A11_TRACE_MAIN"))) {
                        Thread ts = new Thread(new Runnable() {
                            @Override
                            public void run() {
                                while (true) {
                                    try {
                                        Thread mt = Looper.getMainLooper()
                                                .getThread();
                                        StackTraceElement[] st =
                                                mt.getStackTrace();
                                        StringBuilder sb = new StringBuilder();
                                        int n = Math.min(st.length, 7);
                                        for (int i = 0; i < n; i++)
                                            sb.append(st[i].toString())
                                                    .append(" <- ");
                                        say("MAINTOP " + sb);
                                    } catch (Throwable ignored) {
                                    }
                                    try {
                                        Thread.sleep(250);
                                    } catch (InterruptedException ignored) {
                                    }
                                }
                            }
                        }, "a11-main-trace");
                        ts.setDaemon(true);
                        ts.start();
                    }
                    say("PLAYER ready");
                } catch (Throwable t) {
                    say("PLAYER start: " + t);
                    t.printStackTrace();
                }
            }
        }, "a11-player-start");
        t.setDaemon(true);
        t.start();
    }

    public static void runMain() {
        if (sPlayerMode) {
            say("PLAYER runMain direct");
            try {
                A11FakeKeyStore.install();
            } catch (Throwable t) {
                say("PLAYER keystore install threw " + t);
            }
            try {
                String md = System.getenv("A11_MANIFEST_DIR");
                if (md != null && md.length() > 0) {
                    String mid = System.getenv("A11_MANIFEST_ID");
                    say("MANIFEST TEST dir=" + md);
                    String mres = generateManifestForDir(md);
                    say("MANIFEST TEST result=" + mres);
                    if (mid != null && mid.length() > 0) {
                        writeTextFile(new File(
                                "/dev/shmem/a11_manifest_response"),
                                "id=" + mid + "\nresult=" + mres + "\n");
                    }
                    if ("1".equals(System.getenv("A11_MANIFEST_ONLY"))) {
                        say("MANIFEST ONLY exit");
                        System.exit(0);
                    }
                }
            } catch (Throwable t) {
                say("MANIFEST TEST threw " + t);
            }
            try {
                Class<?> at = Class.forName("android.app.ActivityThread");
                Method m = at.getMethod("main", String[].class);
                m.invoke(null, (Object) new String[0]);
                say("PLAYER MAIN returned");
            } catch (InvocationTargetException e) {
                say("PLAYER MAIN threw " + e.getCause());
                if (e.getCause() != null)
                    e.getCause().printStackTrace();
            } catch (Throwable t) {
                say("PLAYER MAIN failed " + t);
                t.printStackTrace();
            }
            while (true) {
                try {
                    Thread.sleep(60000);
                } catch (InterruptedException ignored) {
                }
            }
        }
        try {
            Class.forName("android.view.View");
            say("VIEW init ok pid=" + Process.myPid());
        } catch (Throwable t) {
            say("VIEW init threw " + t.getClass().getName() + " " + t);
            t.printStackTrace();
        }
        selfTest("android.os.Trace", "setAppTracingAllowed",
                new Class<?>[]{boolean.class}, new Object[]{Boolean.TRUE});
        selfTest("android.os.Binder", "enableTracing",
                new Class<?>[0], new Object[0]);
        selfTest("android.graphics.HardwareRenderer", "setDebuggingEnabled",
                new Class<?>[]{boolean.class}, new Object[]{Boolean.TRUE});
        selfTest("android.graphics.HardwareRenderer", "setPackageName",
                new Class<?>[]{String.class}, new Object[]{"a11.home"});
        try {
            Class.forName("android.content.pm.PackageManager");
            say("SELFTEST PackageManager init ok");
        } catch (Throwable t) {
            say("SELFTEST PackageManager init threw "
                    + t.getClass().getName() + " " + t);
            t.printStackTrace();
        }
        selfTest("android.app.ApplicationPackageManager", "configurationChanged",
                new Class<?>[0], new Object[0]);
        try {
            Class<?> at = Class.forName("android.app.ActivityThread");
            Method m = at.getMethod("main", String[].class);
            m.invoke(null, (Object) new String[0]);
            say("MAIN returned pid=" + Process.myPid());
        } catch (InvocationTargetException e) {
            Throwable c = e.getCause();
            String cn = c == null ? "null" : c.getClass().getName();
            say("MAINCRASH pid=" + Process.myPid() + " class=" + cn
                    + " obj=" + c);
            dumpTraceRing();
            if (c != null && (cn.endsWith("Exception")
                    || cn.endsWith("Error")
                    || cn.equals("java.lang.Throwable"))) {
                c.printStackTrace();
            }
        } catch (Throwable e) {
            say("MAINCRASH2 pid=" + Process.myPid() + " class="
                    + e.getClass().getName() + " " + e);
            e.printStackTrace();
        }
        while (true) {
            try {
                Thread.sleep(60000);
            } catch (InterruptedException ignored) {
            }
        }
    }

    public static void setUpApp() {
        try {
            Class<?> pc = Class.forName("android.os.Process");
            Method m = pc.getDeclaredMethod("setArgV0", String.class);
            m.setAccessible(true);
            m.invoke(null, "a11.home");
        } catch (Throwable t) {
            say("setUpApp: " + t);
        }
        /* The direct fork path does not run ActivityThread.bindApplication,
         * which normally creates mProfiler.  MessageQueue's Idler then
         * dereferences it on every idle pass and throws an NPE, producing a
         * WTF/dropbox loop after the first app launch. */
        try {
            Object at = currentActivityThread();
            if (at != null) {
                Field pf = findField(at.getClass(), "mProfiler");
                if (pf != null) {
                    pf.setAccessible(true);
                    if (pf.get(at) == null) {
                        Class<?> pcls = Class.forName(
                                "android.app.ActivityThread$Profiler");
                        java.lang.reflect.Constructor<?> ctor =
                                pcls.getDeclaredConstructor();
                        ctor.setAccessible(true);
                        pf.set(at, ctor.newInstance());
                        say("setUpApp: profiler initialized");
                    }
                }
            }
        } catch (Throwable t) {
            say("setUpApp profiler: " + t);
        }
        say("setUpApp done");
    }

    /* Minimal IActivityTaskManager for the app process.  The app's
     * ActivityThread calls willActivityBeVisible() (transaction 40) during
     * handleResumeActivity; without a local service that call falls through
     * to the unavailable binder driver and the main thread blocks. */
    private static final class PackageManagerBinder extends Binder {
        private android.content.pm.ApplicationInfo appInfo() {
            try {
                Object at = currentActivityThread();
                if (at == null) {
                    return null;
                }
                Field f = findField(at.getClass(), "mBoundApplication");
                if (f == null) {
                    return null;
                }
                f.setAccessible(true);
                Object data = f.get(at);
                if (data == null) {
                    return null;
                }
                Field af = findField(data.getClass(), "appInfo");
                if (af == null) {
                    return null;
                }
                af.setAccessible(true);
                return (android.content.pm.ApplicationInfo) af.get(data);
            } catch (Throwable t) {
                return null;
            }
        }

        @Override
        protected boolean onTransact(int code, Parcel data, Parcel reply, int flags) {
            try {
                if (code == 10) { /* getActivityInfo(ComponentName, flags, userId) */
                    data.readString(); /* interface token */
                    int afterToken = data.dataPosition();
                    android.content.ComponentName cn = null;
                    /* Newer AIDL writes a presence int before the
                     * ComponentName; some framework paths write it directly.
                     * Try both layouts instead of trusting one. */
                    try {
                        int present = data.readInt();
                        if (present != 0)
                            cn = android.content.ComponentName.CREATOR
                                    .createFromParcel(data);
                    } catch (Throwable ignored) {
                    }
                    if (cn == null || cn.getPackageName() == null) {
                        try {
                            data.setDataPosition(afterToken);
                            cn = android.content.ComponentName.CREATOR
                                    .createFromParcel(data);
                        } catch (Throwable ignored) {
                        }
                    }
                    if ((cn == null || cn.getPackageName() == null)
                            && sTargetPackage != null) {
                        cn = new ComponentName(sTargetPackage,
                                sTargetActivity == null ? "" : sTargetActivity);
                        say("PM fallback target " + cn);
                    }
                    ActivityInfo ai = cn == null || cn.getPackageName() == null
                            ? null : parseStagedActivityInfo(
                                    cn.getPackageName(), cn.getClassName());
                    if (ai == null && cn != null
                            && cn.getPackageName() != null
                            && cn.getClassName() != null) {
                        /* PackageParser can reject some modern APK manifests
                         * (SkyTube hits a null lastIndexOf).  ActivityThread
                         * only needs the activity/application identity and
                         * config flags, so synthesize it from the index. */
                        ai = new ActivityInfo();
                        ai.name = cn.getClassName();
                        ai.packageName = cn.getPackageName();
                        /* Do not ship ApplicationInfo through this binder:
                         * AppCompat only reads ActivityInfo flags, and the
                         * nested ApplicationInfo parcel is what crashes the
                         * native Parcel reader on this runtime. */
                        ai.applicationInfo = null;
                        ai.exported = true;
                        ai.enabled = true;
                        say("PM synthetic ActivityInfo " + ai.name);
                    }
                    if (reply != null) {
                        reply.writeNoException();
                        if (ai != null) {
                            reply.writeInt(1);
                            ai.writeToParcel(reply, 0);
                        } else {
                            reply.writeInt(0);
                        }
                    }
                    say("PM getActivityInfo " + cn + " -> " + (ai != null));
                    return true;
                }
                if (code == 3 || code == 9) { /* getPackageInfo / getApplicationInfo */
                    data.readString(); /* interface token */
                    String pkg = data.readString();
                    data.readInt();    /* flags */
                    data.readInt();    /* userId */
                    ActivityInfo parsed = parseStagedActivityInfo(pkg, null);
                    android.content.pm.ApplicationInfo ai =
                            parsed != null ? parsed.applicationInfo : null;
                    if (ai == null) {
                        ai = appInfo();
                    }
                    if (ai != null) {
                        if (reply != null) {
                            reply.writeNoException();
                            if (code == 3) {
                                android.content.pm.PackageInfo pi =
                                        new android.content.pm.PackageInfo();
                                pi.packageName = ai.packageName;
                                pi.applicationInfo = ai;
                                pi.versionName = "1.0";
                                pi.versionCode = 1;
                                reply.writeInt(1);
                                pi.writeToParcel(reply, 0);
                            } else {
                                reply.writeInt(1);
                                ai.writeToParcel(reply, 0);
                            }
                        }
                        say("PM " + (code == 3 ? "getPackageInfo" : "getApplicationInfo")
                                + " " + pkg + " -> " + ai.packageName);
                        return true;
                    }
                }
                if (reply != null) {
                    reply.writeNoException();
                    reply.writeInt(0);
                    reply.writeInt(0);
                    reply.writeInt(0);
                    reply.writeInt(0);
                }
                return true;
            } catch (Throwable t) {
                say("package transact " + code + ": " + t);
                return false;
            }
        }
    }

    private static final class ZeroBinder extends Binder {
        @Override
        protected boolean onTransact(int code, Parcel data, Parcel reply, int flags) {
            try {
                if (reply != null) {
                    reply.writeNoException();
                    reply.writeInt(0);
                    reply.writeInt(0);
                    reply.writeInt(0);
                    reply.writeInt(0);
                }
                return true;
            } catch (Throwable t) {
                say("zero transact " + code + ": " + t);
                return false;
            }
        }
    }

    /* ContextImpl.getSharedPreferences() refuses credential-protected
     * preferences while UserManager says user 0 is locked.  The direct-launch
     * child has no real UserManagerService, so answer the two unlock queries
     * used by that check. */
    private static final class UserManagerBinder extends Binder {
        @Override
        protected boolean onTransact(int code, Parcel data, Parcel reply,
                                     int flags) {
            try {
                if (reply == null)
                    return true;
                switch (code) {
                    case 60:  /* isUserUnlockingOrUnlocked */
                    case 68:  /* isUserUnlocked */
                    case 69:  /* isUserRunning */
                        reply.writeNoException();
                        reply.writeInt(1);
                        return true;
                    case 30:  /* getUserSerialNumber */
                    case 31:  /* getUserHandle */
                        reply.writeNoException();
                        reply.writeInt(0);
                        return true;
                    default:
                        reply.writeNoException();
                        reply.writeInt(0);
                        return true;
                }
            } catch (Throwable t) {
                say("user transact " + code + ": " + t);
                return false;
            }
        }
    }

    /* NotificationManager is a framework singleton.  There is no
     * NotificationManagerService binder in the direct-launch child, so the
     * first createNotificationChannels() call dies on a null IBinder.  Reply
     * with the small set of shapes the app/framework actually reads. */
    private static final class NotificationManagerBinder extends Binder {
        @Override
        protected boolean onTransact(int code, Parcel data, Parcel reply,
                                     int flags) {
            try {
                if (reply == null)
                    return true;
                switch (code) {
                    case 17:  /* areNotificationsEnabledForPackage */
                    case 18:  /* areNotificationsEnabled */
                    case 25:  /* shouldHideSilentStatusIcons */
                    case 28:  /* areBubblesAllowed */
                    case 54:  /* onlyHasDefaultChannel */
                        reply.writeNoException();
                        reply.writeInt(1);
                        return true;
                    case 19:  /* getPackageImportance */
                        reply.writeNoException();
                        reply.writeInt(3); /* IMPORTANCE_DEFAULT */
                        return true;
                    case 35:  /* getNotificationChannelGroupsForPackage */
                    case 46:  /* getNotificationChannels */
                    case 47:  /* getNotificationChannelsForPackage */
                    case 53:  /* getNotificationChannelGroups */
                    case 33:  /* getConversations */
                    case 34:  /* getConversationsForPackage */
                    case 62:  /* getActiveNotifications */
                    case 63:  /* getActiveNotificationsWithAttribution */
                        reply.writeNoException();
                        reply.writeInt(1); /* non-null ParceledListSlice */
                        reply.writeInt(0); /* empty list */
                        return true;
                    case 36:  /* getNotificationChannelGroupForPackage */
                    case 37:  /* getPopulatedNotificationChannelGroup... */
                    case 40:  /* getNotificationChannel */
                    case 41:  /* getConversationNotificationChannel */
                    case 43:  /* getNotificationChannelForPackage */
                    case 52:  /* getNotificationChannelGroup */
                        reply.writeNoException();
                        reply.writeInt(0); /* null Parcelable */
                        return true;
                    case 48:  /* getNumNotificationChannelsForPackage */
                    case 49:  /* getDeletedChannelCount */
                    case 50:  /* getBlockedChannelCount */
                    case 55:  /* getBlockedAppCount */
                    case 57:  /* getAppsBypassingDndCount */
                        reply.writeNoException();
                        reply.writeInt(0);
                        return true;
                    default:
                        /* create/delete/update channel and group, listener
                         * registration, enable/disable, toast, and the rest
                         * are void calls. */
                        reply.writeNoException();
                        return true;
                }
            } catch (Throwable t) {
                say("notification transact " + code + ": " + t);
                return false;
            }
        }
    }

    private static final class ActivityTaskBinder extends Binder {
        @Override
        protected boolean onTransact(int code, Parcel data, Parcel reply, int flags) {
            try {
                if (code == 40) {
                    if (reply != null) {
                        reply.writeNoException();
                        reply.writeInt(1);
                    }
                    return true;
                }
                if (reply != null) {
                    reply.writeNoException();
                }
                return true;
            } catch (Throwable t) {
                say("activity_task transact " + code + ": " + t);
                return false;
            }
        }
    }

    /* DisplayManagerGlobal.getInstance() resolves "display" through the
     * real ServiceManager and blocks in checkService before the app can even
     * finish handleBindApplication.  Return a local display for display 0. */
    private static final class DisplayManagerBinder extends Binder {
        @Override
        protected boolean onTransact(int code, Parcel data, Parcel reply, int flags) {
            try {
                if (code == 1) { /* getDisplayInfo */
                    Class<?> dic = Class.forName("android.view.DisplayInfo");
                    Object di = dic.newInstance();
                    setInt(dic, di, "displayId", 0);
                    setInt(dic, di, "logicalWidth", FRAME_W);
                    setInt(dic, di, "logicalHeight", FRAME_H);
                    setInt(dic, di, "appWidth", FRAME_W);
                    setInt(dic, di, "appHeight", FRAME_H);
                    setInt(dic, di, "logicalDensityDpi", 320);
                    setInt(dic, di, "physicalXDpi", 320);
                    setInt(dic, di, "physicalYDpi", 320);
                    setInt(dic, di, "smallestNominalAppWidth", FRAME_W);
                    setInt(dic, di, "smallestNominalAppHeight", FRAME_H);
                    setInt(dic, di, "largestNominalAppWidth", FRAME_W);
                    setInt(dic, di, "largestNominalAppHeight", FRAME_H);
                    setInt(dic, di, "rotation", 0);
                    try {
                        Field nf = findField(dic, "name");
                        if (nf != null) {
                            nf.setAccessible(true);
                            nf.set(di, "QNX");
                        }
                    } catch (Throwable ignored) {
                    }
                    Method wp = dic.getMethod("writeToParcel", Parcel.class, int.class);
                    if (reply != null) {
                        reply.writeNoException();
                        reply.writeInt(1); /* typed DisplayInfo follows */
                        wp.invoke(di, reply, 0);
                    }
                    return true;
                }
                if (code == 2) { /* getDisplayIds */
                    if (reply != null) {
                        reply.writeNoException();
                        reply.writeIntArray(new int[]{0});
                    }
                    return true;
                }
                if (reply != null) {
                    reply.writeNoException();
                }
                return true;
            } catch (Throwable t) {
                say("display transact " + code + ": " + t);
                return false;
            }
        }
    }

    private static void installUncaughtHandler() {
        try {
            final Thread.UncaughtExceptionHandler prev =
                    Thread.getDefaultUncaughtExceptionHandler();
            Thread.setDefaultUncaughtExceptionHandler(
                    new Thread.UncaughtExceptionHandler() {
                        @Override
                        public void uncaughtException(Thread t, Throwable e) {
                            say("A11UNCAUGHT pid=" + Process.myPid()
                                    + " thread=" + t.getName() + " " + e);
                            e.printStackTrace();
                            if (prev != null) {
                                prev.uncaughtException(t, e);
                            }
                        }
                    });
        } catch (Throwable t) {
            say("uncaught handler: " + t);
        }
    }

    public static synchronized void installApp() {
        if (sAppInstalled) return;
        sAppInstalled = true;
        sPlayerMode = "1".equals(System.getenv("A11_PLAYER"));
        say("INSTALLAPP player=" + sPlayerMode);
        installUncaughtHandler();
        /* The app child inherits the zygote/system_server ServiceManager
         * singleton and cache across fork().  That singleton is a real
         * BinderProxy into the emulated /dev/binder, and every getService()
         * miss blocks forever in checkService (AccessibilityManager does this
         * from TextView.<init>).  Drop both so getService() goes through
         * BinderInternal.getContextObject() -> FakeServiceManager and unknown
         * names simply return null. */
        try {
            Class<?> sm0 = Class.forName("android.os.ServiceManager");
            Field c0 = sm0.getDeclaredField("sCache");
            c0.setAccessible(true);
            Object co0 = c0.get(null);
            if (co0 instanceof Map) {
                ((Map) co0).clear();
            }
            Field ss0 = sm0.getDeclaredField("sServiceManager");
            ss0.setAccessible(true);
            ss0.set(null, null);
            Class<?> fs0 = Class.forName("FakeServiceManager");
            Field f0 = fs0.getDeclaredField("sServices");
            f0.setAccessible(true);
            Object so0 = f0.get(null);
            if (so0 instanceof Map) {
                ((Map) so0).clear();
            }
            say("cleared ServiceManager proxy+cache");
        } catch (Throwable t) {
            say("ServiceManager reset: " + t);
        }
        /* ActivityThread caches IPackageManager/IPermissionManager statics
         * across fork.  If they are left pointing at the unavailable real
         * binder, AppCompatDelegate.getActivityInfo() still throws
         * NameNotFoundException even though FakeServiceManager has our
         * PackageManagerBinder. */
        try {
            Class<?> atc = Class.forName("android.app.ActivityThread");
            Field sp = findField(atc, "sPackageManager");
            if (sp != null) {
                sp.setAccessible(true);
                sp.set(null, null);
            }
            Field sx = findField(atc, "sPermissionManager");
            if (sx != null) {
                sx.setAccessible(true);
                sx.set(null, null);
            }
            say("cleared ActivityThread package/permission manager caches");
        } catch (Throwable t) {
            say("ActivityThread PM reset: " + t);
        }
        try {
            FakeServiceManager.get();
            try {
                Method gco = Class.forName(
                        "com.android.internal.os.BinderInternal")
                        .getDeclaredMethod("getContextObject");
                gco.setAccessible(true);
                Object ctx = gco.invoke(null);
                say("CTX " + (ctx == null ? "null"
                        : ctx.getClass().getName()));
            } catch (Throwable t) {
                say("CTX: " + t);
            }
            /* Do not rely on BinderInternal's native override still being
             * installed in this child; point ServiceManager at the local
             * IServiceManager stub directly. */
            Class<?> fsx = Class.forName("FakeServiceManager");
            Field six = fsx.getDeclaredField("sInstance");
            six.setAccessible(true);
            Object instx = six.get(null);
            Class<?> smx = Class.forName("android.os.ServiceManager");
            Field ssx = smx.getDeclaredField("sServiceManager");
            ssx.setAccessible(true);
            ssx.set(null, instx);
            say("ServiceManager iface=" + (instx == null ? "null"
                    : instx.getClass().getName()));
            IBinder b = activityBinder();
            Class<?> fs = Class.forName("FakeServiceManager");
            Field f = fs.getDeclaredField("sServices");
            f.setAccessible(true);
            Object o = f.get(null);
            if (o instanceof Map) {
                ((Map) o).put("activity", b);
            }
            Class<?> sm = Class.forName("android.os.ServiceManager");
            Field c = sm.getDeclaredField("sCache");
            c.setAccessible(true);
            Object co = c.get(null);
            if (co instanceof Map) {
                ((Map) co).put("activity", b);
            }
            IBinder at = new ActivityTaskBinder();
            if (o instanceof Map) {
                ((Map) o).put("activity_task", at);
            }
            if (co instanceof Map) {
                ((Map) co).put("activity_task", at);
            }
            IBinder dm = new DisplayManagerBinder();
            if (o instanceof Map) {
                ((Map) o).put("display", dm);
            }
            if (co instanceof Map) {
                ((Map) co).put("display", dm);
            }
            IBinder nm = new NotificationManagerBinder();
            if (o instanceof Map) {
                ((Map) o).put("notification", nm);
            }
            if (co instanceof Map) {
                ((Map) co).put("notification", nm);
            }
            IBinder um = new UserManagerBinder();
            if (o instanceof Map) {
                ((Map) o).put("user", um);
            }
            if (co instanceof Map) {
                ((Map) co).put("user", um);
            }
            IBinder zero = new ZeroBinder();
            String[] zeros = {"network_management", "mount", "connectivity",
                    "permissionmgr", "platform_compat", "window", "permission",
                    "statusbar", "input", "appops", "trust", "fingerprint"};
            for (int i = 0; i < zeros.length; i++) {
                if (o instanceof Map) {
                    ((Map) o).put(zeros[i], zero);
                }
                if (co instanceof Map) {
                    ((Map) co).put(zeros[i], zero);
                }
            }
            IBinder pm = new PackageManagerBinder();
            sPackageBinder = pm;
            if (o instanceof Map) {
                ((Map) o).put("package", pm);
            }
            if (co instanceof Map) {
                ((Map) co).put("package", pm);
            }
            try {
                Class<?> dmg = Class.forName(
                        "android.hardware.display.DisplayManagerGlobal");
                Field sf = dmg.getDeclaredField("sInstance");
                sf.setAccessible(true);
                sf.set(null, null);
                say("cleared DisplayManagerGlobal singleton");
            } catch (Throwable t) {
                say("display singleton: " + t);
            }
            try {
                Class<?> atc = Class.forName("android.app.ActivityTaskManager");
                Field sf = atc.getDeclaredField("IActivityTaskManagerSingleton");
                sf.setAccessible(true);
                Object singleton = sf.get(null);
                Class<?> sc = Class.forName("android.util.Singleton");
                Field mf = sc.getDeclaredField("mInstance");
                mf.setAccessible(true);
                mf.set(singleton, null);
                say("cleared ActivityTaskManager singleton");
            } catch (Throwable t) {
                say("activity_task singleton: " + t);
            }
            /* ActivityManager.getService() caches its IActivityManager in a
             * Singleton.  The app child may have populated that cache with the
             * DeferredBinder before we installed the bridge, so clear it. */
            try {
                Class<?> amc = Class.forName("android.app.ActivityManager");
                Field sf = amc.getDeclaredField("IActivityManagerSingleton");
                sf.setAccessible(true);
                Object singleton = sf.get(null);
                Class<?> sc = Class.forName("android.util.Singleton");
                Field mf = sc.getDeclaredField("mInstance");
                mf.setAccessible(true);
                mf.set(singleton, null);
                say("cleared ActivityManager singleton");
            } catch (Throwable t) {
                say("singleton: " + t);
            }
            try {
                Class<?> nms = Class.forName("android.app.NotificationManager");
                Field sf = findField(nms, "sService");
                if (sf != null) {
                    sf.setAccessible(true);
                    sf.set(null, null);
                    say("cleared NotificationManager service");
                }
            } catch (Throwable t) {
                say("notification singleton: " + t);
            }
            Thread mainDump = new Thread(new Runnable() {
                @Override
                public void run() {
                    for (int i = 0; i < 300; i++) {
                        if (Looper.getMainLooper() != null) {
                            break;
                        }
                        try {
                            Thread.sleep(100);
                        } catch (InterruptedException ignored) {
                        }
                    }
                    try {
                        Thread.sleep(2000);
                    } catch (InterruptedException ignored) {
                    }
                    try {
                        java.util.Map<Thread, StackTraceElement[]> all =
                                Thread.getAllStackTraces();
                        for (java.util.Map.Entry<Thread, StackTraceElement[]> e
                                : all.entrySet()) {
                            if (!"main".equals(e.getKey().getName()))
                                continue;
                            Thread mt = e.getKey();
                            say("A11MAIN pid=" + Process.myPid()
                                    + " state=" + mt.getState()
                                    + " looper=" + Looper.getMainLooper());
                            StackTraceElement[] st = e.getValue();
                            for (int i = 0; i < st.length; i++) {
                                say("A11MAIN   at " + st[i]);
                            }
                        }
                    } catch (Throwable t) {
                        say("A11MAIN dump: " + t);
                    }
                }
            }, "a11maindump");
            mainDump.setDaemon(true);
            mainDump.start();
            Thread dump = new Thread(new Runnable() {
                @Override
                public void run() {
                    try {
                        Thread.sleep(25000);
                    } catch (InterruptedException ignored) {
                    }
                    Map<Thread, StackTraceElement[]> all = Thread.getAllStackTraces();
                    for (Map.Entry<Thread, StackTraceElement[]> e : all.entrySet()) {
                        say("A11THREAD pid=" + Process.myPid() + " "
                                + e.getKey().getName()
                                + " state=" + e.getKey().getState());
                        StackTraceElement[] st = e.getValue();
                        for (int i = 0; i < st.length; i++) {
                            say("A11THREAD   at " + st[i]);
                        }
                    }
                }
            }, "a11bridge-dump");
            dump.setDaemon(true);
            /* Debug-only full thread dump; enumerating every thread in this
             * ART/QNX mix has crashed the child and burns CPU while the app is
             * launching.  Keep it disabled for Gate 2/3. */
            /* dump.start(); */
            try {
                Class<?> sg = Class.forName("android.provider.Settings$Global");
                Field nvc = findField(sg, "sNameValueCache");
                if (nvc != null) {
                    nvc.setAccessible(true);
                    Object cache = nvc.get(null);
                    Field mv = cache == null ? null : findField(cache.getClass(), "mValues");
                    if (mv != null) {
                        mv.setAccessible(true);
                        Object m = mv.get(cache);
                        if (m instanceof java.util.Map) {
                            ((java.util.Map) m).put("render_shadows_in_compositor", "1");
                            ((java.util.Map) m).put("force_resizable_activities", "0");
                            say("SETTINGS cache primed");
                        }
                    }
                }
            } catch (Throwable t) {
                say("SETTINGS prime: " + t);
            }
            /* Settings$NameValueCache normally queries the "settings"
             * ContentProvider.  There is no provider process in the player,
             * and the fabricated ContentProviderHolder path leaves the
             * provider null.  Install an in-process IContentProvider proxy
             * that returns an empty Bundle for every call, so Settings and
             * DeviceConfig see empty/default values instead of throwing. */
            try {
                Class<?> ipc = Class.forName("android.content.IContentProvider");
                Object provider = Proxy.newProxyInstance(
                        ipc.getClassLoader(), new Class<?>[] { ipc },
                        new InvocationHandler() {
                            @Override
                            public Object invoke(Object proxy, Method method,
                                                 Object[] args) {
                                if ("call".equals(method.getName())) {
                                    Bundle b = new Bundle();
                                    b.putSerializable("value",
                                            new HashMap<String, String>());
                                    return b;
                                }
                                Class<?> rt = method.getReturnType();
                                if (rt == boolean.class)
                                    return Boolean.FALSE;
                                if (rt == int.class)
                                    return Integer.valueOf(0);
                                if (rt == long.class)
                                    return Long.valueOf(0);
                                return null;
                            }
                        });
                String[] snames = {
                    "android.provider.Settings$Global",
                    "android.provider.Settings$System",
                    "android.provider.Settings$Secure",
                    "android.provider.Settings$Config"
                };
                int sn = 0;
                for (int si = 0; si < snames.length; si++) {
                    try {
                        Class<?> sc = Class.forName(snames[si]);
                        Field[] sfs = sc.getDeclaredFields();
                        for (int sj = 0; sj < sfs.length; sj++) {
                            Field sf = sfs[sj];
                            if (!java.lang.reflect.Modifier.isStatic(
                                    sf.getModifiers()))
                                continue;
                            sf.setAccessible(true);
                            Object nvc = sf.get(null);
                            if (nvc == null ||
                                !nvc.getClass().getName().equals(
                                    "android.provider.Settings$NameValueCache"))
                                continue;
                            Field ph = findField(nvc.getClass(),
                                    "mProviderHolder");
                            if (ph == null)
                                continue;
                            ph.setAccessible(true);
                            Object holder = ph.get(nvc);
                            if (holder == null)
                                continue;
                            Field cp = findField(holder.getClass(),
                                    "mContentProvider");
                            if (cp == null)
                                continue;
                            cp.setAccessible(true);
                            cp.set(holder, provider);
                            sn++;
                        }
                    } catch (Throwable ignored) {
                    }
                }
                say("SETTINGS provider proxy n=" + sn);
            } catch (Throwable t) {
                say("SETTINGS provider proxy: " + t);
            }
            try {
                Field rf = findField(Class.forName("android.view.ThreadedRenderer"),
                        "sRendererDisabled");
                if (rf != null) {
                    rf.setAccessible(true);
                    rf.setBoolean(null, true);
                    say("DISPLAY ThreadedRenderer disabled");
                }
            } catch (Throwable t) {
                say("DISPLAY renderer: " + t);
            }
            /* The display thread is started from setHomeView(), not here.
             * Starting it in every app child made each child create its own
             * screen window and sender; only the home child has a view to
             * display, and extra clients monopolised a11dispd. */
            if ("1".equals(System.getenv("A11_MAIN_SAMPLER"))) {
                try {
                    startMainSampler();
                } catch (Throwable t) {
                    say("startMainSampler: " + t);
                }
            }
            say("app installed");
        } catch (Throwable t) {
            say("installApp: " + t);
            t.printStackTrace();
        }
    }
}
