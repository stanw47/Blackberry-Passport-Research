import android.os.Binder;
import android.os.Parcel;
import android.os.RemoteException;

/**
 * Fake "installd" binder for bring-up.  SystemServer only needs a non-null
 * IInstalld to finish Installer.connect(); every transaction gets a
 * zero-filled reply, which AIDL reads as: exception code 0 (no exception)
 * followed by zero/null/empty return values.
 *
 * The first int *must* be the AIDL exception header.  Writing a byte array
 * first made the array length (512) look like an exception code.
 */
public class FakeInstalldBinder extends Binder {
    @Override
    protected boolean onTransact(int code, Parcel data, Parcel reply, int flags)
            throws RemoteException {
        if (reply != null) {
            for (int i = 0; i < 64; i++)
                reply.writeInt(0);
        }
        return true;
    }
}
