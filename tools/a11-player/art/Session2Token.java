package android.media;

import android.os.Parcel;
import android.os.Parcelable;

/**
 * Minimal boot-classpath android.media.Session2Token shim.
 *
 * The staged framework.jar is a reduced build that does not define
 * android.media.Session2Token, but framework.jar's
 * android.media.session.ISessionManager$Stub and services.jar's
 * MediaSessionService$SessionManagerImpl (which extends that Stub) both use
 * it in override signatures.  Without the class, loading MediaSessionService
 * throws LinkageError/NoClassDefFoundError and system_server dies at
 * StartMediaSessionService.
 *
 * Only the members referenced from the boot path are implemented; session2
 * creation is not exercised without media apps.
 */
public final class Session2Token implements Parcelable {
    private final int mType;
    private final int mUid;
    private final String mPackageName;
    private final String mServiceName;
    private final String mSessionId;

    public Session2Token(Parcel p) {
        mType = 0;
        mUid = -1;
        mPackageName = null;
        mServiceName = null;
        mSessionId = null;
    }

    public Session2Token(int type, int uid, String packageName,
                         String serviceName, String sessionId) {
        mType = type;
        mUid = uid;
        mPackageName = packageName;
        mServiceName = serviceName;
        mSessionId = sessionId;
    }

    public int getType() {
        return mType;
    }

    public int getUid() {
        return mUid;
    }

    public String getPackageName() {
        return mPackageName;
    }

    public String getServiceName() {
        return mServiceName;
    }

    public String getSessionId() {
        return mSessionId;
    }

    @Override
    public int describeContents() {
        return 0;
    }

    @Override
    public void writeToParcel(Parcel dest, int flags) {
        dest.writeInt(mType);
        dest.writeInt(mUid);
        dest.writeString(mPackageName);
        dest.writeString(mServiceName);
        dest.writeString(mSessionId);
    }

    @Override
    public String toString() {
        return "Session2Token {type=" + mType + ", uid=" + mUid
                + ", packageName=" + mPackageName + ", sessionId=" + mSessionId + "}";
    }

    public static final Parcelable.Creator<Session2Token> CREATOR =
            new Parcelable.Creator<Session2Token>() {
                @Override
                public Session2Token createFromParcel(Parcel source) {
                    return new Session2Token(source);
                }

                @Override
                public Session2Token[] newArray(int size) {
                    return new Session2Token[size];
                }
            };
}
