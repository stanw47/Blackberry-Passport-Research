import android.os.Binder;
import android.os.IBinder;
import android.os.Parcel;
import android.os.RemoteException;

/**
 * Placeholder registered for a core service before the real implementation
 * publishes itself.  Early ServiceManager.getService() callers (notably
 * ActivityManager.getService(), which caches its result in a Singleton) get
 * this binder; transactions are forwarded to the real service once it is
 * registered, and otherwise answered with a zero-filled reply.
 */
public class DeferredBinder extends Binder {
    private final String mName;

    public DeferredBinder(String name) {
        mName = name;
    }

    @Override
    protected boolean onTransact(int code, Parcel data, Parcel reply, int flags)
            throws RemoteException {
        IBinder real = FakeServiceManager.peek(mName);
        if (real != null && real != this)
            return real.transact(code, data, reply, flags);
        if (reply != null)
            reply.writeInt(0);
        return true;
    }
}