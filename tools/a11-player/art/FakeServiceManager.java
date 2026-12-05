import android.os.IBinder;
import android.os.IServiceManager;
import android.os.IServiceCallback;
import android.os.IClientCallback;

import java.util.HashMap;

/**
 * In-process IServiceManager used while the binder driver is unavailable.
 * system_server's services are all local Binder objects, so a local registry
 * is sufficient for bootstrapping.
 */
public class FakeServiceManager {
    private static final HashMap<String, IBinder> sServices = new HashMap<>();
    private static IServiceManager sInstance;

    static IBinder peek(String name) {
        synchronized (sServices) {
            return sServices.get(name);
        }
    }

    public static synchronized IBinder get() {
        if (sInstance == null) {
            sInstance = new IServiceManager.Stub() {
                @Override
                public IBinder getService(String name) {
                    IBinder b;
                    synchronized (sServices) {
                        b = sServices.get(name);
                    }
                    if ("permissionmgr".equals(name) || "installd".equals(name)
                            || "activity".equals(name) || "package".equals(name)) {
                        System.err.println("FAKESM get " + name + " -> " + (b != null));
                    }
                    return b;
                }

                @Override
                public IBinder checkService(String name) {
                    IBinder b;
                    synchronized (sServices) {
                        b = sServices.get(name);
                    }
                    if ("permissionmgr".equals(name)) {
                        System.err.println("FAKESM check " + name + " -> " + (b != null));
                    }
                    return b;
                }

                @Override
                public void addService(String name, IBinder service,
                                       boolean allowIsolated, int dumpPriority) {
                    if ("permissionmgr".equals(name) || "activity".equals(name)
                            || "package".equals(name)) {
                        System.err.println("FAKESM add " + name + " " + service);
                    }
                    synchronized (sServices) {
                        sServices.put(name, service);
                    }
                }

                @Override
                public String[] listServices(int dumpPriority) {
                    synchronized (sServices) {
                        return sServices.keySet().toArray(new String[0]);
                    }
                }

                @Override
                public void registerForNotifications(String name, IServiceCallback cb) {
                }

                @Override
                public void unregisterForNotifications(String name, IServiceCallback cb) {
                }

                @Override
                public boolean isDeclared(String name) {
                    synchronized (sServices) {
                        return sServices.containsKey(name);
                    }
                }

                @Override
                public void registerClientCallback(String name, IBinder service,
                                                   IClientCallback cb) {
                }

                @Override
                public void tryUnregisterService(String name, IBinder service) {
                }
            };
            try {
                sInstance.addService("installd", new FakeInstalldBinder(),
                                     false, 0);
                sInstance.addService("activity", new DeferredBinder("activity"),
                                     false, 0);
                sInstance.addService("package", new DeferredBinder("package"),
                                     false, 0);
                // NetdService.getInstance() is ServiceManager.getService("netd")
                // + INetd.Stub.asInterface().  Registering a fake binder makes
                // NetworkManagementService's connectNativeNetdService() and
                // ConnectivityService's NetdService.getInstance() return
                // immediately instead of blocking forever, and the zero-reply
                // INetd keeps mNetdService.firewall*/quota calls from NPE'ing.
                // dnsresolver is required by ConnectivityService's
                // Objects.requireNonNull(dnsresolver).
                sInstance.addService("netd", new FakeInstalldBinder(), false, 0);
                sInstance.addService("dnsresolver", new FakeInstalldBinder(),
                                     false, 0);
                // AppCompat's SearchAutoComplete constructs an EditText,
                // which asks for the input_method service.  A zero-reply
                // binder lets the widget inflate without a real IME.
                sInstance.addService("input_method", new FakeInstalldBinder(),
                                     false, 0);
                // Do not publish fake vold/storaged/iorapd/camera binders:
                // zero-reply stubs made StorageManagerService block after
                // WindowManagerService during boot.  Their absence only causes
                // retry log lines, which are harmless during bring-up.
            } catch (android.os.RemoteException e) {
                // local stub; cannot happen
            }
        }
        return sInstance.asBinder();
    }
}
