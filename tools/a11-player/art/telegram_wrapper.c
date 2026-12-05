/* telegram_wrapper.c - app-native loader shim.
 *
 * Installed as libtmessages.49.so in the Telegram native-library directory.
 * The real Telegram library is a DT_NEEDED dependency named
 * libtmessages_r.so, so the app's own native loader maps it in the app
 * namespace.  This wrapper forwards JNI_OnLoad to the real library; the
 * call therefore runs with the app class loader's context.
 */
#include <dlfcn.h>

extern int write(int, const void *, unsigned long);
extern int snprintf(char *, unsigned long, const char *, ...);

static unsigned long strlen_local(const char *s)
{
    unsigned long n = 0;
    while (s && s[n])
        n++;
    return n;
}

static void logmsg(const char *s)
{
    if (s)
        write(2, s, strlen_local(s));
}

static int tmwrap_call_real(void *vm)
{
    void *sym;
    int (*onload)(void *, void *);
    int rc;
    char b[256];
    int n;

    sym = dlsym(RTLD_NEXT, "JNI_OnLoad");
    if (!sym)
        sym = dlsym(RTLD_DEFAULT, "JNI_OnLoad");
    if (!sym) {
        void *h = dlopen("libtmessages_r.so", RTLD_NOW | RTLD_GLOBAL);
        if (h)
            sym = dlsym(h, "JNI_OnLoad");
    }
    if (!sym) {
        logmsg("TMWRAP real JNI_OnLoad missing\n");
        return -1;
    }
    onload = (int (*)(void *, void *))sym;
    logmsg("TMWRAP calling real JNI_OnLoad\n");
    rc = onload(vm, 0);
    n = snprintf(b, sizeof(b), "TMWRAP real JNI_OnLoad rc=%d\n", rc);
    if (n > 0)
        write(2, b, (unsigned long)n);
    return rc;
}

/* The A11 native loader maps the library but does not always invoke
 * JNI_OnLoad.  Run it from the library constructor; the constructor executes
 * while the app class loader is the loader for this library. */
static void tmwrap_ctor(void) __attribute__((constructor));
static void tmwrap_ctor(void)
{
    void *hl;
    int (*getvms)(void **, int, int *);
    void *vm = 0;
    int n = 0;

    logmsg("TMWRAP ctor\n");
    hl = dlopen("libart.so", RTLD_NOW | RTLD_GLOBAL);
    getvms = hl ? (int (*)(void **, int, int *))dlsym(hl,
            "JNI_GetCreatedJavaVMs") : 0;
    if (!getvms) {
        logmsg("TMWRAP ctor no JNI_GetCreatedJavaVMs\n");
        return;
    }
    getvms(&vm, 1, &n);
    if (n <= 0 || !vm) {
        logmsg("TMWRAP ctor no VM\n");
        return;
    }
    tmwrap_call_real(vm);
}

int JNI_OnLoad(void *vm, void *reserved)
{
    (void)reserved;
    logmsg("TMWRAP JNI_OnLoad begin\n");
    return tmwrap_call_real(vm);
}
