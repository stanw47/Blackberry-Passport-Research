package a11;

public class JniHelper {
    /* Registered from A11Bridge with RegisterNatives.  Its class loader is a
     * DexClassLoader whose parent is the target app's class loader, so JNI
     * FindClass inside JNI_OnLoad can see the app's classes. */
    public static native int run(String path);
    public static native int runHandle(long handle);

    /* Load through this class loader so JNI_OnLoad's FindClass sees the app
     * classes through the parent DexClassLoader. */
    public static void loadPath(String path) {
        System.load(path);
    }

    public static void load(String name) {
        System.loadLibrary(name);
    }
}
