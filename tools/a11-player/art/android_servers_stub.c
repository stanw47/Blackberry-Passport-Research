/* Stub libandroid_servers.so.
 *
 * ART only requires the library to load and report a JNI version.  The real
 * com_android_server_* natives are registered here, from JNI_OnLoad, because
 * JNI_OnLoad runs with the system server's PathClassLoader: classes in
 * services.jar (com.android.server.SystemServer, ...) are invisible to the
 * boot class loader the zygote probe runs in.
 */

typedef struct {
    const char *name;
    const char *signature;
    void *fnPtr;
} JNINativeMethod;

static void noop_void(void)
{
}

static int register_one(void *env, const char *cls_name,
                        const char *name, const char *sig, void *fn)
{
    void **t = *(void ***)env;
    void *(*FindClass)(void *, const char *) =
        (void *(*)(void *, const char *))t[6];
    int (*RegisterNatives)(void *, void *, const void *, int) =
        (int (*)(void *, void *, const void *, int))t[215];
    JNINativeMethod m;
    void *cls = FindClass(env, cls_name);
    if (!cls)
        return -1;
    m.name = name;
    m.signature = sig;
    m.fnPtr = fn;
    return RegisterNatives(env, cls, &m, 1);
}

int JNI_OnLoad(void *vm, void *reserved)
{
    void ***vt = *(void ****)vm;
    int (*GetEnv)(void *, void **, int) =
        (int (*)(void *, void **, int))vt[6];
    void *env = 0;
    (void)reserved;
    if (!GetEnv || GetEnv(vm, &env, 0x00010006) != 0 || !env)
        return 0x00010006;
    register_one(env, "com/android/server/SystemServer",
                 "initZygoteChildHeapProfiling", "()V",
                 (void *)noop_void);
    return 0x00010006;   /* JNI_VERSION_1_6 */
}
