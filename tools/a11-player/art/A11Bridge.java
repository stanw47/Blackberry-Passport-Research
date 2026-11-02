import android.os.Bundle;
import android.os.IBinder;
import android.os.IInterface;
import android.os.Parcel;
import android.os.Parcelable;
import android.os.Process;
import android.os.RemoteException;

import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.FileDescriptor;
import java.io.IOException;
import java.lang.reflect.Field;
import java.lang.reflect.InvocationHandler;
import java.lang.reflect.InvocationTargetException;
import java.lang.reflect.Method;
import java.lang.reflect.Proxy;
import java.net.InetAddress;
import java.net.ServerSocket;
import java.net.Socket;
import java.util.ArrayList;
import java.util.HashMap;
import java.util.List;
import java.util.Map;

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
        if (a instanceof Parcelable || a instanceof String || a instanceof Number
                || a instanceof Boolean || a instanceof List
                || a instanceof Object[] || a instanceof Bundle) {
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

    public static synchronized void startServer() {
        if (sServerStarted) return;
        sServerStarted = true;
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
    }

    /* Called by the native server reader after it parses "ATTACH <pid>". */
    public static void handleAttach(int pid) {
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
                return;
            }
            Class<?> c = iat();
            if (c == null) {
                return;
            }
            Object thread = Proxy.newProxyInstance(CL, new Class<?>[]{c},
                    new Handler(new NativeSink()));
            Method m = findMethod(am.getClass(), "attachApplicationLocked", 4);
            if (m == null) {
                say("no attachApplicationLocked");
                return;
            }
            m.setAccessible(true);
            for (int attempt = 0; attempt < 60; attempt++) {
                try {
                    Object r = m.invoke(am, thread, pid, 1000, 0L);
                    say("attach pid=" + pid + " -> " + r);
                    return;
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

    private static final class AMBinder implements IBinder {
        @Override
        public boolean transact(int code, Parcel data, Parcel reply, int flags)
                throws RemoteException {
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
            Method m = findIatMethod(name, n);
            if (m == null) {
                say("no method " + name + "/" + n);
                return;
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
        } catch (InvocationTargetException e) {
            say("app call threw " + e.getCause());
            e.getCause().printStackTrace();
        } catch (Throwable t) {
            say("deliverFrame: " + t);
            t.printStackTrace();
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
        say("setUpApp done");
    }

    public static synchronized void installApp() {
        if (sAppInstalled) return;
        sAppInstalled = true;
        try {
            FakeServiceManager.get();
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
            say("app installed");
        } catch (Throwable t) {
            say("installApp: " + t);
            t.printStackTrace();
        }
    }
}
