/* a11artprobe.c ??? the ART/zygote gate probe.
 *
 * First milestone: load the real Android 11 libart.so on QNX through the WS1
 * bionic shim and call into its JNI entry points.  `getdef` only asks ART to
 * fill a JavaVMInitArgs (proves code execution); `create` calls
 * JNI_CreateJavaVM for the real runtime gate.
 */
#include <dlfcn.h>
#include <unistd.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <fcntl.h>
#include <signal.h>
#include <stdint.h>
#include <sys/mman.h>
#include <sys/time.h>
#include <time.h>
#include <stdarg.h>
#include <ucontext.h>
#include <sys/socket.h>
#include <sys/select.h>
#include <sys/un.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <poll.h>
#include <screen/screen.h>
#include <sys/resource.h>
#include <sys/neutrino.h>
#include <errno.h>
#include <pthread.h>
#include "jni_extra.h"
#include "scjni_patch.h"

/* Runtime root resolution.  Read-only runtime files live under A11_HOME
 * (native/system/a11 in the installed container); sockets and handoff files
 * live under A11_RUN (ANDROID_DATA in the container). */
static const char *a11_home(void)
{
    const char *h = getenv("A11_HOME");
    return (h && *h) ? h : "/accounts/devuser/a11art";
}

static const char *a11_run(void)
{
    const char *r = getenv("A11_RUN");
    if (r && *r)
        return r;
    r = getenv("ANDROID_DATA");
    return (r && *r) ? r : a11_home();
}

static const char *a11_join(const char *base, const char *rel)
{
    static char bufs[8][512];
    static unsigned slot;
    char *b = bufs[slot++ & 7u];
    snprintf(b, sizeof(bufs[0]), "%s/%s", base, rel);
    return b;
}

#define A11_HOME_PATH(rel) a11_join(a11_home(), rel)
#define A11_RUN_PATH(rel) a11_join(a11_run(), rel)

/* ---- Bionic pthread ABI interposition ---------------------------------
 * The WS1 shim exports Bionic-ABI pthread functions, but QNX's global
 * symbol scope (ldqnx.so.2 / libc.so.3) precedes the shim, so late-loaded
 * app libraries (libtmessages, etc.) bind pthread_mutex_lock@LIBC to QNX's
 * 8-byte mutex implementation.  A Bionic pthread_mutex_t is a 4-byte word;
 * QNX's lock then interprets adjacent bytes as an owner and blocks forever.
 *
 * Export the Bionic entry points from this executable (first in the global
 * scope) and dispatch by object format:
 *   first word 0/1/2 -> Bionic futex mutex, use the shim's glue
 *   anything else    -> QNX mutex, use the real QNX implementation
 * The APK and its libraries are not modified. */
typedef int (*a11_mutex_fn)(void *);
typedef int (*a11_init_fn)(void *, const void *);
extern int a11_pthread_mutex_lock(void *);
extern int a11_pthread_mutex_unlock(void *);
extern int a11_pthread_mutex_trylock(void *);
extern int a11_pthread_mutex_init(void *, const void *);
extern int a11_pthread_mutex_destroy(void *);
extern int a11_pthread_once(volatile int *, void (*)(void));
extern int a11_pthread_create(unsigned *, const void *, void *(*)(void *),
                              void *);
extern void a11_set_raw_pthread_create(void *fn);
extern void *a11_qnx_pthread(const char *name);

/* The QNX libc (`/usr/lib/ldqnx.so.2` -> `/proc/boot/libc.so.3`) exports the
 * pthread entry points, but its name lookup now resolves back to this
 * executable because we interpose them.  Resolve the real implementations by
 * their fixed offsets in the device libc instead; these were read from the
 * device's own ELF dynamic symbol table:
 *   pthread_mutex_lock    0x2770c   unlock   0x27940
 *   pthread_mutex_trylock 0x2786c   init     0x276e8
 *   pthread_mutex_destroy 0x276e4 */
extern unsigned long a11_map_base(const char *needle);
extern int a11_maps_lookup(unsigned long addr, char *out, unsigned n);
static void *a11_patch_thumb_entry(unsigned long entry, void *target);

void *a11_qnx_real(const char *name)
{
    static unsigned long base;
    static int tried;
    if (!base && !tried) {
        tried = 1;
        base = a11_map_base("libc.so.3");
        if (!base)
            base = a11_map_base("ldqnx");
        if (base) {
            /* The mapping start is normally the ELF base.  If the magic is
             * not there, scan nearby pages for the real ELF header. */
            unsigned char *bp = (unsigned char *)base;
            unsigned long b2;
            int k;
            if (!(bp[0] == 0x7f && bp[1] == 'E' && bp[2] == 'L' &&
                  bp[3] == 'F')) {
                for (k = 1; k <= 0x20; k++) {
                    b2 = base - (unsigned long)k * 0x1000UL;
                    bp = (unsigned char *)b2;
                    if (bp[0] == 0x7f && bp[1] == 'E' &&
                        bp[2] == 'L' && bp[3] == 'F') {
                        base = b2;
                        break;
                    }
                    b2 = base + (unsigned long)k * 0x1000UL;
                    bp = (unsigned char *)b2;
                    if (bp[0] == 0x7f && bp[1] == 'E' &&
                        bp[2] == 'L' && bp[3] == 'F') {
                        base = b2;
                        break;
                    }
                }
            }
        }
        {
            char b[128];
            int n = snprintf(b, sizeof(b),
                             "QNXREAL base=%lx magic=%02x%02x%02x%02x\n",
                             base,
                             base ? ((unsigned char *)base)[0] : 0,
                             base ? ((unsigned char *)base)[1] : 0,
                             base ? ((unsigned char *)base)[2] : 0,
                             base ? ((unsigned char *)base)[3] : 0);
            if (n > 0)
                write(2, b, (size_t)n);
        }
    }
    if (!base)
        return 0;
    if (!strcmp(name, "pthread_mutex_lock"))
        return (void *)(base + 0x2770cUL);
    if (!strcmp(name, "pthread_mutex_unlock"))
        return (void *)(base + 0x27940UL);
    if (!strcmp(name, "pthread_mutex_trylock"))
        return (void *)(base + 0x2786cUL);
    if (!strcmp(name, "pthread_mutex_init"))
        return (void *)(base + 0x276e8UL);
    if (!strcmp(name, "pthread_mutex_destroy"))
        return (void *)(base + 0x276e4UL);
    if (!strcmp(name, "pthread_mutexattr_init"))
        return (void *)(base + 0x2755cUL);
    if (!strcmp(name, "pthread_mutexattr_settype"))
        return (void *)(base + 0x27654UL);
    if (!strcmp(name, "pthread_mutexattr_destroy"))
        return (void *)(base + 0x274c0UL);
    if (!strcmp(name, "pthread_cond_wait"))
        return (void *)(base + 0x26f10UL);
    if (!strcmp(name, "pthread_cond_timedwait"))
        return (void *)(base + 0x26e14UL);
    if (!strcmp(name, "pthread_cond_signal"))
        return (void *)(base + 0x26e0cUL);
    if (!strcmp(name, "pthread_cond_broadcast"))
        return (void *)(base + 0x26ddcUL);
    if (!strcmp(name, "pthread_cond_init"))
        return (void *)(base + 0x26de8UL);
    if (!strcmp(name, "pthread_cond_destroy"))
        return (void *)(base + 0x26de4UL);
    if (!strcmp(name, "pthread_rwlock_init"))
        return (void *)(base + 0x27f44UL);
    if (!strcmp(name, "pthread_rwlock_rdlock"))
        return (void *)(base + 0x28278UL);
    if (!strcmp(name, "pthread_rwlock_wrlock"))
        return (void *)(base + 0x27f2cUL);
    if (!strcmp(name, "pthread_rwlock_unlock"))
        return (void *)(base + 0x28290UL);
    if (!strcmp(name, "pthread_rwlock_destroy"))
        return (void *)(base + 0x27cb4UL);
    if (!strcmp(name, "pthread_once"))
        return (void *)(base + 0x27c48UL);
    if (!strcmp(name, "pthread_create"))
        return (void *)(base + 0x26f60UL);
    if (!strcmp(name, "open"))
        return (void *)(base + 0x1ee04UL);
    if (!strcmp(name, "open64"))
        return (void *)(base + 0x837e0UL);
    if (!strcmp(name, "read"))
        return (void *)(base + 0x20850UL);
    if (!strcmp(name, "close"))
        return (void *)(base + 0x1cb40UL);
    if (!strcmp(name, "devctl"))
        return (void *)(base + 0x542ecUL);
    if (!strcmp(name, "ioctl"))
        return (void *)(base + 0x81128UL);
    if (!strcmp(name, "mmap"))
        return (void *)(base + 0x24ff4UL);
    if (!strcmp(name, "mmap64"))
        return (void *)(base + 0x25074UL);
    if (!strcmp(name, "shm_open"))
        return (void *)(base + 0x26444UL);
    if (!strcmp(name, "shm_ctl"))
        return (void *)(base + 0x56b38UL);
    if (!strcmp(name, "ftruncate"))
        return (void *)(base + 0x247e0UL);
    return 0;
}

static unsigned g_qnull_logged;
static volatile int g_interpose_ready;   /* set once QNX startup is complete */
static volatile int g_in_qnx_real;

/* Diagnostic interposer for C++ throws: log the type_info name and the caller
 * library/offset, then forward to libc++'s real __cxa_throw. */
void __cxa_throw(void *obj, void *tinfo, void (*dest)(void *))
{
    static void (*real_fn)(void *, void *, void (*)(void *));
    const char *nm = tinfo ? *(const char **)((char *)tinfo + 4) : 0;
    unsigned long ra = (unsigned long)__builtin_return_address(0);
    char fn[192];
    char b[320];
    int n;
    fn[0] = 0;
    a11_maps_lookup(ra, fn, sizeof(fn));
    n = snprintf(b, sizeof(b), "CXATHROW2 type=%s ra=%p %s\n",
                 nm ? nm : "(none)", (void *)ra, fn);
    if (n > 0)
        write(2, b, (size_t)n);
    if (!real_fn) {
        void *h = dlopen("libc++.so", RTLD_NOW | RTLD_GLOBAL);
        if (h)
            real_fn = (void (*)(void *, void *, void (*)(void *)))
                dlsym(h, "__cxa_throw");
        if (real_fn && (void *)real_fn == (void *)__cxa_throw)
            real_fn = 0;
    }
    if (real_fn)
        real_fn(obj, tinfo, dest);
    abort();
}

static int a11_qnx_lock(void *p, int idx, const char *name, int op)
{
    a11_mutex_fn fn = (a11_mutex_fn)a11_qnx_real(name);
    (void)idx;
    (void)op;
    if (fn)
        return fn(p);
    if (g_qnull_logged < 8) {
        char b[128];
        int n;
        g_qnull_logged++;
        n = snprintf(b, sizeof(b), "PTHREADQNXNULL %s m=%p\n", name, p);
        if (n > 0)
            write(2, b, (size_t)n);
    }
    return 0;
}

/* Mutex format cannot be inferred from the first word: QNX recursive mutexes
 * can also have a zero count.  Classify the *caller* instead.  App/Android
 * libraries live under /accounts/devuser/a11art (except the shim and this
 * executable); everything else (loader, QNX libc, QNX libraries) is QNX. */
static __thread int g_in_classify;

static int a11_lib_is_bionic(void *ra)
{
    Dl_info di;
    const char *fn;
    int b;
    if (!ra)
        return 0;
    /* dladdr can take a loader lock; if that re-enters the mutex interposer,
     * treat the inner call as QNX (the loader's own mutexes are QNX). */
    if (g_in_classify)
        return 0;
    g_in_classify = 1;
    if (!dladdr(ra, &di) || !di.dli_fname) {
        g_in_classify = 0;
        return 0;
    }
    fn = di.dli_fname;
    if (strstr(fn, "a11compat") ||
        strstr(fn, "a11artprobe") ||
        strstr(fn, "/a11art/shim/"))
        b = 0;
    else if (strstr(fn, "/a11art/"))
        b = 1;
    else
        b = 0;
    {
        static int cn;
        if (cn < 24) {
            char cb[320];
            int cm;
            cn++;
            cm = snprintf(cb, sizeof(cb), "CLASS ra=%p name=%s b=%d\n",
                          ra, fn ? fn : "(null)", b);
            if (cm > 0)
                write(2, cb, (size_t)cm);
        }
    }
    g_in_classify = 0;
    return b;
}

struct a11_cls_cache {
    unsigned long page;
    signed char bionic;
};
static struct a11_cls_cache g_cls[512];

static int a11_classify_ra(unsigned long ra)
{
    unsigned long page = ra >> 12;
    unsigned h = (unsigned)((page * 2654435761u) >> 23) & 511;
    int i;
    for (i = 0; i < 8; i++) {
        unsigned idx = (h + i) & 511;
        if (g_cls[idx].page == page)
            return g_cls[idx].bionic;
        if (!g_cls[idx].page) {
            int b = a11_lib_is_bionic((void *)ra);
            g_cls[idx].page = page;
            g_cls[idx].bionic = (signed char)b;
            return b;
        }
    }
    return a11_lib_is_bionic((void *)ra);
}

static int a11_caller_bionic(void)
{
    return a11_classify_ra((unsigned long)__builtin_return_address(0));
}

static void a11_ptrace_note(const char *tag, void *m, int bionic)
{
    static int n;
    char b[160];
    int k;
    unsigned v;
    if (n >= 12)
        return;
    n++;
    v = *(volatile unsigned *)m;
    k = snprintf(b, sizeof(b), "PTHREAD %s m=%p %s v=%u\n", tag, m,
                 bionic ? "bionic" : "qnx", v);
    if (k > 0)
        write(2, b, (size_t)k);
}

int pthread_mutex_lock(pthread_mutex_t *m)
{
    void *p = (void *)m;
    int bionic;
    if (!g_interpose_ready)
        return a11_qnx_lock(p, 387, "pthread_mutex_lock", 0);
    bionic = a11_caller_bionic();
    a11_ptrace_note("lock", p, bionic);
    if (bionic)
        return a11_pthread_mutex_lock(p);
    return a11_qnx_lock(p, 387, "pthread_mutex_lock", 0);
}

int pthread_mutex_unlock(pthread_mutex_t *m)
{
    void *p = (void *)m;
    int bionic;
    if (!g_interpose_ready)
        return a11_qnx_lock(p, 390, "pthread_mutex_unlock", 1);
    bionic = a11_caller_bionic();
    a11_ptrace_note("unlock", p, bionic);
    if (bionic)
        return a11_pthread_mutex_unlock(p);
    return a11_qnx_lock(p, 390, "pthread_mutex_unlock", 1);
}

int pthread_mutex_trylock(pthread_mutex_t *m)
{
    void *p = (void *)m;
    if (!g_interpose_ready)
        return a11_qnx_lock(p, 389, "pthread_mutex_trylock", 2);
    if (a11_caller_bionic())
        return a11_pthread_mutex_trylock(p);
    return a11_qnx_lock(p, 389, "pthread_mutex_trylock", 2);
}

int pthread_mutex_init(pthread_mutex_t *m, const pthread_mutexattr_t *a)
{
    static int logged;
    int bionic = g_interpose_ready ? a11_caller_bionic() : 0;
    int r;
    if (bionic)
        r = a11_pthread_mutex_init((void *)m, a);
    else {
        a11_init_fn fn = (a11_init_fn)a11_qnx_real("pthread_mutex_init");
        r = fn ? fn((void *)m, 0) : 0;
    }
    if (logged < 8) {
        unsigned long ra = (unsigned long)__builtin_return_address(0);
        char fn[192];
        char b[320];
        int n;
        logged++;
        fn[0] = 0;
        a11_maps_lookup(ra, fn, sizeof(fn));
        n = snprintf(b, sizeof(b),
                     "PINIT m=%p attr=%p bionic=%d rc=%d ra=%p %s\n",
                     (void *)m, (const void *)a, bionic, r, (void *)ra, fn);
        if (n > 0)
            write(2, b, (size_t)n);
    }
    return r;
}

int pthread_mutex_destroy(pthread_mutex_t *m)
{
    void *p = (void *)m;
    if (g_interpose_ready && a11_caller_bionic())
        return a11_pthread_mutex_destroy(p);
    {
        a11_mutex_fn fn = (a11_mutex_fn)a11_qnx_real(
                "pthread_mutex_destroy");
        return fn ? fn(p) : 0;
    }
}

/* QNX caps the number of threads per process; the default was low enough
 * that Android's system_server hit EAGAIN in pthread_create at phase 550
 * (ContentService -> new SyncManager -> Thread.start).  Raise the soft
 * limits to the hard limits before any Android code can create threads. */
static void raise_process_limits(void)
{
    struct rlimit rl;
    char b[160];
    int n;
    const int which[] = { RLIMIT_NTHR, RLIMIT_NPROC, RLIMIT_NOFILE,
                          RLIMIT_DATA, RLIMIT_AS, RLIMIT_FREEMEM };
    const char *names[] = { "NTHR", "NPROC", "NOFILE",
                            "DATA", "AS", "FREEMEM" };
    unsigned i;
    for (i = 0; i < sizeof(which) / sizeof(which[0]); i++) {
        if (getrlimit(which[i], &rl) != 0)
            continue;
        if (rl.rlim_cur != rl.rlim_max) {
            rl.rlim_cur = rl.rlim_max;
            if (setrlimit(which[i], &rl) != 0) {
                n = snprintf(b, sizeof(b),
                             "RLIMIT %s setrlimit failed\n", names[i]);
                if (n > 0)
                    write(2, b, (size_t)n);
            }
        }
        n = snprintf(b, sizeof(b), "RLIMIT %s cur=%lu max=%lu\n", names[i],
                     (unsigned long)rl.rlim_cur, (unsigned long)rl.rlim_max);
        if (n > 0)
            write(2, b, (size_t)n);
    }
}

static volatile int spin_samples;

struct mapent {
    unsigned long start;
    unsigned long end;
    unsigned long base;
    char name[160];
};
static struct mapent g_maps[16384];
static int g_nmaps;
static unsigned long g_ibj_entry;
static void *g_hwui_real;
static unsigned long g_libart_base;
static unsigned long g_libartbase_base;
static unsigned long g_zrp_stub;
static unsigned long g_mdnz_stub;

static void add_map(unsigned long va, const char *name, unsigned long long off)
{
    int i;
    if (name[0] == '{')
        return;
    for (i = 0; i < g_nmaps; i++) {
        if (strcmp(g_maps[i].name, name) != 0)
            continue;
        (void)off;
        if (va >= g_maps[i].start && va < g_maps[i].end)
            return;
        if (va == g_maps[i].end) {
            g_maps[i].end = va + 0x1000;
            return;
        }
        if (va + 0x1000 == g_maps[i].start) {
            g_maps[i].start = va;
            g_maps[i].base = va;
            return;
        }
    }
    if (g_nmaps < (int)(sizeof(g_maps) / sizeof(g_maps[0]))) {
        g_maps[g_nmaps].start = va;
        g_maps[g_nmaps].end = va + 0x1000;
        g_maps[g_nmaps].base = va;
        strncpy(g_maps[g_nmaps].name, name, sizeof(g_maps[0].name) - 1);
        g_maps[g_nmaps].name[sizeof(g_maps[0].name) - 1] = 0;
        g_nmaps++;
    }
}

static void load_maps(void)
{
    static char buf[20971520];
    int fd = open("/proc/self/mappings", O_RDONLY);
    int n, total = 0;
    if (fd < 0)
        return;
    while (total < (int)sizeof(buf) - 1 &&
           (n = (int)read(fd, buf + total, sizeof(buf) - 1 - total)) > 0)
        total += n;
    close(fd);
    if (total <= 0)
        return;
    buf[total] = 0;
    g_nmaps = 0;
    char *p = buf;
    while (*p) {
        char *e = strchr(p, '\n');
        if (e)
            *e = 0;
        if (p[0] == '0' && p[1] == 'x') {
            char *comma = strrchr(p, ',');
            if (comma && comma[1]) {
                unsigned long long moff = 0;
                int ci = 0;
                char *q;
                for (q = p; *q; q++) {
                    if (*q != ',')
                        continue;
                    ci++;
                    if (ci == 13) {
                        moff = strtoull(q + 1, 0, 16);
                        break;
                    }
                }
                add_map(strtoul(p + 2, 0, 16), comma + 1, moff);
            }
        }
        if (!e)
            break;
        p = e + 1;
    }
}

static int map_name_wanted(const char *n)
{
    static const char *keys[] = {
        "libandroid_runtime", "libhwui", "libutils", "libbinder",
        "libsqlite", "libjavacore", "libopenjdk", "libnativehelper",
        "libart.so", "libc++.so", "libbase.so", "libcutils.so",
        "libziparchive", "libandroid.so", "libnativebridge",
        "libnativeloader", "libsigchain", "libui.so", "libgui.so",
    };
    unsigned i;
    if (!n || !*n)
        return 0;
    for (i = 0; i < sizeof(keys) / sizeof(keys[0]); i++)
        if (strstr(n, keys[i]))
            return 1;
    return 0;
}

/* Load only the high-value modules by streaming /proc/self/mappings.  The
 * normal load_maps() buffer is 20 MB while the file is ~29 MB, so
 * libandroid_runtime (loaded late, high address) is missing from g_maps and
 * its GOT never gets the bionic pthread interposition.  That corrupts
 * JavaBBinderHolder's 4-byte android::Mutex and crashes runMain in
 * RefBase::attemptIncStrong. */
static void load_maps_key(void)
{
    static char buf[1048576];
    char line[1024];
    int ll = 0;
    int fd = open("/proc/self/mappings", O_RDONLY);
    if (fd < 0)
        return;
    g_nmaps = 0;
    for (;;) {
        int r = (int)read(fd, buf, sizeof(buf));
        int i;
        if (r <= 0)
            break;
        for (i = 0; i < r; i++) {
            char c = buf[i];
            if (c != '\n') {
                if (ll < (int)sizeof(line) - 1)
                    line[ll++] = c;
                continue;
            }
            line[ll] = 0;
            if (line[0] == '0' && line[1] == 'x') {
                char *comma = strrchr(line, ',');
                if (comma && comma[1] && map_name_wanted(comma + 1)) {
                    unsigned long long moff = 0;
                    int ci = 0;
                    char *q;
                    for (q = line; *q; q++) {
                        if (*q != ',')
                            continue;
                        ci++;
                        if (ci == 13) {
                            moff = strtoull(q + 1, 0, 16);
                            break;
                        }
                    }
                    add_map(strtoul(line + 2, 0, 16), comma + 1, moff);
                }
            }
            ll = 0;
        }
    }
    close(fd);
}

static volatile int g_maps_lock;
static __thread int g_in_maps;

/* One-shot, streaming mapping lookup for crash reporting.  The regular
 * load_maps() buffer is capped at 20 MB but /proc/self/mappings can be ~29 MB
 * (page-per-line), so high-address libraries can be missing. */
void a11_symbolize_addr(unsigned long addr, char *out, unsigned n)
{
    int fd;
    static char buf[65536];
    char cur_name[192];
    unsigned long cur_start = 0, target = addr & ~0xfffUL;
    char line[512];
    int ll = 0;
    int eof = 0;
    if (!out || n == 0)
        return;
    out[0] = 0;
    cur_name[0] = 0;
    fd = open("/proc/self/mappings", O_RDONLY);
    if (fd < 0)
        return;
    while (!eof) {
        int r = (int)read(fd, buf, sizeof(buf));
        int i;
        if (r <= 0)
            break;
        for (i = 0; i < r; i++) {
            char c = buf[i];
            if (c != '\n') {
                if (ll < (int)sizeof(line) - 1)
                    line[ll++] = c;
                continue;
            }
            line[ll] = 0;
            ll = 0;
            {
                unsigned long va = 0;
                char *p = line;
                if (p[0] == '0' && p[1] == 'x')
                    va = strtoul(p + 2, 0, 16);
                {
                    char *comma = strrchr(line, ',');
                    if (!comma || !comma[1])
                        continue;
                    {
                        char *name = comma + 1;
                        if (strcmp(name, cur_name) != 0) {
                            strncpy(cur_name, name, sizeof(cur_name) - 1);
                            cur_name[sizeof(cur_name) - 1] = 0;
                            cur_start = va;
                        }
                        if (va == target) {
                            snprintf(out, n, "%s+%lx base=%lx",
                                     cur_name, addr - cur_start, cur_start);
                            close(fd);
                            return;
                        }
                    }
                }
            }
        }
    }
    close(fd);
}

/* Crash-path stack scan used by liba11compat's abort hook.  Uses the cached
 * mapping table (no dladdr, no allocation). */
void a11_dump_stack(const char *tag, void *spv)
{
    unsigned long *sp = (unsigned long *)spv;
    int i, j, shown = 0;
    if (!tag)
        tag = "STK";
    load_maps();
    for (i = 0; i < 256 && shown < 40; i++) {
        unsigned long v = sp[i];
        const char *name = 0;
        unsigned long base = 0;
        if (v < 0x1000)
            continue;
        for (j = 0; j < g_nmaps; j++) {
            if (v >= g_maps[j].start && v < g_maps[j].end) {
                name = g_maps[j].name;
                base = g_maps[j].base;
                break;
            }
        }
        if (!name)
            continue;
        {
            char b[224];
            int n = snprintf(b, sizeof(b), "%s %02d %08lx %s+%lx\n",
                             tag, i, v, name, v - base);
            if (n > 0)
                write(2, b, (size_t)n);
        }
        shown++;
    }
}

int a11_maps_lookup(unsigned long addr, char *out, unsigned n)
{
    int i, hit = 0;
    if (g_in_maps)
        return 0;
    g_in_maps = 1;
    while (__sync_lock_test_and_set((int *)&g_maps_lock, 1)) {
        while (g_maps_lock)
            ;
    }
    load_maps();
    for (i = 0; i < g_nmaps; i++) {
        if (addr >= g_maps[i].start && addr < g_maps[i].end) {
            if (out && n)
                snprintf(out, n, "%s", g_maps[i].name);
            hit = 1;
            break;
        }
    }
    __sync_lock_release((int *)&g_maps_lock);
    g_in_maps = 0;
    return hit;
}

unsigned long a11_map_base(const char *needle)
{
    int i;
    unsigned long r = 0;
    if (g_in_maps)
        return 0;
    g_in_maps = 1;
    while (__sync_lock_test_and_set((int *)&g_maps_lock, 1)) {
        while (g_maps_lock)
            ;
    }
    load_maps();
    for (i = 0; i < g_nmaps; i++) {
        if (strstr(g_maps[i].name, needle)) {
            r = g_maps[i].base;
            break;
        }
    }
    __sync_lock_release((int *)&g_maps_lock);
    g_in_maps = 0;
    return r;
}

static char *hex32(char *p, unsigned long v)
{
    static const char hx[] = "0123456789abcdef";
    int i;
    for (i = 28; i >= 0; i -= 4)
        *p++ = hx[(v >> i) & 0xf];
    return p;
}

/* art::Thread::pthread_key_self_ -- the bionic pthread key ART uses as its
 * fallback self lookup.  Set after libart is loaded. */
static pthread_key_t *g_art_self_key;

static unsigned a11_read_tp(void)
{
    unsigned v = 0;
    __asm__ __volatile__("mrc p15, 0, %0, c13, c0, 3" : "=r"(v));
    return v;
}

static int tls_fixup(ucontext_t *uc);

struct dc_rec {
    unsigned method, self, frame, inst, idata, result, fmethod, code0;
};
static struct dc_rec g_dc[64];
static int g_dc_n;
static unsigned g_last_method, g_last_inst, g_last_self;

extern int a11_pthread_create(unsigned *thread, const void *attr,
                              void *(*start)(void *), void *arg);

/* Diagnostic: sample /proc/self/mappings while JNI_CreateJavaVM runs, to see
 * whether the boot image is actually mapped. */
static void *img_monitor(void *arg)
{
    static const int delays[3] = {100, 300, 1000};
    static char buf[1048576];
    int k;
    (void)arg;
    for (k = 0; k < 3; k++) {
        int fd, n, total = 0;
        struct timespec ts;
        ts.tv_sec = delays[k] / 1000;
        ts.tv_nsec = (delays[k] % 1000) * 1000000L;
        nanosleep(&ts, 0);
        fd = open("/proc/self/mappings", O_RDONLY);
        if (fd < 0)
            continue;
        while (total < (int)sizeof(buf) - 1 &&
               (n = (int)read(fd, buf + total, sizeof(buf) - 1 - total)) > 0)
            total += n;
        close(fd);
        if (total <= 0)
            continue;
        buf[total] = 0;
        {
            int out = open(A11_RUN_PATH("imgmaps.txt"),
                           O_WRONLY | O_CREAT | O_APPEND, 0644);
            char hdr[64];
            int hn;
            if (out < 0)
                continue;
            hn = snprintf(hdr, sizeof(hdr), "=== t=%dms ===\n", delays[k]);
            if (hn > 0)
                write(out, hdr, (size_t)hn);
            {
                char *p = buf;
                while (*p) {
                    char *e = strchr(p, '\n');
                    if (e)
                        *e = 0;
                    if (strstr(p, "boot") || strstr(p, "image/")) {
                        write(out, p, strlen(p));
                        write(out, "\n", 1);
                    }
                    if (!e)
                        break;
                    p = e + 1;
                }
            }
            close(out);
        }
    }
    return 0;
}
extern void *a11_current_tls(void);

static void safe_sample(int sig, siginfo_t *si, void *ctx)
{
    ucontext_t *uc = (ucontext_t *)ctx;
    unsigned long *g = uc->uc_mcontext.cpu.gpr;
    unsigned long pc = g[15], lr = g[14];
    const char *pn = "?", *ln = "?";
    unsigned long pbase = 0, lbase = 0;
    char b[1024], *p = b;
    int i;

    if (sig == SIGSEGV || sig == SIGBUS) {
        /* A faulting instruction fetch has si_addr == pc; there is no
         * instruction to decode, and reading it would kill the handler. */
        unsigned long fpc = g[15] & ~1UL;
        if ((unsigned long)si->si_addr != fpc && tls_fixup(uc))
            return;
    }
    if (sig == SIGABRT) {
        char pb[64];
        int pn = snprintf(pb, sizeof(pb), "SAFEPID %d self=%p\n",
                          (int)getpid(), (void *)pthread_self());
        if (pn > 0)
            write(2, pb, (size_t)pn);
    }
    if (sig == SIGSEGV || sig == SIGBUS) {
        char b[192], *q = b;
        q = hex32(q, (unsigned long)(unsigned)sig);
        *q++ = ' '; *q++ = 'p'; *q++ = 'c'; *q++ = '=';
        q = hex32(q, g[15]);
        *q++ = ' '; *q++ = 'l'; *q++ = 'r'; *q++ = '=';
        q = hex32(q, g[14]);
        *q++ = ' '; *q++ = 's'; *q++ = 'p'; *q++ = '=';
        q = hex32(q, g[13]);
        {
            static const char nm[8][3] = {"r0","r1","r2","r3","r4","r5","r6","r7"};
            int gi;
            for (gi = 0; gi < 8; gi++) {
                *q++ = ' '; *q++ = nm[gi][0]; *q++ = nm[gi][1]; *q++ = '=';
                q = hex32(q, g[gi]);
            }
        }
        *q++ = ' '; *q++ = 'r'; *q++ = '8'; *q++ = '=';
        q = hex32(q, g[8]);
        *q++ = ' '; *q++ = 'r'; *q++ = '9'; *q++ = '=';
        q = hex32(q, g[9]);
        *q++ = ' '; *q++ = 'f'; *q++ = 'p'; *q++ = '=';
        q = hex32(q, g[11]);
        *q++ = ' '; *q++ = 'i'; *q++ = 'p'; *q++ = '=';
        q = hex32(q, g[12]);
        *q++ = '\n';
        write(2, b, (size_t)(q - b));
        {
            int gi;
            for (gi = 0; gi < g_nmaps; gi++) {
                const char *nm = g_maps[gi].name;
                if (strstr(nm, "libc++.so")) {
                    unsigned long bb = g_maps[gi].base;
                    char c[128];
                    int cn = snprintf(c, sizeof(c),
                                      "NHCHK base=%lx got=%lx handler=%lx\n",
                                      bb,
                                      *(unsigned long *)(bb + 0x75fb8),
                                      *(unsigned long *)(bb + 0x77520));
                    if (cn > 0)
                        write(2, c, (size_t)cn);
                    break;
                }
            }
        }
        {
            unsigned long sp = g[13];
            unsigned long *sw = (unsigned long *)sp;
            char c[128];
            int cn = snprintf(c, sizeof(c), "SEGVTID tid=%d addr=%p sp=%lx\n",
                              (int)gettid(), (void *)si->si_addr, sp);
            if (cn > 0)
                write(2, c, (size_t)cn);
            {
                void *t = a11_current_tls();
                void *kthr = g_art_self_key
                    ? pthread_getspecific(*g_art_self_key) : 0;
                int st = -1;
                {
                    int mi;
                    for (mi = 0; mi < g_nmaps; mi++) {
                        if (strstr(g_maps[mi].name, "libart.so")) {
                            st = *(unsigned char *)(g_maps[mi].base + 0x50a9b4);
                            break;
                        }
                    }
                }
                int kn = snprintf(c, sizeof(c),
                    "TLSDBG tp=%x started=%d key=%p keyval=%lx get=%p tls=%p self=%p backup=%p\n",
                    a11_read_tp(), st, (void *)g_art_self_key,
                    g_art_self_key ? (unsigned long)*g_art_self_key : 0,
                    kthr, t,
                    t ? *(void **)((char *)t + 0x1c) : 0,
                    t ? *(void **)((char *)t + 0xf0) : 0);
                if (kn > 0)
                    write(2, c, (size_t)kn);
                kn = snprintf(c, sizeof(c),
                    "DCALLDBG method=%x inst=%x self=%x n=%d\n",
                    g_last_method, g_last_inst, g_last_self, g_dc_n);
                if (kn > 0)
                    write(2, c, (size_t)kn);
            }
            {
                int gi;
                for (gi = 0; gi <= 10; gi++) {
                    unsigned long v = g[gi];
                    int mi;
                    const char *nm = 0;
                    unsigned long mb = 0;
                    for (mi = 0; mi < g_nmaps; mi++) {
                        if (g_maps[mi].start <= v && v < g_maps[mi].end) {
                            nm = g_maps[mi].name;
                            mb = g_maps[mi].start;
                            break;
                        }
                    }
                    if (v < 0x1000) {
                        cn = snprintf(c, sizeof(c),
                                      "ADDRDESC r%d=%lx low\n", gi, v);
                    } else if (nm) {
                        cn = snprintf(c, sizeof(c),
                                      "ADDRDESC r%d=%lx %s+%lx\n",
                                      gi, v, nm, v - mb);
                    } else {
                        cn = snprintf(c, sizeof(c),
                                      "ADDRDESC r%d=%lx unmapped\n", gi, v);
                    }
                    if (cn > 0)
                        write(2, c, (size_t)cn);
                }
            }
            for (i = 0; i < 24; i++) {
                cn = snprintf(c, sizeof(c), "SEGVSTK %02d %08lx\n",
                              i, sw[i]);
                if (cn > 0)
                    write(2, c, (size_t)cn);
            }
        }
    }

    for (i = 0; i < g_nmaps; i++) {
        if (g_maps[i].start <= pc && pc < g_maps[i].end) {
            pn = g_maps[i].name;
            pbase = g_maps[i].base;
        }
        if (g_maps[i].start <= lr && lr < g_maps[i].end) {
            ln = g_maps[i].name;
            lbase = g_maps[i].base;
        }
    }
    *p++ = 'S'; *p++ = 'A'; *p++ = 'F'; *p++ = 'E';
    *p++ = ' '; *p++ = 's'; *p++ = 'i'; *p++ = 'g'; *p++ = '=';
    {
        char sd[4];
        int sn = 0;
        unsigned sv = (unsigned)sig;
        do { sd[sn++] = (char)('0' + (sv % 10)); sv /= 10; } while (sv);
        while (sn)
            *p++ = sd[--sn];
    }
    *p++ = ' '; *p++ = 'p'; *p++ = 'c'; *p++ = '=';
    p = hex32(p, pc);
    *p++ = ' ';
    {
        void *t = a11_current_tls();
        unsigned long s7 = t ? *(unsigned long *)((char *)t + 0x1c) : 0;
        *p++ = 't'; *p++ = 'l'; *p++ = 's'; *p++ = '=';
        p = hex32(p, (unsigned long)t);
        *p++ = ' '; *p++ = 's'; *p++ = '7'; *p++ = '=';
        p = hex32(p, s7);
        *p++ = ' ';
    }
    while (*pn && p < b + 130)
        *p++ = *pn++;
    *p++ = '+';
    p = hex32(p, pc - pbase);
    *p++ = ' '; *p++ = 'l'; *p++ = 'r'; *p++ = '=';
    p = hex32(p, lr);
    *p++ = ' ';
    while (*ln && p < b + 175)
        *p++ = *ln++;
    *p++ = '+';
    p = hex32(p, lr - lbase);
    *p++ = '\n';
    write(2, b, (size_t)(p - b));
    {
        Dl_info di;
        char c[256];
        int cn;
        if (dladdr((void *)pc, &di) && di.dli_fname) {
            cn = snprintf(c, sizeof(c), "PCDL %s+%lx\n",
                          di.dli_fname, pc - (unsigned long)di.dli_fbase);
            if (cn > 0)
                write(2, c, (size_t)cn);
        }
        if (dladdr((void *)lr, &di) && di.dli_fname) {
            cn = snprintf(c, sizeof(c), "LRDL %s+%lx\n",
                          di.dli_fname, lr - (unsigned long)di.dli_fbase);
            if (cn > 0)
                write(2, c, (size_t)cn);
        }
    }
    {
        unsigned long sp = g[13];
        int i, j, shown = 0;
        for (i = 0; i < 256 && shown < 60; i++) {
            unsigned long v = ((unsigned long *)sp)[i];
            const char *mn = 0;
            unsigned long mb = 0;
            if (v < 0x1000)
                continue;
            for (j = 0; j < g_nmaps; j++) {
                if (g_maps[j].start <= v && v < g_maps[j].end) {
                    mn = g_maps[j].name;
                    mb = g_maps[j].base;
                    break;
                }
            }
            if (!mn)
                continue;
            p = b;
            *p++ = 'S'; *p++ = 'T'; *p++ = 'K'; *p++ = ' ';
            p = hex32(p, v);
            *p++ = ' ';
            while (*mn && p < b + 150)
                *p++ = *mn++;
            *p++ = '+';
            p = hex32(p, v - mb);
            *p++ = '\n';
            write(2, b, (size_t)(p - b));
            shown++;
        }
    }
    {
        static int pauseflag = -1;
        if (pauseflag < 0) {
            const char *cp = getenv("A11_CRASH_PAUSE");
            pauseflag = cp ? (cp[0] - '0') : 0;
        }
        if (pauseflag == 2) {
            signal(sig, SIG_DFL);
            raise(sig);
        }
        if (pauseflag)
            for (;;)
                sleep(60);
    }
    if (sig == SIGALRM)
        return;          /* non-fatal sampling signal */
    _exit(9);
}

static void spin_sample(int sig, siginfo_t *si, void *ctx)
{
    (void)sig;
    (void)si;
    ucontext_t *uc = (ucontext_t *)ctx;
    unsigned long pc = (unsigned long)ARM_GET_REGIP(&uc->uc_mcontext.cpu);
    unsigned long *g = uc->uc_mcontext.cpu.gpr;
    char buf[256];
    int n = snprintf(buf, sizeof(buf),
                     "SPIN pc=%08lx lr=%08lx r0=%08lx r1=%08lx r2=%08lx r3=%08lx",
                     pc, g[14], g[0], g[1], g[2], g[3]);
    write(2, buf, (size_t)n);
    if (spin_samples < 3) {
        Dl_info di;
        if (dladdr((void *)pc, &di) && di.dli_fname) {
            n = snprintf(buf, sizeof(buf), " %s+%lx",
                         di.dli_fname, pc - (unsigned long)di.dli_fbase);
            write(2, buf, (size_t)n);
        }
        if (dladdr((void *)g[14], &di) && di.dli_fname) {
            n = snprintf(buf, sizeof(buf), " caller=%s+%lx",
                         di.dli_fname, g[14] - (unsigned long)di.dli_fbase);
            write(2, buf, (size_t)n);
        }
    }
    write(2, "\n", 1);
    if (spin_samples == 0) {
        unsigned long *sp = (unsigned long *)g[13];
        Dl_info di;
        int i, shown = 0;
        for (i = 0; i < 160 && shown < 20; i++) {
            unsigned long v = sp[i];
            if (v < 0x1000)
                continue;
            if (dladdr((void *)v, &di) && di.dli_fname) {
                n = snprintf(buf, sizeof(buf), "  STK[%d] %08lx %s+%lx\n",
                             i, v, di.dli_fname, v - (unsigned long)di.dli_fbase);
                write(2, buf, (size_t)n);
                shown++;
            }
        }
    }
    if (++spin_samples > 20)
        _exit(9);
}

static void abort_sample(int sig, siginfo_t *si, void *ctx)
{
    (void)sig;
    (void)si;
    ucontext_t *uc = (ucontext_t *)ctx;
    unsigned long pc = (unsigned long)ARM_GET_REGIP(&uc->uc_mcontext.cpu);
    unsigned long *g = uc->uc_mcontext.cpu.gpr;
    char buf[256];
    Dl_info di;
    int n = snprintf(buf, sizeof(buf), "ABORT pc=%08lx lr=%08lx r0=%08lx r1=%08lx\n",
                     pc, g[14], g[0], g[1]);
    write(2, buf, (size_t)n);
    if (dladdr((void *)pc, &di) && di.dli_fname) {
        n = snprintf(buf, sizeof(buf), "ABORT pc %s+%lx\n",
                     di.dli_fname, pc - (unsigned long)di.dli_fbase);
        write(2, buf, (size_t)n);
    }
    if (dladdr((void *)g[14], &di) && di.dli_fname) {
        n = snprintf(buf, sizeof(buf), "ABORT lr %s+%lx\n",
                     di.dli_fname, g[14] - (unsigned long)di.dli_fbase);
        write(2, buf, (size_t)n);
    }
    {
        unsigned long *sp = (unsigned long *)g[13];
        int i, shown = 0;
        for (i = 0; i < 192 && shown < 24; i++) {
            unsigned long v = sp[i];
            if (v < 0x1000)
                continue;
            if (dladdr((void *)v, &di) && di.dli_fname) {
                n = snprintf(buf, sizeof(buf), "STK[%d] %08lx %s+%lx\n",
                             i, v, di.dli_fname, v - (unsigned long)di.dli_fbase);
                write(2, buf, (size_t)n);
                shown++;
            }
        }
    }
    _exit(134);
}

static void start_spin_sampler(void)
{
#ifdef CLEAN_PROBE
    return;
#else
    struct sigaction sa;
    struct itimerval it;
    load_maps();
    memset(&sa, 0, sizeof(sa));
    sa.sa_sigaction = safe_sample;
    sa.sa_flags = SA_SIGINFO;
    sigemptyset(&sa.sa_mask);
    sigaction(SIGABRT, &sa, 0);
    sigaction(SIGILL, &sa, 0);
    sigaction(SIGALRM, &sa, 0);
    memset(&it, 0, sizeof(it));
    it.it_value.tv_sec = 10;
    setitimer(ITIMER_REAL, &it, 0);
#endif
}

static void done(int rc)
{
    _exit(rc);
}

extern void a11_install_tls(void);
extern void *a11_current_tls(void);

/* libart's TLS reads use TPIDRURO, which QNX keeps at zero.  The following
 * ldr/str therefore faults on the null base.  Emulate the slot access against
 * the calling thread's bionic TLS block and resume after the instruction. */
static int tls_fixup(ucontext_t *uc)
{
    unsigned long *g = uc->uc_mcontext.cpu.gpr;
    unsigned long pc = g[15] & ~1UL;
    unsigned short h1;
    unsigned rt = 0, rn = 0, off = 0, size = 0, store = 0;
    void *tls;

    if (pc < 0x1000 || pc > 0x7fffffffUL)
        return 0;
    h1 = *(unsigned short *)pc;

    if ((h1 & 0xfff0) == 0xf8d0 || (h1 & 0xfff0) == 0xf890 ||
        (h1 & 0xfff0) == 0xf8b0) {
        size = 4;
        rn = h1 & 0xf;
    } else if ((h1 & 0xfff0) == 0xf8c0 || (h1 & 0xfff0) == 0xf880 ||
               (h1 & 0xfff0) == 0xf8a0) {
        size = 4;
        store = 1;
        rn = h1 & 0xf;
    } else if ((h1 >> 11) == 0x0d) {
        size = 2;
        rn = (h1 >> 3) & 7;
        rt = h1 & 7;
        off = ((h1 >> 6) & 0x1f) * 4;
    } else if ((h1 >> 11) == 0x0c) {
        size = 2;
        store = 1;
        rn = (h1 >> 3) & 7;
        rt = h1 & 7;
        off = ((h1 >> 6) & 0x1f) * 4;
    } else {
        return 0;
    }
    if (size == 4) {
        unsigned short h2 = *(unsigned short *)(pc + 2);
        rt = (h2 >> 12) & 0xf;
        off = h2 & 0xfff;
    }
    {
        /* Confirm this access belongs to a bionic TLS read.  The mrc can be
         * tens of bytes earlier than the load (e.g. the thread pointer is
         * cached in a callee-saved register), so scan back a wider window.
         * QNX sets TPIDRURO to 0 on the main thread and a small thread id on
         * workers, so a tiny base is also accepted as a fallback. */
        int k, is_tls = 0;
        for (k = 4; k <= 192; k += 2) {
            unsigned char *m = (unsigned char *)(pc - k);
            if (m[0] == 0x1d && m[1] == 0xee && m[2] == 0x70 &&
                (m[3] & 0x0f) == 0x0f && ((m[3] >> 4) & 0xf) == rn) {
                is_tls = 1;
                break;
            }
        }
        if (!is_tls && off == 0x1c && g[rn] < 0x1000) {
            static int tls_fallback_logged;
            is_tls = 1;
            if (tls_fallback_logged < 8) {
                char m[96];
                int n = snprintf(m, sizeof(m),
                                 "TLSFIXFALLBACK pc=%lx off=%lx rn=%lu\n",
                                 pc, (unsigned long)off, (unsigned long)rn);
                if (n > 0)
                    write(2, m, (size_t)n);
                tls_fallback_logged++;
            }
        }
        if (off >= 0x100 || !is_tls)
            return 0;
    }
    tls = a11_current_tls();
    if (off == 0x1c && tls) {
        unsigned v = store ? (unsigned)g[rt]
                           : *(unsigned int *)((char *)tls + off);
        if ((!store && !v) || (store && v)) {
            static int n;
            if (n < 200) {
                char m[160];
                int k = snprintf(m, sizeof(m),
                                 "TLSSELF %c tid=%d tp=%x tls=%p val=%x pc=%lx\n",
                                 store ? 'S' : 'L', (int)gettid(),
                                 a11_read_tp(), tls, v, pc);
                if (k > 0)
                    write(2, m, (size_t)k);
                n++;
            }
        }
    }
    if (!tls) {
        char m[96];
        int n = snprintf(m, sizeof(m), "TLSFIX no-tls pc=%lx off=%lx rn=%lu\n",
                         pc, (unsigned long)off, (unsigned long)rn);
        if (n > 0)
            write(2, m, (size_t)n);
        return 0;
    }
    if (store) {
        *(unsigned int *)((char *)tls + off) = (unsigned int)g[rt];
        if (off == 0x1c && g[rt])
            *(unsigned int *)((char *)tls + 0xf0) = (unsigned int)g[rt];
    } else {
        unsigned val = *(unsigned int *)((char *)tls + off);
        if (!val && off == 0x1c) {
            unsigned bak = *(unsigned int *)((char *)tls + 0xf0);
            if (bak) {
                val = bak;
                *(unsigned int *)((char *)tls + off) = val;
            } else if (g_art_self_key) {
                void *th = pthread_getspecific(*g_art_self_key);
                if (th) {
                    val = (unsigned int)(unsigned long)th;
                    *(unsigned int *)((char *)tls + off) = val;
                    *(unsigned int *)((char *)tls + 0xf0) = val;
                }
            }
            if (val) {
                static int repaired;
                if (!repaired) {
                    char m[128];
                    int n = snprintf(m, sizeof(m),
                                     "TLSREPAIR key=%u thread=%x src=%s\n",
                                     g_art_self_key ? (unsigned)*g_art_self_key
                                                    : 0,
                                     val, bak ? "backup" : "key");
                    if (n > 0)
                        write(2, m, (size_t)n);
                    repaired = 1;
                }
            }
        }
        g[rt] = val;
    }
    /* Keep the Thumb state bit: QNX derives CPSR.T from bit 0 on sigreturn. */
    g[15] = (pc + size) | (g[15] & 1UL);
    /* Advance the ARM IT state for the instruction we skipped.  Otherwise the
     * next instruction executes under the condition meant for the emulated
     * one, which can decode as an undefined instruction.  IT[7:2] lives in
     * CPSR[15:10] and IT[1:0] in CPSR[26:25]. */
    {
        unsigned spsr = uc->uc_mcontext.cpu.spsr;
        /* ITSTATE is IT[7:2] in CPSR[15:10] and IT[1:0] in CPSR[26:25]. */
        unsigned it = (((spsr >> 10) & 0x3F) << 2) | ((spsr >> 25) & 0x3);
        if (it & 7)
            it = (it & 0xE0) | ((it << 1) & 0x1F);
        else
            it = 0;
        spsr = (spsr & ~((0x3Fu << 10) | (0x3u << 25))) |
               (((it >> 2) & 0x3F) << 10) | ((it & 0x3) << 25);
        uc->uc_mcontext.cpu.spsr = spsr;
    }
    return 1;
}

#define SAY(s) write(1, (s), sizeof(s) - 1)
static void say_num(const char *label, int v);

struct ws1_slot {
    void **ptr;
    const char *name;
    int kind;
    void **direct;
};

struct android_log_message {
    size_t struct_size;
    int priority;
    const char *tag;
    const char *file;
    unsigned line;
    const char *message;
};

static void my_logger(const struct android_log_message *m)
{
    if (!m)
        return;
    if (m->tag) {
        write(2, m->tag, strlen(m->tag));
        write(2, ": ", 2);
    }
    if (m->message)
        write(2, m->message, strlen(m->message));
    write(2, "\n", 1);
}

/* Interpose liblog's entry points so ART/libbase log output reaches stderr.
 * The A11 liblog logger callback resolves but does not dispatch on QNX, so
 * catch the writes at the symbol level instead. */
int __android_log_write(int prio, const char *tag, const char *msg)
{
    (void)prio;
    if (tag && *tag) {
        write(2, tag, strlen(tag));
        write(2, ": ", 2);
    }
    if (msg)
        write(2, msg, strlen(msg));
    write(2, "\n", 1);
    return 1;
}

int __android_log_print(int prio, const char *tag, const char *fmt, ...)
{
    char buf[1024];
    va_list ap;
    int n;
    (void)prio;
    va_start(ap, fmt);
    n = vsnprintf(buf, sizeof(buf), fmt, ap);
    va_end(ap);
    if (n < 0)
        return n;
    return __android_log_write(prio, tag, buf);
}

static void set_log_stderr(void)
{
    void *h = dlopen("liblog.so", RTLD_NOW);
    if (!h)
        return;
    void (*set_logger)(void *) = (void (*)(void *))dlsym(h, "__android_log_set_logger");
    void (*set_min)(int) = (void (*)(int))dlsym(h, "__android_log_set_minimum_priority");
    if (set_min)
        set_min(2);   /* ANDROID_LOG_VERBOSE */
    if (set_logger) {
        set_logger((void *)my_logger);
        SAY("LOG: direct logger installed\n");
        {
            int (*lg_print)(int, const char *, const char *, ...) =
                (int (*)(int, const char *, const char *, ...))
                    dlsym(h, "__android_log_print");
            int (*lg_write)(int, const char *, const char *) =
                (int (*)(int, const char *, const char *))
                    dlsym(h, "__android_log_write");
            if (lg_print)
                lg_print(4, "PROBE", "logger self-test via print");
            if (lg_write)
                lg_write(4, "PROBE", "logger self-test via write");
            {
                char b[160];
                int n = snprintf(b, sizeof(b),
                                 "LOG: print=%p write=%p logger=%p\n",
                                 (void *)lg_print, (void *)lg_write,
                                 (void *)set_logger);
                if (n > 0)
                    write(2, b, (size_t)n);
            }
        }
    }
}

static const char *probe_getprogname(void)
{
    return "a11artprobe";
}

/* libsigchain looks this up in the main executable (normally app_process). */
int SetSpecialSignalHandlerFn(int signal, void *fn)
{
    (void)signal;
    (void)fn;
    return 1;
}

/* ---- ELF32 GOT/PLT interposition for pthread symbols ----
 * A11 libs bind pthread_* to QNX libc because libc.so.3 is first in the
 * global scope.  Patch each loaded A11 module's JUMP_SLOT/GLOB_DAT entries
 * so those calls land on the bionic-sized emulation in liba11compat.so.
 */
typedef struct {
    unsigned char e_ident[16];
    uint16_t e_type, e_machine;
    uint32_t e_version, e_entry, e_phoff, e_shoff, e_flags;
    uint16_t e_ehsize, e_phentsize, e_phnum, e_shentsize, e_shnum, e_shstrndx;
} Ehdr32;

typedef struct {
    uint32_t p_type, p_offset, p_vaddr, p_paddr, p_filesz, p_memsz, p_flags, p_align;
} Phdr32;

typedef struct { int32_t d_tag; uint32_t d_val; } Dyn32;

typedef struct {
    uint32_t st_name, st_value, st_size;
    unsigned char st_info, st_other;
    uint16_t st_shndx;
} Sym32;

typedef struct { uint32_t r_offset, r_info; } Rel32;

struct pfn { const char *name; void *fn; };
static int g_got_verbose;
static int g_quiet_got;

static int ensure_got_writable(unsigned long addr)
{
    static int (*mp)(void *, unsigned long, int);
    if (!mp) {
        void *hc = dlopen("liba11compat.so", RTLD_NOW);
        mp = hc ? (int (*)(void *, unsigned long, int))dlsym(
                       hc, "a11_mprotect") : 0;
    }
    if (!mp)
        return 0;
    return mp((void *)(addr & ~4095UL), 4096, 3) == 0;
}

static int patch_module_pthread(unsigned long base, const struct pfn *tab, int ntab)
{
    Ehdr32 *eh = (Ehdr32 *)base;
    Phdr32 *ph;
    Dyn32 *dyn = 0;
    uint32_t symtab = 0, strtab = 0, jmprel = 0, pltrelsz = 0, rel = 0, relsz = 0;
    uint32_t maxv = 0;
    int i, k, patched = 0;

    if (eh->e_ident[0] != 0x7f || eh->e_ident[1] != 'E' || eh->e_ident[4] != 1)
        return 0;
    ph = (Phdr32 *)(base + eh->e_phoff);
    for (i = 0; i < eh->e_phnum; i++) {
        if (ph[i].p_type == 2) {
            dyn = (Dyn32 *)(base + ph[i].p_vaddr);
        } else if (ph[i].p_type == 1) {
            uint32_t end = ph[i].p_vaddr + ph[i].p_memsz;
            if (end > maxv)
                maxv = end;
        }
    }
    if (!dyn)
        return 0;
    for (; dyn->d_tag; dyn++) {
        switch (dyn->d_tag) {
        case 6: symtab = dyn->d_val; break;
        case 5: strtab = dyn->d_val; break;
        case 23: jmprel = dyn->d_val; break;
        case 2: pltrelsz = dyn->d_val; break;
        case 17: rel = dyn->d_val; break;
        case 18: relsz = dyn->d_val; break;
        }
    }
    if (!symtab || !strtab)
        return 0;
    Sym32 *sym = (Sym32 *)(base + symtab);
    char *str = (char *)(base + strtab);
    if (jmprel && pltrelsz) {
        Rel32 *r = (Rel32 *)(base + jmprel);
        int cnt = (int)(pltrelsz / 8);
        for (i = 0; i < cnt; i++) {
            uint32_t si = r[i].r_info >> 8;
            uint32_t ty = r[i].r_info & 0xff;
            const char *nm;
            if (ty != 22 || si == 0)
                continue;
            if (r[i].r_offset >= maxv)
                continue;
            nm = str + sym[si].st_name;
            for (k = 0; k < ntab; k++) {
                if (strcmp(nm, tab[k].name) == 0) {
                    if (ensure_got_writable(base + r[i].r_offset)) {
                        *(uint32_t *)(base + r[i].r_offset) = (uint32_t)(uintptr_t)tab[k].fn;
                        patched++;
                        if (g_got_verbose) { SAY("  GOTS "); write(1, nm, strlen(nm)); SAY("\n"); }
                    }
                    break;
                }
            }
        }
    }
    if (rel && relsz) {
        Rel32 *r = (Rel32 *)(base + rel);
        int cnt = (int)(relsz / 8);
        for (i = 0; i < cnt; i++) {
            uint32_t si = r[i].r_info >> 8;
            uint32_t ty = r[i].r_info & 0xff;
            const char *nm;
            if ((ty != 21 && ty != 2) || si == 0)
                continue;
            if (r[i].r_offset >= maxv)
                continue;
            nm = str + sym[si].st_name;
            for (k = 0; k < ntab; k++) {
                if (strcmp(nm, tab[k].name) == 0) {
                    if (ensure_got_writable(base + r[i].r_offset)) {
                        *(uint32_t *)(base + r[i].r_offset) = (uint32_t)(uintptr_t)tab[k].fn;
                        patched++;
                        if (g_got_verbose) { SAY("  GOTS "); write(1, nm, strlen(nm)); SAY("\n"); }
                    }
                    break;
                }
            }
        }
    }
    return patched;
}

static void interpose_pthreads(void)
{
    g_got_verbose = g_quiet_got ? 0 : 1;
    static const char *names[] = {
        "pthread_mutex_init", "pthread_mutex_lock", "pthread_mutex_trylock",
        "pthread_mutex_unlock", "pthread_mutex_destroy",
        "pthread_mutexattr_init", "pthread_mutexattr_destroy",
        "pthread_mutexattr_settype", "pthread_mutexattr_gettype",
        "pthread_mutexattr_setpshared", "pthread_mutexattr_getpshared",
        "pthread_condattr_init", "pthread_condattr_destroy",
        "pthread_condattr_setclock", "pthread_condattr_getclock",
        "pthread_condattr_setpshared",
        "pthread_rwlockattr_init", "pthread_rwlockattr_destroy",
        "pthread_rwlockattr_setpshared",
        "pthread_cond_init", "pthread_cond_wait", "pthread_cond_timedwait",
        "pthread_cond_signal", "pthread_cond_broadcast", "pthread_cond_destroy",
        "pthread_rwlock_init", "pthread_rwlock_rdlock", "pthread_rwlock_wrlock",
        "pthread_rwlock_unlock", "pthread_rwlock_destroy", "pthread_once",
        "__android_log_assert",
        "__android_log_write", "__android_log_buf_write",
        "__android_log_buf_print", "access",
        "stat", "lstat", "fstat", "stat64", "lstat64", "fstat64",
        "statvfs", "statvfs64", "fstatvfs", "fstatvfs64",
        "sysconf", "getrlimit", "setrlimit", "uname",
        "getuid", "geteuid", "getgid", "getegid",
        "setuid", "setgid", "setreuid", "setregid",
        "setresuid", "setresgid", "setgroups", "personality",
        "mount", "umount", "umount2", "unshare", "fs_prepare_dir", "dup3",
        "set_sched_policy", "set_cpuset_policy",
        "fcntl", "fcntl64",
        "getrandom",
        "ashmem_create_region", "ashmem_set_prot_region",
        "ashmem_pin_region", "ashmem_unpin_region",
        "ashmem_valid", "ashmem_get_size_region",
        "_ZdlPv", "_ZdaPv",
        "eventfd", "eventfd_write", "eventfd_read", "read", "write",
        "__connect", "__bind",
        "epoll_create", "epoll_create1", "epoll_ctl", "epoll_wait",
        "epoll_pwait", "close", "clock_gettime", "mallinfo",
        "__android_log_write_log_message",        "mmap", "mmap64", "mprotect",
        "readdir", "readdir64", "opendir", "fdopendir",
        "getsockopt", "setsockopt", "getsockname", "getpeername",
        "socketpair",
        "__gnu_strerror_r", "strerror_r",
        "__cxa_throw", "__cxa_rethrow", "__cxa_pure_virtual",
        "abort",
        "__read_chk", "__pread_chk", "__write_chk",
        "__strncpy_chk2", "__strncpy_chk",
        "capget", "capset",
        "prctl", "madvise",
        "__mmap2", "__cxa_thread_atexit_impl", "__set_tid_address", "__libc_init",
        "__aeabi_read_tp", "__getcpu",
        "syscall", "dlsym",
        "__strlcpy_chk", "__strlcat_chk",
        "sigaction",
        "posix_memalign", "aligned_alloc", "memalign",
        "pthread_create", "pthread_getattr_np",
        "pthread_attr_init", "pthread_attr_destroy",
        "pthread_attr_setstack", "pthread_attr_getstack",
        "pthread_attr_setstacksize", "pthread_attr_getstacksize",
        "pthread_attr_setguardsize", "pthread_attr_getguardsize",
        "pthread_attr_setdetachstate", "pthread_attr_getdetachstate",
        "pthread_attr_setschedparam", "pthread_attr_getschedparam",
        "pthread_attr_setschedpolicy", "pthread_attr_getschedpolicy",
        "android_fdsan_create_owner_tag", "android_fdsan_exchange_owner_tag",
        "android_fdsan_close_with_tag", "android_fdsan_get_owner_tag",
        "android_fdsan_get_tag_type", "android_fdsan_get_tag_value",
        "__open_2", "open", "open64", "openat", "ioctl",
        "rename", "renameat",
        "__loader_dl_iterate_phdr", "__loader_android_dlopen_ext",
        "dl_iterate_phdr", "android_dlopen_ext",
        "dlsym", "__loader_dlsym",
        "dlerror",
        "__loader_android_get_exported_namespace",
        "__loader_android_create_namespace",
        "__loader_android_link_namespaces",
        "__loader_android_init_anonymous_namespace",
        "__loader_android_dlwarning",
        "__loader_android_set_application_target_sdk_version",
        "__loader_android_update_LD_LIBRARY_PATH",
        "getpwuid_r", "getpwnam_r",
    };
    struct pfn tab[256];
    int ntab = 0, i, j;
    void *hc = dlopen("liba11compat.so", RTLD_NOW | RTLD_GLOBAL);
    if (!hc) {
        SAY("GOT: no compat\n");
        return;
    }
    for (i = 0; i < (int)(sizeof(names) / sizeof(names[0])); i++) {
        char alt[64];
        int len = snprintf(alt, sizeof(alt), "a11_%s", names[i]);
        void *fn = (len > 0 && len < (int)sizeof(alt)) ? dlsym(hc, alt) : 0;
        if (!fn)
            fn = dlsym(hc, names[i]);
        if (fn) {
            tab[ntab].name = names[i];
            tab[ntab].fn = fn;
            ntab++;
        }
    }
    for (i = 0; i < g_nmaps; i++) {
        const char *nm = g_maps[i].name;
        int p;
        if (!strstr(nm, ".so"))
            continue;
        if (strstr(nm, "/shim/") || strstr(nm, "/proc/") ||
            strstr(nm, "/usr/"))
            continue;
        {
            Ehdr32 *eh = (Ehdr32 *)g_maps[i].base;
            if (eh->e_ident[0] != 0x7f || eh->e_ident[1] != 'E' ||
                eh->e_ident[4] != 1 || eh->e_phoff > 0x100000 ||
                eh->e_phnum == 0 || eh->e_phnum > 64) {
                if (strstr(nm, "androidfw") || strstr(nm, "libutils"))
                    SAY("GOTBAD bad ELF base\n");
                continue;
            }
        }
        p = patch_module_pthread(g_maps[i].base, tab, ntab);
        SAY("GOT ");
        write(1, nm, strlen(nm));
        say_num(" patched=", p);
    }
    {
        static const char *anchors[] = {
            "libutils.so", "_ZN7android7FileMap6createEPKcixjb",
            "libandroidfw.so", "_ZNK7android9ApkAssets10IsUpToDateEv",
            "libbinder.so", "_ZN7android12ProcessState4selfEv",
        };
        int ai;
        for (ai = 0; ai < (int)(sizeof(anchors) / sizeof(anchors[0])); ai += 2) {
            void *hl = dlopen(anchors[ai], RTLD_NOW);
            void *sym = hl ? dlsym(hl, anchors[ai + 1]) : 0;
            Dl_info di;
            if (sym && dladdr(sym, &di) && di.dli_fbase) {
                int p = patch_module_pthread((unsigned long)di.dli_fbase, tab, ntab);
                SAY("GOT ");
                write(1, anchors[ai], strlen(anchors[ai]));
                say_num(" explicit patched=", p);
            } else {
                SAY("GOT ");
                write(1, anchors[ai], strlen(anchors[ai]));
                SAY(" explicit missing\n");
            }
        }
    }
    {
        void *hs = dlopen("libsigchain.so", RTLD_NOW);
        void *sym = hs ? dlsym(hs, "AddSpecialSignalHandlerFn") : 0;
        Dl_info di;
        if (sym && dladdr(sym, &di) && di.dli_fbase) {
            int p = patch_module_pthread((unsigned long)di.dli_fbase, tab, ntab);
            SAY("GOT libsigchain(explicit)");
            say_num(" patched=", p);
        }
    }
}

/* Patch art::Runtime::Abort(const char*) to print its message argument.
 * Calls to it are direct within libart, so a GOT patch cannot catch them. */
static void patch_thread_started(void *libart)
{
    unsigned char *p = libart
        ? (unsigned char *)dlsym(libart, "_ZN3art6Thread11is_started_E")
        : 0;
    void *page;
    if (!p) {
        SAY("THREADSTARTED: symbol missing\n");
        return;
    }
    page = (void *)((unsigned long)p & ~0xfffUL);
    if (mprotect(page, 0x1000, PROT_READ | PROT_WRITE) != 0) {
        SAY("THREADSTARTED: mprotect failed\n");
        return;
    }
    *p = 1;
    SAY("THREADSTARTED: set\n");
}

static void patch_runtime_abort(void *libart)
{
    unsigned char *fn = (unsigned char *)dlsym(libart, "_ZN3art7Runtime5AbortEPKc");
    extern void a11_runtime_abort(const char *);
    void *repl = (void *)a11_runtime_abort;
    unsigned long addr;
    void *page;
    uint32_t target;

    if (!fn || !repl) {
        SAY("ABORTPATCH: symbols missing\n");
        return;
    }
    addr = (unsigned long)fn;
    target = (uint32_t)(uintptr_t)repl;
    {
        char b[128], *p = b;
        *p++ = 'A'; *p++ = 'P'; *p++ = ' ';
        p = hex32(p, (unsigned long)fn);
        *p++ = ' ';
        p = hex32(p, (unsigned long)repl);
        *p++ = ' ';
        p = hex32(p, addr);
        *p++ = '\n';
        write(2, b, (size_t)(p - b));
    }
    page = (void *)(addr & ~0xfffUL);
    if (mprotect(page, 0x1000, PROT_READ | PROT_WRITE | PROT_EXEC) != 0) {
        SAY("ABORTPATCH: mprotect failed\n");
        return;
    }
    if (addr & 1) {
        /* Thumb: ldr.w pc, [pc, #0]; .word target */
        fn = (unsigned char *)(addr & ~1UL);
        fn[0] = 0xdf; fn[1] = 0xf8; fn[2] = 0x00; fn[3] = 0xf0;
        memcpy(fn + 4, &target, 4);
        __builtin___clear_cache((char *)fn, (char *)fn + 8);
    } else {
        /* ARM: ldr pc, [pc, #-4]; .word target */
        fn = (unsigned char *)addr;
        fn[0] = 0x04; fn[1] = 0xf0; fn[2] = 0x1f; fn[3] = 0xe5;
        memcpy(fn + 4, &target, 4);
        __builtin___clear_cache((char *)fn, (char *)fn + 8);
    }
    mprotect(page, 0x1000, PROT_READ | PROT_EXEC);
    SAY("ABORTPATCH: installed\n");
}

/* QNX libc routes stack-canary failures through a common checker at
 * libc+0x77a24.  Trampoline its entry so the next failure reports the
 * caller (the function whose canary was smashed) instead of a bare SIGABRT. */
extern void a11_stack_chk_fail(const char *);
extern void a11_abort_hook(void);

static void hookcheck(const char *tag);

static int patch_trampoline(unsigned long addr, void *target, const char *tag)
{
    void *page = (void *)(addr & ~0xfffUL);
    unsigned char *fn;
    uint32_t t = (uint32_t)(uintptr_t)target;
    char b[128];
    int n;
    if (mprotect(page, 0x1000, PROT_READ | PROT_WRITE | PROT_EXEC) != 0) {
        SAY("TRAMP: mprotect failed for ");
        SAY(tag);
        SAY("\n");
        return -1;
    }
    fn = (unsigned char *)addr;
    /* ARM: ldr pc, [pc, #-4] ; .word target */
    fn[0] = 0x04; fn[1] = 0xf0; fn[2] = 0x1f; fn[3] = 0xe5;
    memcpy(fn + 4, &t, 4);
    __builtin___clear_cache((char *)fn, (char *)fn + 8);
    mprotect(page, 0x1000, PROT_READ | PROT_EXEC);
    n = snprintf(b, sizeof(b), "TRAMP %s at %lx -> %lx\n", tag, addr,
                 (unsigned long)t);
    if (n > 0)
        write(2, b, (size_t)n);
    return 0;
}

static void patch_stackchk(void)
{
    int i;
    for (i = 0; i < g_nmaps; i++) {
        const char *nm = g_maps[i].name;
        unsigned long base;
        if (!strstr(nm, "libc.so.3") && !strstr(nm, "ldqnx.so.2"))
            continue;
        base = g_maps[i].base;
        patch_trampoline(base + 0x77a24, (void *)a11_stack_chk_fail,
                         "stackchk");
        patch_trampoline(base + 0x326c8, (void *)a11_abort_hook, "abort");
        hookcheck("afterpatch");
        return;
    }
    SAY("STACKCHKPATCH: libc not found\n");
}

/* Print the first words at the two hooked libc entry points so we can tell
 * whether the trampolines survived fork. */
static void hookcheck(const char *tag)
{
    int i;
    for (i = 0; i < g_nmaps; i++) {
        const char *nm = g_maps[i].name;
        unsigned long b;
        char m[160];
        int n;
        if (!strstr(nm, "libc.so.3") && !strstr(nm, "ldqnx.so.2"))
            continue;
        b = g_maps[i].base;
        n = snprintf(m, sizeof(m),
                     "HOOKCHK %s pid=%d base=%lx chk=%08lx abort=%08lx\n",
                     tag, (int)getpid(), b,
                     *(unsigned long *)(b + 0x77a24),
                     *(unsigned long *)(b + 0x326c8));
        if (n > 0)
            write(2, m, (size_t)n);
        return;
    }
}

void ws1_unimpl_c(unsigned *r)
{
    static int done;
    char b[400];
    int n;
    if (done >= 16)
        return;
    done++;
    {
        Dl_info di;
        void *ra = (void *)(unsigned long)r[8];
        const char *fn = "?";
        unsigned long off = 0;
        unsigned code[2] = { 0, 0 };
        if (dladdr(ra, &di) && di.dli_fbase) {
            if (di.dli_fname)
                fn = di.dli_fname;
            off = (unsigned long)((char *)ra - (char *)di.dli_fbase);
        }
        if (ra) {
            memcpy(code, (char *)ra - 8, 8);
        }
        n = snprintf(b, sizeof(b),
                     "WS1UNIMPL#%d lr=%p %s+%lx code=%08x,%08x "
                     "r0=%08x r1=%08x r2=%08x r3=%08x "
                     "r4=%08x r5=%08x r6=%08x r7=%08x\n",
                     done, ra, fn, off, code[0], code[1],
                     r[0], r[1], r[2], r[3],
                     r[4], r[5], r[6], r[7]);
        if (n > 0)
            write(2, b, (size_t)n);
    }
    if (done > 1)
        return;
    n = snprintf(b, sizeof(b),
                 "WS1STK %08x %08x %08x %08x %08x %08x %08x %08x\n",
                 r[9], r[10], r[11], r[12], r[13], r[14], r[15], r[16]);
    if (n > 0)
        write(2, b, (size_t)n);
    {
        unsigned *sp = r + 9;
        int i;
        for (i = 0; i < 96; i++) {
            void *v = (void *)(unsigned long)sp[i];
            Dl_info di;
            if (!v)
                continue;
            if (dladdr(v, &di) && di.dli_fname &&
                strstr(di.dli_fname, "libtmessages")) {
                n = snprintf(b, sizeof(b),
                             "WS1FRAME %d %p %s+%lx\n", i, v,
                             di.dli_fname,
                             (unsigned long)((char *)v - (char *)di.dli_fbase));
                if (n > 0)
                    write(2, b, (size_t)n);
            }
        }
    }
}

__attribute__((naked)) static void ws1_unimpl_hook(void)
{
    __asm__ volatile(
        "push {r0, r1, r2, r3, r4, r5, r6, r7, lr}\n"
        "mov r0, sp\n"
        "bl ws1_unimpl_c\n"
        "pop {r0, r1, r2, r3, r4, r5, r6, r7}\n"
        "pop {lr}\n"
        "movs r0, #0\n"
        "bx lr\n");
}

/* The WS1 libc stubs jump to a one-instruction endless loop when an import
 * has no implementation.  Trampoline it so the missing call is identifiable. */
extern void ws1_unimpl_hook(void);

static void patch_ws1_unimpl(void)
{
    int i;
    for (i = 0; i < g_nmaps; i++) {
        const char *nm = g_maps[i].name;
        unsigned long addr, target;
        void *page;
        unsigned char *fn;
        char b[128];
        int n;
        if (!strstr(nm, "shim/libc.so"))
            continue;
        addr = g_maps[i].base + 0x1bf98;
        target = (unsigned long)(uintptr_t)&ws1_unimpl_hook;
        page = (void *)(addr & ~0xfffUL);
        if (mprotect(page, 0x1000, PROT_READ | PROT_WRITE | PROT_EXEC) != 0) {
            SAY("WS1UNIMPLPATCH: mprotect failed\n");
            return;
        }
        fn = (unsigned char *)addr;
        /* Thumb: ldr.w pc, [pc, #0] ; .word target */
        fn[0] = 0xdf; fn[1] = 0xf8; fn[2] = 0x00; fn[3] = 0xf0;
        memcpy(fn + 4, &target, 4);
        __builtin___clear_cache((char *)fn, (char *)fn + 8);
        mprotect(page, 0x1000, PROT_READ | PROT_EXEC);
        n = snprintf(b, sizeof(b), "WS1UNIMPLPATCH at %lx -> %lx\n",
                     addr, target);
        if (n > 0)
            write(2, b, (size_t)n);
        return;
    }
}

static unsigned long g_ws1_base;

void *ws1_glue_hook(const char *name)
{
    static int shown, in_glue;
    void *fn = 0;
    char b[160];
    int n;
    if (in_glue)
        return 0;
    in_glue = 1;
    if (shown < 5000) {
        n = snprintf(b, sizeof(b), "WS1GLUE name=%s\n",
                     name ? name : "(null)");
        if (n > 0)
            write(2, b, (size_t)n);
        shown++;
    }
    if (name) {
        void *h = dlopen("/proc/boot/libc.so.3", RTLD_NOW);
        if (h)
            fn = dlsym(h, name);
        if (!fn) {
            h = dlopen("/proc/boot/libsocket.so.3", RTLD_NOW);
            if (h)
                fn = dlsym(h, name);
        }
        if (!fn) {
            void *hc = dlopen("liba11compat.so", RTLD_NOW);
            if (hc) {
                char alt[96];
                int al = snprintf(alt, sizeof(alt), "a11_%s", name);
                if (al > 0 && al < (int)sizeof(alt))
                    fn = dlsym(hc, alt);
            }
        }
        if (!fn) {
            n = snprintf(b, sizeof(b), "WS1GLUEMISS name=%s\n", name);
            if (n > 0)
                write(2, b, (size_t)n);
        }
    }
    in_glue = 0;
    return fn;
}

/* ws1_resolve_slot(entry) resolves one slot on first use.  Hook it so any
 * slot that resolves to __ws1_unimplemented is named on the spot. */
static void *g_ws1_resolve_orig;

static void *ws1_resolve_hook(void *ent)
{
    void *r = ((void *(*)(void *))g_ws1_resolve_orig)(ent);
    unsigned long stub = g_ws1_base + 0x1bf98;
    static const char *seen[128];
    static int nseen;
    if (r && ((unsigned long)r & ~1UL) == stub) {
        const char *name = ent ? *(const char **)((char *)ent + 4) : 0;
        int i;
        for (i = 0; i < nseen; i++) {
            if (seen[i] == name)
                break;
        }
        if (i == nseen && nseen < 128) {
            char b[160];
            int n;
            seen[nseen++] = name;
            n = snprintf(b, sizeof(b), "WS1RESOLVESTUB %s\n",
                         name ? name : "(null)");
            if (n > 0)
                write(2, b, (size_t)n);
        }
    }
    return r;
}

static void install_ws1_resolve_hook(void)
{
    int i;
    if (g_ws1_resolve_orig)
        return;
    for (i = 0; i < g_nmaps; i++) {
        unsigned long addr;
        void *tr;
        char b[128];
        int n;
        if (!strstr(g_maps[i].name, "shim/libc.so"))
            continue;
        g_ws1_base = g_maps[i].base;
        addr = g_ws1_base + 0x1bf9a;   /* ws1_resolve_slot */
        tr = a11_patch_thumb_entry(addr, (void *)ws1_resolve_hook);
        if (tr)
            g_ws1_resolve_orig = (void *)((unsigned long)tr | 1UL);
        n = snprintf(b, sizeof(b), "WS1RESOLVEPATCH at %lx -> %p\n",
                     addr, tr);
        if (n > 0)
            write(2, b, (size_t)n);
        return;
    }
}

struct ws1_slot_lite {
    void **ptr;
    const char *name;
    int kind;
    void **direct;
};
static struct ws1_slot_lite *g_slot_tab;
static unsigned g_slot_n;

static void ws1_scan_stub_slots(void)
{
    static unsigned char seen[4096];
    unsigned long stub;
    unsigned i;
    if (!g_slot_tab || !g_ws1_base || !g_slot_n)
        return;
    stub = g_ws1_base + 0x1bf98;
    for (i = 0; i < g_slot_n && i < 4096; i++) {
        unsigned long cur;
        if (seen[i] || !g_slot_tab[i].ptr || !*g_slot_tab[i].ptr)
            continue;
        cur = (unsigned long)*g_slot_tab[i].ptr;
        if ((cur & ~1UL) != stub)
            continue;
        seen[i] = 1;
        {
            char b[160];
            int k = snprintf(b, sizeof(b), "WS1STUCKSLOT %s\n",
                             g_slot_tab[i].name ? g_slot_tab[i].name : "?");
            if (k > 0)
                write(2, b, (size_t)k);
        }
    }
}

static void clear_ws1_stub_slots(void)
{
    void *hshim = dlopen(A11_HOME_PATH("shim/libc.so"), RTLD_NOW);
    unsigned *nslots;
    struct ws1_slot_lite *slots;
    unsigned long stub;
    unsigned i;
    int n = 0;
    if (!g_ws1_base || !hshim)
        return;
    nslots = (unsigned *)dlsym(hshim, "ws1_nslots");
    slots = (struct ws1_slot_lite *)dlsym(hshim, "ws1_slots");
    if (!nslots || !slots)
        return;
    stub = g_ws1_base + 0x1bf98;
    for (i = 0; i < *nslots && i < 4096 && n < 40; i++) {
        unsigned long cur;
        if (!slots[i].ptr || !*slots[i].ptr)
            continue;
        cur = (unsigned long)*slots[i].ptr;
        if ((cur & ~1UL) != stub)
            continue;
        *slots[i].ptr = 0;
        {
            char b[160];
            int k = snprintf(b, sizeof(b), "WS1CLEARSTUB %s\n",
                             slots[i].name ? slots[i].name : "?");
            if (k > 0)
                write(2, b, (size_t)k);
            n++;
        }
    }
}

static void *ws1_slot_scan_thread(void *a)
{
    unsigned *nslots = 0;
    struct ws1_slot_lite *slots = 0;
    void *hshim;
    int seen[4096];
    int iter, i;
    (void)a;
    memset(seen, 0, sizeof(seen));
    hshim = dlopen(A11_HOME_PATH("shim/libc.so"), RTLD_NOW);
    if (hshim) {
        nslots = (unsigned *)dlsym(hshim, "ws1_nslots");
        slots = (struct ws1_slot_lite *)dlsym(hshim, "ws1_slots");
    }
    if (!nslots || !slots)
        return 0;
    for (iter = 0; iter < 60; iter++) {
        unsigned long stub;
        sleep(3);
        if (!g_ws1_base)
            continue;
        stub = g_ws1_base + 0x1bf98;
        for (i = 0; i < (int)*nslots && i < 4096; i++) {
            unsigned long cur;
            if (seen[i] || !slots[i].ptr || !*slots[i].ptr)
                continue;
            cur = (unsigned long)*slots[i].ptr;
            if ((cur & ~1UL) != stub)
                continue;
            seen[i] = 1;
            {
                char b[160];
                int k = snprintf(b, sizeof(b), "WS1LATESLOT %s\n",
                                 slots[i].name ? slots[i].name : "?");
                if (k > 0)
                    write(2, b, (size_t)k);
            }
        }
    }
    return 0;
}

static void patch_ws1_glue(void)
{
    int i;
    for (i = 0; i < g_nmaps; i++) {
        unsigned long addr, target;
        void *page;
        unsigned char *fn;
        char b[128];
        int n;
        if (!strstr(g_maps[i].name, "shim/libc.so"))
            continue;
        g_ws1_base = g_maps[i].base;
        addr = g_ws1_base + 0x1c85c;   /* ws1_lookup_glue */
        target = (unsigned long)(uintptr_t)&ws1_glue_hook;
        page = (void *)(addr & ~0xfffUL);
        if (mprotect(page, 0x1000, PROT_READ | PROT_WRITE | PROT_EXEC) != 0) {
            SAY("WS1GLUEPATCH: mprotect failed\n");
            return;
        }
        fn = (unsigned char *)addr;
        fn[0] = 0xdf; fn[1] = 0xf8; fn[2] = 0x00; fn[3] = 0xf0;
        memcpy(fn + 4, &target, 4);
        __builtin___clear_cache((char *)fn, (char *)fn + 8);
        mprotect(page, 0x1000, PROT_READ | PROT_EXEC);
        n = snprintf(b, sizeof(b), "WS1GLUEPATCH at %lx -> %lx\n",
                     addr, target);
        if (n > 0)
            write(2, b, (size_t)n);
        return;
    }
}

static int raw_qnx_sigaction(int sig, const struct sigaction *act,
                             struct sigaction *old)
{
    static int (*qsa)(int, const struct sigaction *, struct sigaction *);
    if (!qsa) {
        void *h = dlopen("libc.so.3", RTLD_NOW);
        qsa = h ? (int (*)(int, const struct sigaction *,
                           struct sigaction *))dlsym(h, "sigaction") : 0;
    }
    return qsa ? qsa(sig, act, old) : -1;
}

static void install_fault_handlers(void)
{
    struct sigaction sa;
    memset(&sa, 0, sizeof(sa));
    sa.sa_sigaction = safe_sample;
    sa.sa_flags = SA_SIGINFO;
    sigemptyset(&sa.sa_mask);
    /* The probe is compiled against the QNX headers, so these are QNX signal
     * numbers.  Installing through the bionic-number-translating
     * a11_sigaction() would put SIGBUS(10) on SIGUSR1(16). */
    raw_qnx_sigaction(SIGSEGV, &sa, 0);
    raw_qnx_sigaction(SIGBUS, &sa, 0);
    raw_qnx_sigaction(SIGILL, &sa, 0);
    raw_qnx_sigaction(SIGSYS, &sa, 0);
    if (!getenv("A11_GDB"))
        raw_qnx_sigaction(SIGABRT, &sa, 0);
}

static void patch_fault_manager(void *libart)
{
    unsigned char *fn = (unsigned char *)dlsym(libart, "_ZN3art12FaultManager4InitEv");
    extern int a11_fault_init(void);
    void *repl = (void *)a11_fault_init;
    unsigned long addr;
    void *page;
    uint32_t target;

    if (!fn) {
        SAY("FAULTPATCH: symbol missing\n");
        return;
    }
    addr = (unsigned long)fn;
    target = (uint32_t)(uintptr_t)repl;
    page = (void *)(addr & ~0xfffUL);
    if (mprotect(page, 0x1000, PROT_READ | PROT_WRITE | PROT_EXEC) != 0) {
        SAY("FAULTPATCH: mprotect failed\n");
        return;
    }
    if (addr & 1) {
        fn = (unsigned char *)(addr & ~1UL);
        fn[0] = 0xdf; fn[1] = 0xf8; fn[2] = 0x00; fn[3] = 0xf0;
        memcpy(fn + 4, &target, 4);
        __builtin___clear_cache((char *)fn, (char *)fn + 8);
    } else {
        fn = (unsigned char *)addr;
        fn[0] = 0x04; fn[1] = 0xf0; fn[2] = 0x1f; fn[3] = 0xe5;
        memcpy(fn + 4, &target, 4);
        __builtin___clear_cache((char *)fn, (char *)fn + 8);
    }
    mprotect(page, 0x1000, PROT_READ | PROT_EXEC);
    SAY("FAULTPATCH: installed\n");
}

/* Neutralize a debug-only consistency check by making it return immediately. */
static void patch_noop_symbol(void *handle, const char *name, const char *tag)
{
    unsigned char *fn = (unsigned char *)dlsym(handle, name);
    unsigned long addr;
    void *page;
    if (!fn) {
        SAY(tag);
        SAY(": missing\n");
        return;
    }
    addr = (unsigned long)fn;
    page = (void *)(addr & ~0xfffUL);
    if (mprotect(page, 0x1000, PROT_READ | PROT_WRITE | PROT_EXEC) != 0) {
        SAY(tag);
        SAY(": mprotect failed\n");
        return;
    }
    if (addr & 1) {
        *(unsigned short *)(addr & ~1UL) = 0x4770;   /* bx lr */
        __builtin___clear_cache((char *)(addr & ~1UL), (char *)(addr & ~1UL) + 2);
    } else {
        *(unsigned int *)addr = 0xe12fff1e;          /* bx lr */
        __builtin___clear_cache((char *)addr, (char *)addr + 4);
    }
    mprotect(page, 0x1000, PROT_READ | PROT_EXEC);
    SAY(tag);
    SAY(": patched\n");
}

/* ---- libart bionic-TLS code patch ----
 * ART reads Thread::Current() from bionic TLS via TPIDRURO, which is
 * kernel-owned and reads a tiny thread id on QNX.  Patch each read to a BL
 * into a per-register stub in a private executable page mapped near libart.
 * The stub calls a shared helper that returns the calling thread's bionic TLS
 * block (stored in QNX's reserved TLS field 0x38), then moves it into the
 * original register and returns.  push/pop keep the caller's LR intact, so
 * even leaf-function sites are safe.
 */
extern void a11_install_tls(void);
extern void *a11_current_tls(void);

static unsigned long g_tls_leaf_sites[] = {
    0x12a410, 0x178800, 0x198dda, 0x1df5a6, 0x218d58, 0x238520,
    0x25ea06, 0x29b6a8, 0x40a7a6, 0x414290, 0x456bb2, 0x45879c,
    0x466ab2, 0x49bdd6, 0x49be18, 0x49be58, 0x4a9882, 0x4d9bce,
};

static int is_leaf_site(unsigned long off)
{
    unsigned i;
    for (i = 0; i < sizeof(g_tls_leaf_sites) / sizeof(g_tls_leaf_sites[0]); i++)
        if (g_tls_leaf_sites[i] == off)
            return 1;
    return 0;
}

static unsigned encode_bl(unsigned long from, unsigned long to)
{
    long off = (long)to - (long)(from + 4);
    unsigned imm = (unsigned)off & 0x1ffffff;
    unsigned s = (imm >> 24) & 1;
    unsigned i1 = (imm >> 23) & 1;
    unsigned i2 = (imm >> 22) & 1;
    unsigned imm10 = (imm >> 12) & 0x3ff;
    unsigned imm11 = (imm >> 1) & 0x7ff;
    unsigned j1 = ((~i1) ^ s) & 1;
    unsigned j2 = ((~i2) ^ s) & 1;
    unsigned hw1 = 0xf000 | (s << 10) | imm10;
    unsigned hw2 = 0xd000 | (j1 << 13) | (j2 << 11) | imm11;
    return hw1 | (hw2 << 16);
}

static unsigned encode_b(unsigned long from, unsigned long to)
{
    long off = (long)to - (long)(from + 4);
    unsigned imm = (unsigned)off & 0x1ffffff;
    unsigned s = (imm >> 24) & 1;
    unsigned i1 = (imm >> 23) & 1;
    unsigned i2 = (imm >> 22) & 1;
    unsigned imm10 = (imm >> 12) & 0x3ff;
    unsigned imm11 = (imm >> 1) & 0x7ff;
    unsigned j1 = ((~i1) ^ s) & 1;
    unsigned j2 = ((~i2) ^ s) & 1;
    unsigned hw1 = 0xf000 | (s << 10) | imm10;
    unsigned hw2 = 0x9000 | (j1 << 13) | (j2 << 11) | imm11;
    return hw1 | (hw2 << 16);
}

/* ---- DoCall entry hook ----
 * Records the true argument registers of the last invocations so that the
 * fault context can be compared with what mterp/the switch interpreter
 * actually passed. */
void a11_docall_log(unsigned *r)
{
    int i = g_dc_n++ & 63;
    unsigned frame = r[2];
    unsigned inst = r[3];
    g_last_method = r[0];
    g_last_self = r[1];
    g_last_inst = r[3];
    if (!getenv("A11_DCALL"))
        return;
    unsigned esp = (unsigned)(unsigned long)r + 56;
    g_dc[i].method = r[0];
    g_dc[i].self = r[1];
    g_dc[i].frame = frame;
    g_dc[i].inst = inst;
    g_dc[i].idata = r[14] & 0xffff;
    g_dc[i].result = r[15];
    g_dc[i].fmethod = 0;
    g_dc[i].code0 = 0;
    if (frame >= esp - 0x40000UL && frame < esp + 0x40000UL &&
        (frame & 3) == 0)
        g_dc[i].fmethod = *(unsigned *)(frame + 4);
    if (inst >= 0x1000 && inst < 0x80000000UL && (inst & 1) == 0)
        g_dc[i].code0 = *(unsigned short *)inst;
    if (g_dc_n <= 2) {
        char b[384];
        unsigned meth = r[0];
        unsigned mc = 0, mf = 0, mi = 0;
        unsigned u0 = 0, u1 = 0, u2 = 0, u3 = 0;
        unsigned esp = (unsigned)(unsigned long)r + 56;
        int n;
        if (meth >= 0x1000 && meth < 0x80000000UL && (meth & 3) == 0) {
            mc = *(unsigned *)meth;
            mf = *(unsigned *)(meth + 4);
            mi = *(unsigned *)(meth + 8);
        }
        if (inst >= 0x1000 && inst < 0x80000000UL && (inst & 1) == 0 &&
            inst > esp - 0x40000000UL) {
            unsigned short *h = (unsigned short *)inst;
            u0 = h[0]; u1 = h[1]; u2 = h[2]; u3 = h[3];
        }
        n = snprintf(b, sizeof(b),
                     "DCALL %d meth=%x class=%x flags=%x dexidx=%x idata=%x code=%x %x %x %x frame=%x fmeth=%x\n",
                     g_dc_n, meth, mc, mf, mi, r[14] & 0xffff, u0, u1, u2,
                     u3, frame, g_dc[i].fmethod);
        if (n > 0)
            write(2, b, (size_t)n);
    }
}

/* Diagnostic: disable the String.<init> argument-shift path in DoCall so we
 * can tell whether it is being entered wrongly.  Patches the `bne.w` at
 * DoCall<false,false>+0x1a8 (0x238864). */
static void patch_nop_string_shift(void *handle)
{
    unsigned char *fn = (unsigned char *)dlsym(handle,
        "_ZN3art11interpreter6DoCallILb0ELb0EEEbPNS_9ArtMethodEPNS_6ThreadERNS_11ShadowFrameEPKNS_11InstructionEtPNS_6JValueE");
    unsigned char *p;
    void *page;
    if (!fn) {
        SAY("STRSHIFT: missing\n");
        return;
    }
    p = (unsigned char *)((unsigned long)fn & ~1UL) + 0x1a8;
    if (p[0] != 0x40 || p[1] != 0xf0 || p[2] != 0x0c || p[3] != 0x81) {
        say_num("STRSHIFT: unexpected ", (int)(p[2] | (p[3] << 8)));
        return;
    }
    page = (void *)((unsigned long)p & ~0xfffUL);
    if (mprotect(page, 0x1000, PROT_READ | PROT_WRITE | PROT_EXEC) != 0) {
        SAY("STRSHIFT: mprotect failed\n");
        return;
    }
    p[0] = 0xbf; p[1] = 0x00; p[2] = 0xbf; p[3] = 0x00;
    __builtin___clear_cache((char *)p, (char *)p + 4);
    mprotect(page, 0x1000, PROT_READ | PROT_EXEC);
    SAY("STRSHIFT: nop-string-shift\n");
}

/* Diagnostic/bring-up: skip the read-barrier Mark call in DoCall
 * (0x23875e: beq -> b).  No GC is running during startup. */
static void patch_skip_readbarrier(void *handle)
{
    unsigned char *fn = (unsigned char *)dlsym(handle,
        "_ZN3art11interpreter6DoCallILb0ELb0EEEbPNS_9ArtMethodEPNS_6ThreadERNS_11ShadowFrameEPKNS_11InstructionEtPNS_6JValueE");
    unsigned char *p;
    void *page;
    if (!fn) {
        SAY("RBPATCH: missing\n");
        return;
    }
    p = (unsigned char *)((unsigned long)fn & ~1UL) + 0xa2;
    if (p[0] != 0x03 || p[1] != 0xd0) {
        say_num("RBPATCH: unexpected ", (int)(p[0] | (p[1] << 8)));
        return;
    }
    page = (void *)((unsigned long)p & ~0xfffUL);
    if (mprotect(page, 0x1000, PROT_READ | PROT_WRITE | PROT_EXEC) != 0) {
        SAY("RBPATCH: mprotect failed\n");
        return;
    }
    p[1] = 0xe0;
    __builtin___clear_cache((char *)p, (char *)p + 2);
    mprotect(page, 0x1000, PROT_READ | PROT_EXEC);
    SAY("RBPATCH: skip-mark\n");
}

static void clear_new_handler(void)
{
    int i;
    for (i = 0; i < g_nmaps; i++) {
        if (strstr(g_maps[i].name, "libc++.so")) {
            unsigned long bb = g_maps[i].base;
            unsigned *ph = (unsigned *)(bb + 0x77520);
            unsigned old = *ph;
            *ph = 0;
            say_num("NEWHANDLER: old=", (int)old);
            return;
        }
    }
    SAY("NEWHANDLER: libc++ not found\n");
}

/* Bring-up: bypass DoCall's stack canary check.  The canary is being
 * clobbered by a write that appears to land just past the dynamic
 * ShadowFrame, but the frame locals themselves may still be usable. */
static void patch_skip_canary(void *handle)
{
    unsigned char *fn = (unsigned char *)dlsym(handle,
        "_ZN3art11interpreter6DoCallILb0ELb0EEEbPNS_9ArtMethodEPNS_6ThreadERNS_11ShadowFrameEPKNS_11InstructionEtPNS_6JValueE");
    unsigned char *p;
    void *page;
    if (!fn) {
        SAY("CANARY: missing\n");
        return;
    }
    p = (unsigned char *)((unsigned long)fn & ~1UL) + 0x36c;
    if (p[0] != 0x08 || p[1] != 0x1a) {
        say_num("CANARY: unexpected ", (int)(p[0] | (p[1] << 8)));
        return;
    }
    page = (void *)((unsigned long)p & ~0xfffUL);
    if (mprotect(page, 0x1000, PROT_READ | PROT_WRITE | PROT_EXEC) != 0) {
        SAY("CANARY: mprotect failed\n");
        return;
    }
    p[0] = 0x00;
    p[1] = 0x20;   /* movs r0, #0 -> Z=1, take the restore path */
    __builtin___clear_cache((char *)p, (char *)p + 2);
    mprotect(page, 0x1000, PROT_READ | PROT_EXEC);
    SAY("CANARY: check bypassed\n");
}

/* Bring-up: bypass JNI_CreateJavaVM's stack-canary check (the same kind of
 * false positive seen in DoCall).  0x29b53a is `subs r0,r1,r0`; make it
 * `movs r0,#0` so the epilogue's `it eq` block runs. */
static void patch_skip_jni_canary(void *handle)
{
    unsigned char *fn = (unsigned char *)dlsym(handle, "JNI_CreateJavaVM");
    unsigned char *p;
    void *page;
    if (!fn) {
        SAY("JNICANARY: missing\n");
        return;
    }
    p = (unsigned char *)((unsigned long)fn & ~1UL) + 0x2ee;
    if (p[0] != 0x08 || p[1] != 0x1a) {
        say_num("JNICANARY: unexpected ", (int)(p[0] | (p[1] << 8)));
        return;
    }
    page = (void *)((unsigned long)p & ~0xfffUL);
    if (mprotect(page, 0x1000, PROT_READ | PROT_WRITE | PROT_EXEC) != 0) {
        SAY("JNICANARY: mprotect failed\n");
        return;
    }
    p[0] = 0x00;
    p[1] = 0x20;
    __builtin___clear_cache((char *)p, (char *)p + 2);
    mprotect(page, 0x1000, PROT_READ | PROT_EXEC);
    SAY("JNICANARY: bypassed\n");
}

/* ---- ClassLinker::DefineClass serialization ----
 * Two threads defining the same class concurrently trip
 * CHECK(ClassStatus::kNotReady == klass->GetStatus()) in SetupClass (and,
 * with this pthread emulation, can hand a bogus Monitor to Monitor::Lock).
 * Patch the function entry with a branch to a C hook that takes a recursive
 * process-global lock, calls a tiny body trampoline that replays the original
 * prologue and jumps into the real body, then unlocks. */
extern void a11_defineclass_lock(void);
extern void a11_defineclass_unlock(void);

static void *map_near_libart(unsigned long base);
static void patch_surface_create(void *rt_handle);
static void fix_art_got_slots(void);
static void ensure_flat_stubs(void);

typedef int (*a11_define_fn)(void *, const char *, unsigned int, void *,
                             const void *, const void *);
static a11_define_fn g_define_body;

int a11_defineclass_hook(void *self, const char *descriptor, unsigned int hash,
                         void *loader, const void *dex, const void *def)
{
    int r;
    a11_defineclass_lock();
    r = g_define_body(self, descriptor, hash, loader, dex, def);
    a11_defineclass_unlock();
    return r;
}

static void install_defineclass_lock(void *handle)
{
    void *fn = dlsym(handle, "JNI_CreateJavaVM");
    Dl_info di;
    unsigned long entry, base, target;
    unsigned char *tramp;
    void *page;
    char b[128];
    int n;
    if (!fn || !dladdr(fn, &di) || !di.dli_fbase) {
        SAY("DCLOCK: no libart base\n");
        return;
    }
    base = (unsigned long)di.dli_fbase;
    /* WS1 dlsym only resolves the original symbol set, so use the known
     * offset of ClassLinker::DefineClass in this libart build. */
    entry = (base + 0x14a084) & ~1UL;
    if (*(unsigned int *)entry != 0x4ff0e92d) {
        n = snprintf(b, sizeof(b), "DCLOCK: unexpected prologue %08x\n",
                     *(unsigned int *)entry);
        if (n > 0)
            write(2, b, (size_t)n);
        return;
    }
    load_maps();
    tramp = (unsigned char *)map_near_libart(base);
    if (!tramp) {
        SAY("DCLOCK: no code page\n");
        return;
    }
    *(unsigned int *)(tramp + 0) = 0x4ff0e92d;   /* push.w {r4-r11, lr} */
    *(unsigned int *)(tramp + 4) = encode_b((unsigned long)(tramp + 4),
                                            (entry + 4) & ~1UL);
    __builtin___clear_cache((char *)tramp, (char *)tramp + 8);
    g_define_body = (a11_define_fn)((unsigned long)tramp | 1UL);
    target = (unsigned long)(uintptr_t)&a11_defineclass_hook;
    page = (void *)(entry & ~0xfffUL);
    if (mprotect(page, 0x1000, PROT_READ | PROT_WRITE | PROT_EXEC) != 0) {
        SAY("DCLOCK: mprotect failed\n");
        return;
    }
    *(unsigned int *)entry = encode_b(entry, target & ~1UL);
    __builtin___clear_cache((char *)entry, (char *)entry + 4);
    mprotect(page, 0x1000, PROT_READ | PROT_EXEC);
    n = snprintf(b, sizeof(b), "DCLOCK: entry=%lx body=%p hook=%lx\n",
                 entry, tramp, target);
    if (n > 0)
        write(2, b, (size_t)n);
}

/* ---- ClassLinker::SetupClass entry probe ----
 * SetupClass is called with a freshly allocated class (status kNotReady).
 * A CHECK_EQ(kNotReady, klass->GetStatus()) failure means the class object
 * already carries a status such as kResolving (6), i.e. the class was
 * allocated by Class::CopyOf or the handle is wrong.  This trampoline runs
 * before the prologue and logs the class pointer, the packed status word,
 * the object lock word and the dex class index whenever the status is not
 * kNotReady.  The stub lives in a page mapped near libart so the patched
 * entry can reach it with a 16-bit-range Thumb branch; the far C hook is
 * reached with a full 32-bit blx. */

extern int a11_anon_contains(unsigned long start, unsigned long end);

static int sc_range_known(unsigned long start, unsigned long end)
{
    int i;
    if (a11_anon_contains(start, end))
        return 1;
    for (i = 0; i < g_nmaps; i++) {
        if (g_maps[i].start <= start && end <= g_maps[i].end)
            return 1;
    }
    return 0;
}

void a11_setup_probe(void *self, void *dex, void *def, void *handle)
{
    static int calls;
    unsigned long kh = (unsigned long)handle;
    void *klass;
    unsigned int raw, st, lock;
    char b[256];
    int n;
    calls++;
    fix_art_got_slots();
    if (calls == 4000 && g_ibj_entry) {
        char cb[96];
        int ck = snprintf(cb, sizeof(cb), "IBJCHK n=%d entry=%08x\n",
                          calls, *(unsigned int *)g_ibj_entry);
        if (ck > 0)
            write(2, cb, (size_t)ck);
    }
    if (kh < 0x1000 || kh >= 0x80000000UL || (kh & 3)) {
        n = snprintf(b, sizeof(b), "SCPROBE bad handle=%lx n=%d\n", kh, calls);
        if (n > 0)
            write(2, b, (size_t)n);
        return;
    }
    klass = *(void **)kh;
    if (!klass || ((unsigned long)klass & 3) ||
        (unsigned long)klass >= 0x80000000UL) {
        n = snprintf(b, sizeof(b),
                     "SCPROBE bad klass=%p handle=%lx n=%d\n",
                     klass, kh, calls);
        if (n > 0)
            write(2, b, (size_t)n);
        return;
    }
    if (!sc_range_known((unsigned long)klass,
                        (unsigned long)klass + 0x78)) {
        static int unread_logged;
        if (unread_logged < 5) {
            n = snprintf(b, sizeof(b),
                         "SCPROBE unreadable klass=%p handle=%lx n=%d\n",
                         klass, kh, calls);
            if (n > 0)
                write(2, b, (size_t)n);
            unread_logged++;
        }
        return;
    }
    raw = *(unsigned int *)((char *)klass + 0x70);
    st = raw >> 28;
    if (st == 0) {
        if (calls == 1) {
            n = snprintf(b, sizeof(b),
                         "SCPROBE first klass=%p st=0 raw=%08x def=%p\n",
                         klass, raw, def);
            if (n > 0)
                write(2, b, (size_t)n);
        }
        return;
    }
    lock = *(unsigned int *)((char *)klass + 4);
    n = snprintf(b, sizeof(b),
                 "SCPROBE pid=%d tid=%d n=%d kh=%p klass=%p st=%u raw=%08x "
                 "lock=%08x klk=%p cidx=%04x acc=%08x def=%p dex=%p\n",
                 (int)getpid(), (int)gettid(), calls, (void *)kh, klass,
                 st, raw, lock, *(void **)klass,
                 def ? (unsigned)*(unsigned short *)def : 0,
                 def ? *(unsigned int *)((char *)def + 4) : 0,
                 def, dex);
    if (n > 0) {
        int fd;
        write(2, b, (size_t)n);
        fd = open(A11_RUN_PATH("scbad.txt"),
                  O_WRONLY | O_CREAT | O_APPEND, 0644);
        if (fd >= 0) {
            write(fd, b, (size_t)n);
            close(fd);
        }
        {
            const char *cp = getenv("A11_SC_PAUSE");
            if (cp && cp[0] == '1') {
                int i;
                for (i = 0; i < 900; i++)
                    sleep(1);
            }
        }
    }
}

static unsigned char *g_sc_page;

static void install_setupclass_probe(void *handle)
{
    /* push {r0-r3,r12,lr}; ldr r12,[pc,#0x14]; blx r12; nop;
     * pop {r0-r3,r12,lr}; push {r4-r11,lr}; ldr r12,[pc,#8]; bx r12;
     * nop; .word hook; .word entry+4|1
     * (literals live after the final bx, so they are never executed) */
    static const unsigned char proto[0x24] = {
        0x2d, 0xe9, 0x0f, 0x50, 0xdf, 0xf8, 0x14, 0xc0,
        0xe0, 0x47, 0x00, 0xbf, 0xbd, 0xe8, 0x0f, 0x50,
        0x2d, 0xe9, 0xf0, 0x4f, 0xdf, 0xf8, 0x08, 0xc0,
        0x60, 0x47, 0x00, 0xbf, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00,
    };
    unsigned char buf[0x24];
    void *fn = dlsym(handle, "JNI_CreateJavaVM");
    Dl_info di;
    unsigned long entry, base;
    unsigned char *page;
    char b[160];
    int n;
    if (!fn || !dladdr(fn, &di) || !di.dli_fbase) {
        SAY("SCPROBE: no libart base\n");
        return;
    }
    base = (unsigned long)di.dli_fbase;
    g_libart_base = base;
    entry = (base + 0x14c73c) & ~1UL;
    if (*(unsigned int *)entry != 0x4ff0e92d) {
        n = snprintf(b, sizeof(b), "SCPROBE: unexpected prologue %08x\n",
                     *(unsigned int *)entry);
        if (n > 0)
            write(2, b, (size_t)n);
        return;
    }
    load_maps();
    page = (unsigned char *)map_near_libart(base);
    if (!page) {
        SAY("SCPROBE: no code page\n");
        return;
    }
    g_sc_page = page;
    memcpy(buf, proto, sizeof(buf));
    *(unsigned int *)(buf + 0x1c) =
        (unsigned int)(uintptr_t)&a11_setup_probe;
    *(unsigned int *)(buf + 0x20) = (unsigned int)(entry + 4) | 1u;
    memcpy(page, buf, sizeof(buf));
    __builtin___clear_cache((char *)page, (char *)page + sizeof(buf));
    {
        void *pg = (void *)(entry & ~0xfffUL);
        if (mprotect(pg, 0x1000, PROT_READ | PROT_WRITE | PROT_EXEC) != 0) {
            SAY("SCPROBE: mprotect failed\n");
            return;
        }
        *(unsigned int *)entry = encode_b(entry, (unsigned long)page);
        __builtin___clear_cache((char *)entry, (char *)entry + 4);
        mprotect(pg, 0x1000, PROT_READ | PROT_EXEC);
    }
    n = snprintf(b, sizeof(b), "SCPROBE installed entry=%lx stub=%p hook=%p\n",
                 entry, page, (void *)&a11_setup_probe);
    if (n > 0)
        write(2, b, (size_t)n);
}

/* ---- libartbase zeroing hooks ----
 * ART is built with kMadviseZeroes=true: ZeroAndReleasePages() and
 * MemMap::MadviseDontNeedAndZero() skip their memset and expect
 * madvise(MADV_DONTNEED) to make the pages read back as zero.  QNX treats
 * madvise as a hint, so region-space pages recycled by the concurrent
 * copying GC keep stale bytes.  Class::InitializeClassVisitor() does not
 * initialize status_, so the next class allocated in a recycled region can
 * read an old string as its status and trip
 * CHECK_EQ(kNotReady, klass->GetStatus()).  Replace both functions with
 * the memset ART would have done if kMadviseZeroes were false. */

/* Place a "call hook and return" Thumb stub at an arbitrary aligned slot. */
static void make_flat_stub(unsigned char *slot, void *hook)
{
    static const unsigned char proto[0x18] = {
        0x2d, 0xe9, 0x0f, 0x50, 0xdf, 0xf8, 0x0c, 0xc0,
        0xe0, 0x47, 0x00, 0xbf, 0xbd, 0xe8, 0x0f, 0x50,
        0x70, 0x47, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    };
    memcpy(slot, proto, sizeof(proto));
    *(unsigned int *)(slot + 0x14) = (unsigned int)(uintptr_t)hook;
    __builtin___clear_cache((char *)slot, (char *)slot + sizeof(proto));
}

/* Overwrite an ARM PLT veneer with an absolute movw/movt/bx jump.  The
 * veneers are 16-byte slots and the callers reach them with BLX, so ARM
 * encodings are required.  This bypasses lazy binding entirely. */
static void patch_plt_veneer(unsigned long vaddr, unsigned long target)
{
    unsigned int *p = (unsigned int *)(g_libart_base + vaddr);
    unsigned int lo = (unsigned int)target & 0xffffu;
    unsigned int hi = (unsigned int)(target >> 16) & 0xffffu;
    unsigned int w0 = 0xE300C000u | ((lo >> 12) << 16) | (lo & 0xfffu);
    unsigned int w1 = 0xE340C000u | ((hi >> 12) << 16) | (hi & 0xfffu);
    unsigned int w2 = 0xE12FFF1Cu;              /* bx ip */
    char b[96];
    int n;
    if (!g_libart_base)
        return;
    if (p[0] == w0 && p[1] == w1 && p[2] == w2)
        return;
    if (mprotect((void *)((unsigned long)p & ~0xfffUL), 0x1000,
                 PROT_READ | PROT_WRITE | PROT_EXEC) != 0)
        return;
    p[0] = w0;
    p[1] = w1;
    p[2] = w2;
    __builtin___clear_cache((char *)p, (char *)p + 12);
    mprotect((void *)((unsigned long)p & ~0xfffUL), 0x1000,
             PROT_READ | PROT_EXEC);
    n = snprintf(b, sizeof(b), "PLTFIX vaddr=%lx target=%lx\n",
                 vaddr, target);
    if (n > 0)
        write(2, b, (size_t)n);
}

/* The WS1 loader can re-resolve libart's lazy PLT slots when more stub
 * libraries are loaded after fork.  ZeroAndReleasePages was observed
 * resolving to the module placed immediately after our anonymous stub page
 * (stub + 0x20000).  Pin both libartbase slots to the real entries and,
 * more importantly, bypass the GOT by rewriting the PLT veneers. */
static void fix_art_got_slots(void)
{
    unsigned int zv, mv;
    volatile unsigned int *z, *m;
    if (!g_libart_base || !g_libartbase_base)
        return;
    zv = (unsigned int)(g_libartbase_base + 0x1dda0) | 1u;
    mv = (unsigned int)(g_libartbase_base + 0x1ce14) | 1u;
    z = (volatile unsigned int *)(g_libart_base + 0x506458);
    m = (volatile unsigned int *)(g_libart_base + 0x506294);
    if (*z != zv) {
        *z = zv;
        SAY("ZRPGOT: fixed libart slot\n");
    }
    if (*m != mv) {
        *m = mv;
        SAY("MDNZGOT: fixed libart slot\n");
    }
    patch_plt_veneer(0x4fc1d0,
                     ((g_zrp_stub ? g_zrp_stub :
                       g_libartbase_base + 0x1dda0) | 1u));
    patch_plt_veneer(0x4fbac0,
                     ((g_mdnz_stub ? g_mdnz_stub :
                       g_libartbase_base + 0x1ce14) | 1u));
}

void a11_zrp_hook(void *addr, unsigned int len)
{
    ensure_flat_stubs();
    fix_art_got_slots();
    static int logged;
    if (!addr || !len)
        return;
    if (logged < 8) {
        char b[96];
        int n = snprintf(b, sizeof(b), "ZRPZ addr=%p len=%x\n", addr, len);
        if (n > 0)
            write(2, b, (size_t)n);
        logged++;
    }
    if (len > 0x4000000u) {
        SAY("ZRPZ: refusing huge len\n");
        return;
    }
    memset(addr, 0, len);
}

void a11_mdnz_hook(void *self)
{
    ensure_flat_stubs();
    fix_art_got_slots();
    char *p = (char *)self;
    void *base;
    unsigned int size;
    static int logged;
    if (!p)
        return;
    base = *(void **)(p + 0x14);
    size = *(unsigned int *)(p + 0x18);
    if (logged < 8) {
        char b[112];
        int n = snprintf(b, sizeof(b), "MDNZZ self=%p base=%p size=%x\n",
                         self, base, size);
        if (n > 0)
            write(2, b, (size_t)n);
        logged++;
    }
    if (!base || !size)
        return;
    if (size > 0x4000000u) {
        SAY("MDNZZ: refusing huge size\n");
        return;
    }
    memset(base, 0, size);
}

static void install_flat_hook(unsigned long entry, void *hook,
                              unsigned char *slot, unsigned short expect,
                              const char *tag)
{
    static const unsigned char proto[0x18] = {
        0x2d, 0xe9, 0x0f, 0x50, 0xdf, 0xf8, 0x0c, 0xc0,
        0xe0, 0x47, 0x00, 0xbf, 0xbd, 0xe8, 0x0f, 0x50,
        0x70, 0x47, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    };
    char b[128];
    int n;
    if (*(unsigned short *)entry != expect) {
        n = snprintf(b, sizeof(b), "%s: unexpected %04x\n", tag,
                     *(unsigned short *)entry);
        if (n > 0)
            write(2, b, (size_t)n);
        return;
    }
    memcpy(slot, proto, sizeof(proto));
    *(unsigned int *)(slot + 0x14) = (unsigned int)(uintptr_t)hook;
    __builtin___clear_cache((char *)slot, (char *)slot + sizeof(proto));
    {
        void *pg = (void *)(entry & ~0xfffUL);
        if (mprotect(pg, 0x1000, PROT_READ | PROT_WRITE | PROT_EXEC) != 0) {
            SAY(tag);
            SAY(": mprotect failed\n");
            return;
        }
        *(unsigned int *)entry = encode_b(entry, (unsigned long)slot);
        __builtin___clear_cache((char *)entry, (char *)entry + 4);
        mprotect(pg, 0x1000, PROT_READ | PROT_EXEC);
    }
    n = snprintf(b, sizeof(b), "%s installed entry=%lx stub=%p hook=%p\n",
                 tag, entry, slot, hook);
    if (n > 0)
        write(2, b, (size_t)n);
}

/* Re-write any flat stub whose 24-byte body/literal was clobbered.
 * After fork, ART's own heap or another installer can reuse the anonymous
 * page; a clobbered stub is executed from an untrusted PC, so verify the
 * two entry slots and the two veneer slots before every GC hook call. */
static void ensure_flat_stubs(void)
{
    unsigned long slots[4];
    void *hooks[4];
    int i;
    if (!g_zrp_stub || !g_mdnz_stub)
        return;
    slots[0] = g_zrp_stub - 0x100;
    slots[1] = g_mdnz_stub - 0x100;
    slots[2] = g_zrp_stub;
    slots[3] = g_mdnz_stub;
    hooks[0] = (void *)&a11_zrp_hook;
    hooks[1] = (void *)&a11_mdnz_hook;
    hooks[2] = (void *)&a11_zrp_hook;
    hooks[3] = (void *)&a11_mdnz_hook;
    for (i = 0; i < 4; i++) {
        unsigned char *p = (unsigned char *)slots[i];
        if (*(unsigned int *)p == 0x500fe92du &&
            *(unsigned int *)(p + 0x14) == (unsigned int)(uintptr_t)hooks[i])
            continue;
        make_flat_stub(p, hooks[i]);
        SAY("STUBFIX: rewrote flat stub\n");
    }
}

static void install_artbase_zero_hooks(void)
{
    unsigned long base = 0;
    unsigned char *slotpage;
    int i;
    for (i = 0; i < g_nmaps; i++) {
        if (strstr(g_maps[i].name, "libartbase.so")) {
            base = g_maps[i].base;
            break;
        }
    }
    if (!base) {
        SAY("ZBASE: libartbase not mapped\n");
        return;
    }
    g_libartbase_base = base;
    /* QNX fork keeps the parent's runtime patches (the entry checks below
     * fail with the already-encoded branch), and the anonymous stub page is
     * inherited too.  Re-mapping it here would zero the entry stubs at
     * +0x00/+0x40 that the still-patched libartbase branches jump to, so
     * reuse the inherited page and refresh all four stubs in place. */
    if (*(unsigned short *)(base + 0x1dda0) != 0xe92d && g_zrp_stub &&
        g_mdnz_stub) {
        slotpage = (unsigned char *)(g_zrp_stub - 0x100);
        make_flat_stub(slotpage + 0x00, (void *)&a11_zrp_hook);
        make_flat_stub(slotpage + 0x40, (void *)&a11_mdnz_hook);
        make_flat_stub(slotpage + 0x100, (void *)&a11_zrp_hook);
        make_flat_stub(slotpage + 0x140, (void *)&a11_mdnz_hook);
        SAY("ZBASE: reused inherited stub page\n");
        fix_art_got_slots();
        return;
    }
    slotpage = (unsigned char *)map_near_libart(base);
    if (!slotpage) {
        SAY("ZBASE: no code page\n");
        return;
    }
    g_zrp_stub = (unsigned long)(slotpage + 0x100);
    g_mdnz_stub = (unsigned long)(slotpage + 0x140);
    make_flat_stub((unsigned char *)g_zrp_stub, (void *)&a11_zrp_hook);
    make_flat_stub((unsigned char *)g_mdnz_stub, (void *)&a11_mdnz_hook);
    install_flat_hook(base + 0x1dda0, (void *)&a11_zrp_hook,
                      slotpage + 0x00, 0xe92d, "ZRP");
    install_flat_hook(base + 0x1ce14, (void *)&a11_mdnz_hook,
                      slotpage + 0x40, 0xb5f0, "MDNZ");
    fix_art_got_slots();
}

/* ---- android::ibinderForJavaObject() probe ----
 * The boot now dies in the Binder branch of ibinderForJavaObject: the Java
 * Binder's mObject is used as a JavaBBinderHolder whose wp<JavaBBinder> has
 * a non-null pointer but null weakref (attemptIncStrong(NULL) -> fault 4).
 * Log every object that reaches the function with its mObject value so the
 * offending Java Binder can be identified.  The hook runs before the
 * original prologue; a replay stub then enters the original body. */

static void *jni_slot(void *env, int idx)
{
    void *tbl = *(void **)env;
    return ((void **)tbl)[idx];
}

void a11_ibinder_hook(void *out, void *envv, void *obj)
{
    static int n;
    void *cls = 0;
    void *fid = 0;
    long long mo = -1;
    n++;
    if (n <= 4) {
        char hb[128];
        int hk = snprintf(hb, sizeof(hb),
                          "IBJHIT pid=%d n=%d out=%p env=%p obj=%p\n",
                          (int)getpid(), n, out, envv, obj);
        if (hk > 0)
            write(2, hb, (size_t)hk);
    }
    if (!obj || !envv)
        return;
    cls = ((void *(*)(void *, void *))jni_slot(envv, 31))(envv, obj);
    if (cls) {
        fid = ((void *(*)(void *, void *, const char *, const char *))
               jni_slot(envv, 94))(envv, cls, "mObject", "J");
        if (!fid) {
            ((void (*)(void *))jni_slot(envv, 17))(envv); /* ExceptionClear */
        } else {
            mo = ((long long (*)(void *, void *, void *))
                  jni_slot(envv, 101))(envv, obj, fid);
        }
        ((void (*)(void *, void *))jni_slot(envv, 23))(envv, cls);
    }
    if (n <= 300) {
        char b[260];
        void *fns = envv ? *(void **)envv : 0;
        int ver = (envv && fns) ?
            ((int (*)(void *))((void **)fns)[4])(envv) : 0;
        int k = snprintf(b, sizeof(b),
                         "IBJ pid=%d n=%d obj=%p env=%p fns=%p ver=%x cls=%p "
                         "mo_lo=%08x mo_hi=%08x out=%p\n",
                         (int)getpid(), n, obj, envv, fns, ver, cls,
                         (unsigned)mo, (unsigned)((unsigned long long)mo >> 32),
                         out);
        if (k > 0)
            write(2, b, (size_t)k);
        {
            static int heap_dumped;
            if (!heap_dumped && mo >= 0x1000 && mo < 0x80000000LL) {
                unsigned w[8], ow[4];
                int g1 = -1, g2 = -1;
                static int asfd = -2;
                int j;
                heap_dumped = 1;
                if (asfd == -2)
                    asfd = open("/proc/self/as", O_RDONLY);
                if (asfd >= 0) {
                    g1 = (int)pread(asfd, w, sizeof(w), (off_t)mo);
                    g2 = (int)pread(asfd, ow, sizeof(ow),
                                    (off_t)(unsigned long)obj);
                }
                k = snprintf(b, sizeof(b),
                             "IBJHEAP mo=%p rd=%d w=%08x %08x %08x %08x "
                             "%08x %08x %08x %08x\n",
                             (void *)(uintptr_t)mo, g1, w[0], w[1], w[2], w[3],
                             w[4], w[5], w[6], w[7]);
                if (k > 0)
                    write(2, b, (size_t)k);
                k = snprintf(b, sizeof(b),
                             "IBJOBJ obj=%p rd=%d w=%08x %08x %08x %08x\n",
                             obj, g2, ow[0], ow[1], ow[2], ow[3]);
                if (k > 0)
                    write(2, b, (size_t)k);
                (void)j;
            }
        }
    }
}

static void install_ibinder_probe(void)
{
    /* push {r0-r3,r12,lr}; ldr r12,[pc,#0x14]; blx r12; nop;
     * pop {r0-r3,r12,lr}; push {r4-r8,lr}; ldr r12,[pc,#8]; bx r12;
     * nop; .word hook; .word entry+4|1 */
    static const unsigned char proto[0x24] = {
        0x2d, 0xe9, 0x0f, 0x50, 0xdf, 0xf8, 0x14, 0xc0,
        0xe0, 0x47, 0x00, 0xbf, 0xbd, 0xe8, 0x0f, 0x50,
        0x2d, 0xe9, 0xf0, 0x41, 0xdf, 0xf8, 0x08, 0xc0,
        0x60, 0x47, 0x00, 0xbf, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00,
    };
    unsigned char buf[0x24];
    unsigned long base = 0;
    unsigned long entry;
    unsigned char *page;
    char b[128];
    int i, n;
    base = 0;
    {
        void *hr = dlopen("libandroid_runtime.so", RTLD_NOW);
        void *anchor = hr
            ? dlsym(hr, "android_os_Binder_getNativeFinalizer") : 0;
        Dl_info di;
        if (!anchor && hr)
            anchor = dlsym(hr,
                "_Z26register_android_os_BinderP7_JNIEnv");
        if (anchor && dladdr(anchor, &di) && di.dli_fbase)
            base = (unsigned long)di.dli_fbase;
    }
    if (!base) {
        load_maps();
        for (i = 0; i < g_nmaps; i++) {
            if (strstr(g_maps[i].name, "libandroid_runtime.so")) {
                base = g_maps[i].base;
                break;
            }
        }
    }
    if (!base) {
        SAY("IBJ: libandroid_runtime not mapped\n");
        return;
    }
    entry = base + 0xc4efc;
    if (*(unsigned int *)entry != 0x41f0e92d) {
        n = snprintf(b, sizeof(b), "IBJ: unexpected prologue %08x\n",
                     *(unsigned int *)entry);
        if (n > 0)
            write(2, b, (size_t)n);
        return;
    }
    page = (unsigned char *)map_near_libart(base);
    if (!page) {
        SAY("IBJ: no code page\n");
        return;
    }
    memcpy(buf, proto, sizeof(buf));
    *(unsigned int *)(buf + 0x1c) = (unsigned int)(uintptr_t)&a11_ibinder_hook;
    *(unsigned int *)(buf + 0x20) = (unsigned int)(entry + 4) | 1u;
    memcpy(page, buf, sizeof(buf));
    __builtin___clear_cache((char *)page, (char *)page + sizeof(buf));
    {
        void *pg = (void *)(entry & ~0xfffUL);
        if (mprotect(pg, 0x1000, PROT_READ | PROT_WRITE | PROT_EXEC) != 0) {
            SAY("IBJ: mprotect failed\n");
            return;
        }
        *(unsigned int *)entry = encode_b(entry, (unsigned long)page);
        __builtin___clear_cache((char *)entry, (char *)entry + 4);
        mprotect(pg, 0x1000, PROT_READ | PROT_EXEC);
    }
    n = snprintf(b, sizeof(b), "IBJ installed entry=%lx stub=%p hook=%p\n",
                 entry, page, (void *)&a11_ibinder_hook);
    if (n > 0)
        write(2, b, (size_t)n);
    g_ibj_entry = entry;
    n = snprintf(b, sizeof(b), "IBJ patched=%08x slot=%08x\n",
                 *(unsigned int *)entry, *(unsigned int *)page);
    if (n > 0)
        write(2, b, (size_t)n);
}

static void install_docall_hook(void *handle, unsigned char *code)
{
    void *fn = dlsym(handle,
        "_ZN3art11interpreter6DoCallILb0ELb0EEEbPNS_9ArtMethodEPNS_6ThreadERNS_11ShadowFrameEPKNS_11InstructionEtPNS_6JValueE");
    unsigned long entry, tramp;
    void *page;
    if (!fn || !code) {
        SAY("DOCHHOOK: missing\n");
        return;
    }
    entry = (unsigned long)fn & ~1UL;
    tramp = (unsigned long)(code + 1024);
    if (getenv("A11_DCALL_MIN")) {
        *(unsigned short *)(tramp + 0) = 0xe92d;
        *(unsigned short *)(tramp + 2) = 0x4ff0;
        *(unsigned int *)(tramp + 4) = encode_b(tramp + 4, entry + 4);
        __builtin___clear_cache((char *)tramp, (char *)tramp + 8);
        page = (void *)(entry & ~0xfffUL);
        if (mprotect(page, 0x1000, PROT_READ | PROT_WRITE | PROT_EXEC) != 0) {
            SAY("DOCHHOOK: mprotect failed\n");
            return;
        }
        *(unsigned int *)entry = encode_b(entry, tramp);
        __builtin___clear_cache((char *)entry, (char *)entry + 4);
        mprotect(page, 0x1000, PROT_READ | PROT_EXEC);
        SAY("DOCHHOOK: minimal installed\n");
        return;
    }
    *(unsigned short *)(tramp + 0) = 0xe92d;
    *(unsigned short *)(tramp + 2) = 0x5fff;
    *(unsigned short *)(tramp + 4) = 0x4668;   /* mov r0, sp */
    *(unsigned short *)(tramp + 6) = 0xbf00;
    *(unsigned short *)(tramp + 8) = 0xf8df;   /* ldr.w ip, [pc, #4] */
    *(unsigned short *)(tramp + 10) = 0xc004;
    *(unsigned short *)(tramp + 12) = 0x47e0;  /* blx ip */
    *(unsigned short *)(tramp + 14) = 0xe001;  /* b.n over literal */
    *(unsigned int *)(tramp + 16) = (unsigned int)(unsigned long)a11_docall_log;
    *(unsigned short *)(tramp + 20) = 0xe8bd;
    *(unsigned short *)(tramp + 22) = 0x5fff;
    *(unsigned short *)(tramp + 24) = 0xe92d;
    *(unsigned short *)(tramp + 26) = 0x4ff0;
    *(unsigned int *)(tramp + 28) = encode_b(tramp + 28, entry + 4);
    __builtin___clear_cache((char *)tramp, (char *)tramp + 32);
    page = (void *)(entry & ~0xfffUL);
    if (mprotect(page, 0x1000, PROT_READ | PROT_WRITE | PROT_EXEC) != 0) {
        SAY("DOCHHOOK: mprotect failed\n");
        return;
    }
    *(unsigned int *)entry = encode_b(entry, tramp);
    __builtin___clear_cache((char *)entry, (char *)entry + 4);
    mprotect(page, 0x1000, PROT_READ | PROT_EXEC);
    SAY("DOCHHOOK: installed\n");
}

/* Anonymous MAP_FIXED pages do not necessarily appear in the /proc maps
 * snapshot, so remember every page this probe allocates.  Otherwise each
 * installer reuses base+0x600000 and wipes the ZRP/MDNZ stubs installed by
 * the previous one (observed as SAFE sig=11 in CardTable::ClearCardRange,
 * pc inside the former stub page). */
struct near_page {
    unsigned long start;
    unsigned long end;
};
static struct near_page g_near_pages[64];
static int g_near_page_count;

static int near_page_overlaps(unsigned long start, unsigned long end)
{
    int i;
    for (i = 0; i < g_near_page_count; i++) {
        if (start < g_near_pages[i].end && end > g_near_pages[i].start)
            return 1;
    }
    return 0;
}

static void *map_near_libart(unsigned long base)
{
    static const long offs[] = {
        0x600000, 0x800000, 0xa00000, 0xc00000, 0x400000,
        -0x200000, -0x400000, 0xe00000,
    };
    void *hl = dlopen("libc.so.3", RTLD_NOW);
    void *(*q_mmap64)(void *, size_t, int, int, int, long long) =
        hl ? (void *(*)(void *, size_t, int, int, int, long long))
               dlsym(hl, "mmap64") : 0;
    unsigned i, j;
    if (!q_mmap64)
        return 0;
    for (i = 0; i < sizeof(offs) / sizeof(offs[0]); i++) {
        unsigned long cand = (unsigned long)((long)base + offs[i]);
        int busy = 0;
        void *p;
        if (cand < 0x10000)
            continue;
        if (near_page_overlaps(cand, cand + 0x20000))
            continue;
        for (j = 0; j < (unsigned)g_nmaps; j++) {
            if (cand < g_maps[j].end && cand + 0x20000 > g_maps[j].start) {
                busy = 1;
                break;
            }
        }
        if (busy)
            continue;
        p = q_mmap64((void *)cand, 0x20000, 0x700 /*RWX*/,
                     0x80012 /*ANON|PRIVATE|FIXED*/, -1, 0);
        if (p && p != (void *)-1) {
            if (g_near_page_count <
                (int)(sizeof(g_near_pages) / sizeof(g_near_pages[0]))) {
                g_near_pages[g_near_page_count].start = (unsigned long)p;
                g_near_pages[g_near_page_count].end =
                    (unsigned long)p + 0x20000;
                g_near_page_count++;
            }
            return p;
        }
    }
    return 0;
}

static unsigned char *g_code_page;

/* The ws1 shim's dl_unwind_find_exidx loops while an exception is building
 * its stack trace.  Return an empty table instead so the Java exception can
 * propagate and be reported. */
static void patch_unwind_exidx(void)
{
    void *h = dlopen(A11_HOME_PATH("shim/libc.so"), RTLD_LAZY);
    unsigned char *f = h ? (unsigned char *)dlsym(h, "dl_unwind_find_exidx") : 0;
    void *page;
    if (!f) {
        SAY("EXIDX: symbol missing\n");
        return;
    }
    f = (unsigned char *)((unsigned long)f & ~1UL);
    page = (void *)((unsigned long)f & ~0xfffUL);
    if (mprotect(page, 0x1000, PROT_READ | PROT_WRITE | PROT_EXEC) != 0) {
        SAY("EXIDX: mprotect failed\n");
        return;
    }
    *(unsigned short *)(f + 0) = 0x2200;  /* movs r2, #0 */
    *(unsigned short *)(f + 2) = 0x600a;  /* str r2, [r1, #0] */
    *(unsigned short *)(f + 4) = 0x2000;  /* movs r0, #0 */
    *(unsigned short *)(f + 6) = 0x4770;  /* bx lr */
    __builtin___clear_cache((char *)f, (char *)f + 8);
    mprotect(page, 0x1000, PROT_READ | PROT_EXEC);
    SAY("EXIDX: stubbed\n");
}

/* ZygoteHooks_nativePreFork() checks Runtime::is_zygote_ (offset 0x58).
 * Patch the load to "movs r0,#1; nop" so preFork works without -Xzygote. */
static void patch_prefork_check(void *handle)
{
    void *fn = dlsym(handle, "JNI_CreateJavaVM");
    Dl_info di;
    unsigned char *p;
    void *page;
    if (!fn || !dladdr(fn, &di) || !di.dli_fbase) {
        SAY("PREFORK: no libart base\n");
        return;
    }
    p = (unsigned char *)di.dli_fbase + 0x38db12;
    if (p[0] != 0x95 || p[1] != 0xf8 || p[2] != 0x58 || p[3] != 0x00) {
        say_num("PREFORK: unexpected opcode ",
                (int)(p[0] | (p[1] << 8)));
        return;
    }
    page = (void *)((unsigned long)p & ~0xfffUL);
    if (mprotect(page, 0x1000, PROT_READ | PROT_WRITE | PROT_EXEC) != 0) {
        SAY("PREFORK: mprotect failed\n");
        return;
    }
    p[0] = 0x01;
    p[1] = 0x20;
    p[2] = 0x00;
    p[3] = 0xbf;
    __builtin___clear_cache((char *)p, (char *)p + 4);
    mprotect(page, 0x1000, PROT_READ | PROT_EXEC);
    SAY("PREFORK: IsZygote check bypassed\n");
}

/* ---- FindClass descriptor ring ----
 * ClassLinker::FindClass is the single funnel for every class lookup.  Log
 * descriptors into a ring so the failed lookup can be identified when a
 * Java exception surfaces. */
#define FC_RING 128
#define FC_LEN 128
static char g_fc_ring[FC_RING][FC_LEN];
static unsigned g_fc_count;

void a11_findclass_log(const char *desc)
{
    unsigned i, k;
    unsigned long p = (unsigned long)desc;
    char *d;
    static int seen;
    if (seen < 3) {
        char b[192];
        int n = snprintf(b, sizeof(b), "FCALL[%d] %s\n", seen,
                         (p >= 0x10000UL && p <= 0x7fffffffUL)
                             ? desc : "(bad desc)");
        if (n > 0)
            write(2, b, (size_t)n);
        seen++;
    }
    if (p < 0x10000UL || p > 0x7fffffffUL)
        return;
    i = g_fc_count++ & (FC_RING - 1);
    d = g_fc_ring[i];
    for (k = 0; k < FC_LEN - 1; k++) {
        char c = desc[k];
        d[k] = c;
        if (!c)
            break;
    }
    d[FC_LEN - 1] = 0;
}

void a11_findclass_dump(void)
{
    unsigned n = g_fc_count;
    unsigned start = n > 48 ? n - 48 : 0;
    unsigned i;
    for (i = start; i < n; i++) {
        const char *d = g_fc_ring[i & (FC_RING - 1)];
        char b[FC_LEN + 32];
        int l;
        if (!d[0])
            continue;
        l = snprintf(b, sizeof(b), "FC[%u] %s\n", i, d);
        if (l > 0)
            write(2, b, (size_t)l);
    }
}

static void install_findclass_log(void *handle, unsigned char *code)
{
    void *fn = dlsym(handle,
        "_ZN3art11ClassLinker9FindClassEPNS_6ThreadEPKcNS_6HandleINS_6mirror11ClassLoaderEEE");
    unsigned long entry, tramp;
    void *page;
    unsigned char *t;
    Dl_info di;
    if (!fn) {
        SAY("FCLOG: symbol missing\n");
        return;
    }
    entry = (unsigned long)fn & ~1UL;
    if (*(unsigned short *)entry != 0xe92d) {
        SAY("FCLOG: unexpected prologue\n");
        return;
    }
    if (!code) {
        if (!dladdr(fn, &di) || !di.dli_fbase) {
            SAY("FCLOG: no base\n");
            return;
        }
        code = (unsigned char *)map_near_libart((unsigned long)di.dli_fbase);
    }
    if (!code) {
        SAY("FCLOG: no code page\n");
        return;
    }
    tramp = (unsigned long)(code + 4096);
    {
        char b[160];
        int n = snprintf(b, sizeof(b),
                         "FCLOG entry=%lx tramp=%lx delta=%ld\n",
                         entry, tramp, (long)tramp - (long)entry);
        if (n > 0)
            write(2, b, (size_t)n);
    }
    if ((long)tramp - (long)entry > 0x1000000L ||
        (long)entry - (long)tramp > 0x1000000L) {
        SAY("FCLOG: trampoline out of branch range\n");
        return;
    }
    t = (unsigned char *)tramp;
    *(unsigned short *)(t + 0) = 0xe92d;   /* push.w {r0-r3,r12,lr} */
    *(unsigned short *)(t + 2) = 0x500f;
    *(unsigned short *)(t + 4) = 0x4608;   /* mov r0, r1 */
    *(unsigned short *)(t + 6) = 0xf8df;   /* ldr.w ip,[pc,#4] */
    *(unsigned short *)(t + 8) = 0xc004;
    *(unsigned short *)(t + 10) = 0x47e0;  /* blx ip */
    *(unsigned short *)(t + 12) = 0xe002;  /* b.n over literal */
    *(unsigned int *)(t + 16) = (unsigned int)(unsigned long)a11_findclass_log;
    *(unsigned short *)(t + 20) = 0xe8bd;  /* pop.w {r0-r3,r12,lr} */
    *(unsigned short *)(t + 22) = 0x500f;
    memcpy(t + 24, (void *)entry, 8);      /* stmdb; sub sp; mov r5,r0 */
    *(unsigned int *)(t + 32) = encode_b(tramp + 32, entry + 8);
    __builtin___clear_cache((char *)t, (char *)t + 36);
    page = (void *)(entry & ~0xfffUL);
    if (mprotect(page, 0x1000, PROT_READ | PROT_WRITE | PROT_EXEC) != 0) {
        SAY("FCLOG: mprotect failed\n");
        return;
    }
    *(unsigned int *)entry = encode_b(entry, tramp);
    __builtin___clear_cache((char *)entry, (char *)entry + 4);
    {
        char b[128];
        int n = snprintf(b, sizeof(b), "FCLOG word=%08x\n",
                         *(unsigned int *)entry);
        if (n > 0)
            write(2, b, (size_t)n);
    }
    mprotect(page, 0x1000, PROT_READ | PROT_EXEC);
    SAY("FCLOG: installed\n");
}

void a11_new_hook(unsigned size, unsigned lr)
{
    static int busy;
    Dl_info di;
    const char *mod = "?";
    unsigned off = 0;
    char b[256];
    int n;
    if (busy || size < 0x40000000u)
        return;
    busy = 1;
    if (dladdr((void *)lr, &di) && di.dli_fname) {
        mod = di.dli_fname;
        off = lr - (unsigned)(unsigned long)di.dli_fbase;
    }
    n = snprintf(b, sizeof(b), "BIGALLOC size=%x lr=%x %s+%x\n",
                 size, lr, mod, off);
    if (n > 0)
        write(2, b, (size_t)n);
    busy = 0;
}

static void install_new_hook(void)
{
    void *hc = dlopen("libc++.so", RTLD_NOW);
    void *fn = hc ? dlsym(hc, "_Znwj") : 0;
    Dl_info di;
    unsigned long entry, base, tramp;
    void *page;
    if (!fn || !dladdr(fn, &di) || !di.dli_fbase) {
        SAY("NEWHOOK: no libc++\n");
        return;
    }
    entry = (unsigned long)fn & ~1UL;
    base = (unsigned long)di.dli_fbase;
    if (!g_code_page)
        g_code_page = (unsigned char *)map_near_libart(base);
    if (!g_code_page) {
        SAY("NEWHOOK: no code page\n");
        return;
    }
    tramp = (unsigned long)(g_code_page + 2048);
    *(unsigned short *)(tramp + 0) = 0xe92d;   /* push.w {r0-r3,lr} */
    *(unsigned short *)(tramp + 2) = 0x400f;
    *(unsigned short *)(tramp + 4) = 0x4671;   /* mov r1, lr */
    *(unsigned short *)(tramp + 6) = 0xbf00;
    *(unsigned short *)(tramp + 8) = 0xf8df;   /* ldr.w ip,[pc,#4] */
    *(unsigned short *)(tramp + 10) = 0xc004;
    *(unsigned short *)(tramp + 12) = 0x47e0;  /* blx ip */
    *(unsigned short *)(tramp + 14) = 0xe001;  /* b.n over literal */
    *(unsigned int *)(tramp + 16) = (unsigned int)(unsigned long)a11_new_hook;
    *(unsigned short *)(tramp + 20) = 0xe8bd;  /* pop.w {r0-r3,lr} */
    *(unsigned short *)(tramp + 22) = 0x400f;
    *(unsigned short *)(tramp + 24) = 0xb510;  /* push {r4,lr} (original) */
    *(unsigned short *)(tramp + 26) = 0x4604;  /* mov r4, r0 (original) */
    *(unsigned int *)(tramp + 28) = encode_b(tramp + 28, entry + 4);
    __builtin___clear_cache((char *)tramp, (char *)tramp + 32);
    page = (void *)(entry & ~0xfffUL);
    if (mprotect(page, 0x1000, PROT_READ | PROT_WRITE | PROT_EXEC) != 0) {
        SAY("NEWHOOK: mprotect failed\n");
        return;
    }
    *(unsigned int *)entry = encode_b(entry, tramp);
    __builtin___clear_cache((char *)entry, (char *)entry + 4);
    mprotect(page, 0x1000, PROT_READ | PROT_EXEC);
    SAY("NEWHOOK: installed\n");
}

static void patch_art_tls(void *handle)
{
    void *sym = dlsym(handle, "JNI_CreateJavaVM");
    Dl_info di;
    Ehdr32 *eh;
    Phdr32 *ph;
    unsigned long exec_va = 0, exec_size = 0, base;
    unsigned long page, end;
    unsigned char *code, *stub[16], *helper;
    unsigned long tls_fn;
    int i, rt;
    unsigned patched = 0, skipped = 0;

    if (!sym || !dladdr(sym, &di) || !di.dli_fbase) {
        SAY("TLSPATCH: no base\n");
        return;
    }
    base = (unsigned long)di.dli_fbase;
    eh = (Ehdr32 *)base;
    if (eh->e_ident[0] != 0x7f || eh->e_ident[1] != 'E' || eh->e_ident[4] != 1) {
        SAY("TLSPATCH: not ELF32\n");
        return;
    }
    ph = (Phdr32 *)(base + eh->e_phoff);
    for (i = 0; i < eh->e_phnum; i++) {
        if (ph[i].p_type == 1 && (ph[i].p_flags & 1)) {
            exec_va = base + ph[i].p_vaddr;
            exec_size = ph[i].p_filesz;
            break;
        }
    }
    if (!exec_size) {
        SAY("TLSPATCH: no exec segment\n");
        return;
    }
    code = (unsigned char *)map_near_libart(base);
    if (!code) {
        SAY("TLSPATCH: no code page\n");
        return;
    }
    g_code_page = code;
    {
        void *hl = dlopen("libc.so.3", RTLD_NOW);
        void *t = hl ? dlsym(hl, "__tls") : 0;
        if (!t) {
            SAY("TLSPATCH: no __tls\n");
            return;
        }
        tls_fn = (unsigned long)t;
    }
    /* helper: return [__tls() + 0x38] in r0 */
    helper = code;
    *(unsigned short *)(helper + 0) = 0xb510;                 /* push {r4,lr} */
    *(unsigned short *)(helper + 2) = 0x4c02;                 /* ldr r4,[pc,#8] */
    *(unsigned short *)(helper + 4) = 0x47a0;                 /* blx r4 */
    *(unsigned short *)(helper + 6) = 0xf8d0;                 /* ldr r0,[r0,#0x38] */
    *(unsigned short *)(helper + 8) = 0x0038;
    *(unsigned short *)(helper + 10) = 0xbd10;                /* pop {r4,pc} */
    *(unsigned int *)(helper + 12) = (unsigned int)tls_fn;
    for (rt = 0; rt < 16; rt++)
        stub[rt] = 0;
    for (rt = 0; rt <= 11; rt++) {
        unsigned char *s = code + 64 + rt * 40;
        *(unsigned short *)(s + 0) = 0xe92d;          /* push.w {r0-r12,lr} */
        *(unsigned short *)(s + 2) = 0x5fff;
        *(unsigned short *)(s + 4) = 0xf3ef;          /* mrs ip, apsr */
        *(unsigned short *)(s + 6) = 0x8c00;
        *(unsigned short *)(s + 8) = 0xb082;          /* sub sp, #8 */
        *(unsigned short *)(s + 10) = 0xf8cd;         /* str.w ip,[sp] */
        *(unsigned short *)(s + 12) = 0xc000;
        *(unsigned short *)(s + 14) = 0xbf00;         /* nop (word-align BL) */
        *(unsigned int *)(s + 16) = encode_bl((unsigned long)(s + 16),
                                              (unsigned long)helper);
        *(unsigned short *)(s + 20) = 0xf8dd;         /* ldr.w ip,[sp] */
        *(unsigned short *)(s + 22) = 0xc000;
        *(unsigned short *)(s + 24) = 0xf38c;         /* msr apsr_nzcvq, ip */
        *(unsigned short *)(s + 26) = 0x8800;
        *(unsigned short *)(s + 28) = 0xb002;         /* add sp, #8 */
        *(unsigned short *)(s + 30) = (unsigned short)(0x9000 | rt);
        *(unsigned short *)(s + 32) = 0xe8bd;         /* pop.w {r0-r12,lr} */
        *(unsigned short *)(s + 34) = 0x5fff;
        *(unsigned short *)(s + 36) = 0x4770;         /* bx lr */
        stub[rt] = (unsigned char *)((unsigned long)s + 1);
    }
    page = exec_va & ~0xfffUL;
    end = (exec_va + exec_size + 0xfffUL) & ~0xfffUL;
    if (mprotect((void *)page, end - page,
                 PROT_READ | PROT_WRITE | PROT_EXEC) != 0) {
        SAY("TLSPATCH: mprotect failed\n");
        return;
    }
    for (i = 0; i < (int)exec_size; i++) {
        unsigned char *p = (unsigned char *)(exec_va + i);
        unsigned r;
        if (p[0] != 0x1d || p[1] != 0xee || p[2] != 0x70 ||
            (p[3] & 0x0f) != 0x0f)
            continue;
        if (is_leaf_site((unsigned long)p - base)) {
            skipped++;
            continue;
        }
        r = (p[3] >> 4) & 0xf;
        if (!stub[r]) {
            skipped++;
            continue;
        }
        *(unsigned int *)p = encode_bl((unsigned long)p,
                                       (unsigned long)stub[r] & ~1UL);
        patched++;
    }
    mprotect((void *)page, end - page, PROT_READ | PROT_EXEC);
    SAY("TLSPATCH: sites=");
    say_num("", (int)patched);
    say_num("TLSPATCH: skipped=", (int)skipped);
    say_num("TLSPATCH: code_off=", (int)((unsigned long)code - base));
    {
        char b[200], *q = b;
        int n;
        unsigned short *w = (unsigned short *)(code + 64);
        *q++ = 'S'; *q++ = 'T'; *q++ = 'U'; *q++ = 'B'; *q++ = '0'; *q++ = '=';
        for (i = 0; i < 19; i++) {
            static const char hx[] = "0123456789abcdef";
            *q++ = hx[(w[i] >> 12) & 15];
            *q++ = hx[(w[i] >> 8) & 15];
            *q++ = hx[(w[i] >> 4) & 15];
            *q++ = hx[w[i] & 15];
        }
        *q++ = '\n';
        write(2, b, (size_t)(q - b));
    }
}

/* Runtime::SetSentinel CHECKs that no sentinel exists yet; with no boot image
 * ART sets one during Runtime::Init and again from ClassLinker::InitWithoutImage.
 * Neutralize the check (0xb980 cbnz -> 0xbf00 nop) so the newer value wins. */
static void patch_sentinel_check(void *handle)
{
    unsigned char *fn = (unsigned char *)dlsym(
        handle, "_ZN3art7Runtime11SetSentinelENS_6ObjPtrINS_6mirror6ObjectEEE");
    unsigned char *p;
    void *page;
    if (!fn) {
        SAY("SENTPATCH: symbol missing\n");
        return;
    }
    p = (unsigned char *)((unsigned long)(fn) & ~1UL) + 0x2e;
    if (*(unsigned short *)p != 0xb980) {
        say_num("SENTPATCH: unexpected opcode ", *(unsigned short *)p);
        return;
    }
    page = (void *)((unsigned long)p & ~0xfffUL);
    if (mprotect(page, 0x1000, PROT_READ | PROT_WRITE | PROT_EXEC) != 0) {
        SAY("SENTPATCH: mprotect failed\n");
        return;
    }
    *(unsigned short *)p = 0xbf00;
    __builtin___clear_cache((char *)p, (char *)p + 2);
    mprotect(page, 0x1000, PROT_READ | PROT_EXEC);
    SAY("SENTPATCH: installed\n");
}

/* Force the no-image class linker path.  With no boot image staged, ART's
 * InitFromBootImage attempt partially initializes the runtime (sets the
 * sentinel, allocates classes) and then falls back, leaving stale state. */
static void patch_skip_init_from_image(void *handle)
{
    unsigned char *fn = (unsigned char *)dlsym(
        handle, "_ZN3art11ClassLinker17InitFromBootImageEPNSt3__112basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEE");
    unsigned char *p;
    void *page;
    if (!fn) {
        SAY("IMGPATCH: symbol missing\n");
        return;
    }
    p = (unsigned char *)((unsigned long)fn & ~1UL);
    page = (void *)((unsigned long)p & ~0xfffUL);
    if (mprotect(page, 0x1000, PROT_READ | PROT_WRITE | PROT_EXEC) != 0) {
        SAY("IMGPATCH: mprotect failed\n");
        return;
    }
    *(unsigned short *)(p + 0) = 0x2000;   /* movs r0, #0 */
    *(unsigned short *)(p + 2) = 0x4770;   /* bx lr       */
    __builtin___clear_cache((char *)p, (char *)p + 4);
    mprotect(page, 0x1000, PROT_READ | PROT_EXEC);
    SAY("IMGPATCH: installed\n");
}

/* Bring-up: skip the root <clinit> loop (it currently faults in DoCall).
 * ClassLinker::RunRootClinits returns bool; return true immediately. */
static void patch_skip_root_clinits(void *handle)
{
    unsigned char *fn = (unsigned char *)dlsym(
        handle, "_ZN3art11ClassLinker14RunRootClinitsEPNS_6ThreadE");
    unsigned char *p;
    void *page;
    if (!fn) {
        SAY("CLINITPATCH: symbol missing\n");
        return;
    }
    p = (unsigned char *)((unsigned long)fn & ~1UL);
    page = (void *)((unsigned long)p & ~0xfffUL);
    if (mprotect(page, 0x1000, PROT_READ | PROT_WRITE | PROT_EXEC) != 0) {
        SAY("CLINITPATCH: mprotect failed\n");
        return;
    }
    *(unsigned short *)(p + 0) = 0x2001;   /* movs r0, #1 */
    *(unsigned short *)(p + 2) = 0x4770;   /* bx lr      */
    __builtin___clear_cache((char *)p, (char *)p + 4);
    mprotect(page, 0x1000, PROT_READ | PROT_EXEC);
    SAY("CLINITPATCH: installed\n");
}

static void patch_return_true(void *handle, const char *name, const char *tag)
{
    unsigned char *fn = (unsigned char *)dlsym(handle, name);
    unsigned char *p;
    void *page;
    if (!fn) {
        SAY(tag);
        SAY(": missing\n");
        return;
    }
    p = (unsigned char *)((unsigned long)fn & ~1UL);
    page = (void *)((unsigned long)p & ~0xfffUL);
    if (mprotect(page, 0x1000, PROT_READ | PROT_WRITE | PROT_EXEC) != 0) {
        SAY(tag);
        SAY(": mprotect failed\n");
        return;
    }
    *(unsigned short *)(p + 0) = 0x2001;   /* movs r0, #1 */
    *(unsigned short *)(p + 2) = 0x4770;   /* bx lr      */
    __builtin___clear_cache((char *)p, (char *)p + 4);
    mprotect(page, 0x1000, PROT_READ | PROT_EXEC);
    SAY(tag);
    SAY(": installed\n");
}

static void patch_return_false(void *handle, const char *name, const char *tag)
{
    unsigned char *fn = (unsigned char *)dlsym(handle, name);
    unsigned char *p;
    void *page;
    if (!fn) {
        SAY(tag);
        SAY(": missing\n");
        return;
    }
    p = (unsigned char *)((unsigned long)fn & ~1UL);
    page = (void *)((unsigned long)p & ~0xfffUL);
    if (mprotect(page, 0x1000, PROT_READ | PROT_WRITE | PROT_EXEC) != 0) {
        SAY(tag);
        SAY(": mprotect failed\n");
        return;
    }
    *(unsigned short *)(p + 0) = 0x2000;   /* movs r0, #0 */
    *(unsigned short *)(p + 2) = 0x4770;   /* bx lr      */
    __builtin___clear_cache((char *)p, (char *)p + 4);
    mprotect(page, 0x1000, PROT_READ | PROT_EXEC);
    SAY(tag);
    SAY(": installed\n");
}

/* Runtime::Init only calls ClassLinker::InitFromBootImage when the boot oat
 * file vector is non-empty.  On QNX that vector is empty, so ART silently
 * takes the no-image path.  Force the image path by NOPing the `beq.w` at
 * Runtime::Init+0x2a5e (0x40d91a - 0x40aebc). */
static void patch_force_boot_image(void *handle)
{
    unsigned char *fn = (unsigned char *)dlsym(
        handle, "_ZN3art7Runtime4InitEONS_18RuntimeArgumentMapE");
    unsigned char *p;
    void *page;
    if (!fn) {
        SAY("FORCEIMG: symbol missing\n");
        return;
    }
    p = (unsigned char *)((unsigned long)fn & ~1UL) + 0x2a5e;
    if (p[0] != 0x00 || p[1] != 0xf0 || p[2] != 0xb0 || p[3] != 0x80) {
        say_num("FORCEIMG: unexpected opcode ", (int)(p[0] | (p[1] << 8)));
        return;
    }
    page = (void *)((unsigned long)p & ~0xfffUL);
    if (mprotect(page, 0x1000, PROT_READ | PROT_WRITE | PROT_EXEC) != 0) {
        SAY("FORCEIMG: mprotect failed\n");
        return;
    }
    p[0] = 0xbf; p[1] = 0x00;
    p[2] = 0xbf; p[3] = 0x00;
    *(unsigned short *)(p + 4) = 0xbf00;
    __builtin___clear_cache((char *)p, (char *)p + 6);
    mprotect(page, 0x1000, PROT_READ | PROT_EXEC);
    SAY("FORCEIMG: installed\n");
}

static void patch_qnx_slots(void)
{
    struct { const char *name; const char *qnx; int which; } map[] = {
        {"socket", "socket", 0},
        {"connect", "connect", 0},
        {"__connect", "connect", 0},
        {"__accept4", "accept4", 0},
        {"bind", "bind", 0},
        {"listen", "listen", 0},
        {"send", "send", 0},
        {"recv", "recv", 0},
        {"__open", "open", 1},
        {"__open_2", "open", 1},
        {"__ioctl", "ioctl", 1},
        {"__fcntl64", "fcntl", 1},
        {"__getpid", "getpid", 1},
        {"__getcwd", "getcwd", 1},
        {"__getpriority", "getprio", 1},
        {"__fstatfs64", "fstatfs", 1},
        {"__llseek", "lseek64", 1},
    };
    void *h[2];
    void *hshim = dlopen("libc.so", RTLD_NOW);
    void *hc = dlopen("liba11compat.so", RTLD_NOW | RTLD_GLOBAL);
    struct ws1_slot *slots = hshim ? (struct ws1_slot *)dlsym(hshim, "ws1_slots") : 0;
    unsigned *np = hshim ? (unsigned *)dlsym(hshim, "ws1_nslots") : 0;
    unsigned i, k;

    if (!slots || !np)
        return;
    h[0] = dlopen("libsocket.so.3", RTLD_NOW);
    h[1] = dlopen("libc.so.3", RTLD_NOW);
    for (i = 0; i < *np; i++) {
        if (!slots[i].ptr || !slots[i].name)
            continue;
        if (strcmp(slots[i].name, "getprogname") == 0) {
            *slots[i].ptr = (void *)probe_getprogname;
            SAY("PATCHED getprogname\n");
            continue;
        }
        if (hc) {
            char alt[96];
            int alen = snprintf(alt, sizeof(alt), "a11_%s", slots[i].name);
            void *fn = (alen > 0 && alen < (int)sizeof(alt)) ? dlsym(hc, alt) : 0;
            if (fn) {
                *slots[i].ptr = fn;
                SAY("PATCHED ");
                write(1, slots[i].name, strlen(slots[i].name));
                SAY("\n");
                continue;
            }
        }
        if (!*slots[i].ptr)
            continue;
        for (k = 0; k < sizeof(map) / sizeof(map[0]); k++) {
            if (strcmp(slots[i].name, map[k].name) != 0)
                continue;
            if (h[map[k].which]) {
                void *fn = dlsym(h[map[k].which], map[k].qnx);
                if (fn) {
                    *slots[i].ptr = fn;
                    SAY("PATCHED ");
                    SAY(map[k].name);
                    SAY("\n");
                }
            }
            break;
        }
    }
}

static void report_missing_slots(void)
{
    void *h = dlopen("libc.so", RTLD_NOW);
    struct ws1_slot *slots = h ? (struct ws1_slot *)dlsym(h, "ws1_slots") : 0;
    unsigned *np = h ? (unsigned *)dlsym(h, "ws1_nslots") : 0;
    Dl_info di;
    unsigned long spin = 0;
    unsigned n, i, shown = 0;

    if (!slots || !np) {
        SAY("SLOTS: table not found\n");
        return;
    }
    if (dladdr((void *)slots, &di))
        spin = (unsigned long)di.dli_fbase + 0x1bf98;  /* __ws1_unimplemented */
    n = *np;
    say_num("SLOTS: count -> ", (int)n);
    for (i = 0; i < n; i++) {
        unsigned long p = slots[i].ptr ? (unsigned long)*slots[i].ptr : 0;
        if (p && (spin == 0 || (p & ~1UL) == spin)) {
            SAY("MISSING ");
            {
                const char *nm = slots[i].name ? slots[i].name : "?";
                write(1, nm, strlen(nm));
            }
            SAY("\n");
            if (++shown > 200)
                break;
        }
    }
    say_num("SLOTS: missing -> ", (int)shown);
}

typedef void *JavaVM;

typedef struct JavaVMOption {
    char *optionString;
    void *extraInfo;
} JavaVMOption;

typedef struct JavaVMInitArgs {
    int version;
    int nOptions;
    JavaVMOption *options;
    int ignoreUnrecognized;
} JavaVMInitArgs;

#define JNI_VERSION_1_6 0x00010006
#define JNI_OK 0
#define JNI_ERR (-1)

typedef int (*GetDefFn)(void *);
typedef int (*CreateFn)(JavaVM **, void **, void *);

static void say_num(const char *label, int v)
{
    char buf[64];
    int n = 0;
    unsigned u;
    write(1, label, strlen(label));
    if (v < 0) {
        write(1, "-", 1);
        u = (unsigned)(-v);
    } else {
        u = (unsigned)v;
    }
    do {
        buf[n++] = (char)('0' + (u % 10));
        u /= 10;
    } while (u);
    while (n)
        write(1, &buf[--n], 1);
    write(1, "\n", 1);
}

static void dump_maps(void)
{
#ifdef DUMP_MAPS
    int fd = open("/proc/self/mappings", O_RDONLY);
    char buf[2048];
    int n;
    if (fd < 0)
        return;
    while ((n = read(fd, buf, sizeof(buf))) > 0)
        write(2, buf, (size_t)n);
    close(fd);
#endif
}

/* Minimal android.util.Log natives.  These normally live in
 * libandroid_runtime.so, which is far too large a dependency closure to load
 * during ART bring-up.  Registering just the two Log entry points lets
 * ZygoteInit report its real first failure instead of dying while trying to
 * log it. */
static int zyg_log_max_payload(void *env, void *cls)
{
    (void)env;
    (void)cls;
    return 4000;
}

static void zyg_log_println(void *env, void *cls, int bufid, int prio,
                            void *tag, void *msg)
{
    void **t = *(void ***)env;
    const char *(*get)(void *, void *, unsigned char *) =
        (const char *(*)(void *, void *, unsigned char *))t[169];
    void (*rel)(void *, void *, const char *) =
        (void (*)(void *, void *, const char *))t[170];
    const char *tg = "?";
    const char *m = "";
    unsigned char copy;
    (void)cls;
    (void)bufid;
    (void)prio;
    if (tag) {
        copy = 0;
        tg = get(env, tag, &copy);
    }
    if (msg) {
        copy = 0;
        m = get(env, msg, &copy);
    }
    if (tg) {
        write(2, tg, strlen(tg));
        write(2, ": ", 2);
    }
    if (m)
        write(2, m, strlen(m));
    write(2, "\n", 1);
    if (tag && tg)
        rel(env, tag, tg);
    if (msg && m)
        rel(env, msg, m);
}

struct zyg_jni_native {
    const char *name;
    const char *sig;
    void *fn;
};

/* android.os.SystemClock natives (normally libandroid_runtime). */
static long long zyg_clock_ms(void)
{
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (long long)ts.tv_sec * 1000LL + ts.tv_nsec / 1000000L;
}

static long long zyg_clock_elapsed_ms(void *env, void *cls)
{
    (void)env;
    (void)cls;
    return zyg_clock_ms();
}

static long long zyg_clock_elapsed_ns(void *env, void *cls)
{
    struct timespec ts;
    (void)env;
    (void)cls;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (long long)ts.tv_sec * 1000000000LL + ts.tv_nsec;
}

static long long zyg_clock_uptime_ms(void *env, void *cls)
{
    (void)env;
    (void)cls;
    return zyg_clock_ms();
}

static long long zyg_clock_thread_ms(void *env, void *cls)
{
    struct timespec ts;
    (void)env;
    (void)cls;
    clock_gettime(CLOCK_THREAD_CPUTIME_ID, &ts);
    return (long long)ts.tv_sec * 1000LL + ts.tv_nsec / 1000000L;
}

static int zyg_clock_set_time(void *env, void *cls, long long ms)
{
    (void)env;
    (void)cls;
    (void)ms;
    return 0;
}

/* android.os.SystemProperties natives.  There is no Android property area
 * on QNX; return well-known A11 values and otherwise the caller's default. */
static const char *zyg_prop_lookup(const char *k)
{
    if (!k)
        return 0;
    if (!strcmp(k, "ro.build.version.sdk"))
        return "30";
    if (!strcmp(k, "ro.build.version.release"))
        return "11";
    if (!strcmp(k, "ro.build.version.codename"))
        return "REL";
    if (!strcmp(k, "ro.build.version.all_codenames"))
        return "REL";
    if (!strcmp(k, "ro.zygote"))
        return "zygote32";
    if (!strcmp(k, "ro.product.cpu.abilist") ||
        !strcmp(k, "ro.product.cpu.abilist32"))
        return "armeabi-v7a,armeabi";
    if (!strcmp(k, "ro.product.cpu.abi") ||
        !strcmp(k, "ro.product.cpu.abi2"))
        return "armeabi-v7a";
    if (strncmp(k, "pm.dexopt.", 10) == 0)
        return "verify";
    if (!strcmp(k, "sys.boot_completed"))
        return "1";
    if (!strcmp(k, "ro.debuggable"))
        return "0";
    if (!strcmp(k, "ro.kernel.qemu"))
        return "0";
    if (!strcmp(k, "ro.config.low_ram"))
        return "false";
    if (!strcmp(k, "persist.sys.dalvik.vm.lib.2"))
        return "libart.so";
    if (!strcmp(k, "ro.build.type"))
        return "user";
    if (!strcmp(k, "ro.build.tags"))
        return "release-keys";
    /* Android must never power-cycle the retail QNX device; reboots are
     * user-performed.  This also silences the rescue-party reboot helper. */
    if (!strcmp(k, "persist.sys.disable_rescue") ||
        !strcmp(k, "persist.device_config.configuration.disable_rescue_party"))
        return "true";
    if (!strcmp(k, "sys.rescue_level"))
        return "0";
    return 0;
}

static void *zyg_prop_get2(void *env, void *cls, void *key, void *def)
{
    void **t = *(void ***)env;
    const char *(*get)(void *, void *, unsigned char *) =
        (const char *(*)(void *, void *, unsigned char *))t[169];
    void (*rel)(void *, void *, const char *) =
        (void (*)(void *, void *, const char *))t[170];
    void *(*newstr)(void *, const char *) =
        (void *(*)(void *, const char *))t[167];
    unsigned char copy = 0;
    const char *k;
    const char *v;
    (void)cls;
    if (!key)
        return def;
    k = get(env, key, &copy);
    v = zyg_prop_lookup(k);
    if (k)
        rel(env, key, k);
    return v ? newstr(env, v) : def;
}

static void *zyg_prop_get1(void *env, void *cls, void *key)
{
    return zyg_prop_get2(env, cls, key, 0);
}

static int zyg_prop_get_int(void *env, void *cls, void *key, int def)
{
    void **t = *(void ***)env;
    const char *(*get)(void *, void *, unsigned char *) =
        (const char *(*)(void *, void *, unsigned char *))t[169];
    void (*rel)(void *, void *, const char *) =
        (void (*)(void *, void *, const char *))t[170];
    unsigned char copy = 0;
    const char *k;
    const char *v;
    int r = def;
    (void)cls;
    if (!key)
        return def;
    k = get(env, key, &copy);
    v = zyg_prop_lookup(k);
    if (v)
        r = atoi(v);
    if (k)
        rel(env, key, k);
    return r;
}

static long long zyg_prop_get_long(void *env, void *cls, void *key,
                                   long long def)
{
    void **t = *(void ***)env;
    const char *(*get)(void *, void *, unsigned char *) =
        (const char *(*)(void *, void *, unsigned char *))t[169];
    void (*rel)(void *, void *, const char *) =
        (void (*)(void *, void *, const char *))t[170];
    unsigned char copy = 0;
    const char *k;
    const char *v;
    long long r = def;
    (void)cls;
    if (!key)
        return def;
    k = get(env, key, &copy);
    v = zyg_prop_lookup(k);
    if (v)
        r = atoll(v);
    if (k)
        rel(env, key, k);
    return r;
}

static int zyg_prop_get_bool(void *env, void *cls, void *key, int def)
{
    void **t = *(void ***)env;
    const char *(*get)(void *, void *, unsigned char *) =
        (const char *(*)(void *, void *, unsigned char *))t[169];
    void (*rel)(void *, void *, const char *) =
        (void (*)(void *, void *, const char *))t[170];
    unsigned char copy = 0;
    const char *k;
    const char *v;
    int r = def;
    (void)cls;
    if (!key)
        return def;
    k = get(env, key, &copy);
    v = zyg_prop_lookup(k);
    if (v)
        r = (v[0] == '1' || v[0] == 'y' || v[0] == 'Y' ||
             v[0] == 't' || v[0] == 'T');
    if (k)
        rel(env, key, k);
    return r;
}

static void zyg_prop_set(void *env, void *cls, void *key, void *val)
{
    (void)env;
    (void)cls;
    (void)key;
    (void)val;
}

/* android_net_LocalSocketImpl.getPeerCredentials_native is not present in
 * the register table of this libandroid_runtime (JNI lookup fails with
 * UnsatisfiedLinkError, which kills the zygote command loop just after the
 * first app-spawn connection).  Register a local implementation. */
static int zyg_fd_of(void *env, void *fdobj)
{
    void **t = *(void ***)env;
    void *(*getcls)(void *, void *) =
        (void *(*)(void *, void *))t[31];
    void *(*gfield)(void *, void *, const char *, const char *) =
        (void *(*)(void *, void *, const char *, const char *))t[94];
    int (*getint)(void *, void *, void *) =
        (int (*)(void *, void *, void *))t[100];
    void *fcls;
    void *fid;
    if (!fdobj)
        return -1;
    fcls = getcls(env, fdobj);
    if (!fcls)
        return -1;
    fid = gfield(env, fcls, "descriptor", "I");
    if (!fid)
        return -1;
    return getint(env, fdobj, fid);
}

static int zyg_readba_native(void *env, void *cls, void *jbuf, int off,
                             int len, void *fdobj)
{
    void **t = *(void ***)env;
    void *(*getcls)(void *, void *) =
        (void *(*)(void *, void *))t[31];
    void *(*gfield)(void *, void *, const char *, const char *) =
        (void *(*)(void *, void *, const char *, const char *))t[94];
    int (*getint)(void *, void *, void *) =
        (int (*)(void *, void *, void *))t[100];
    void *(*getarr)(void *, void *, unsigned char *) =
        (void *(*)(void *, void *, unsigned char *))t[184];
    void (*relarr)(void *, void *, void *, int) =
        (void (*)(void *, void *, void *, int))t[192];
    void *fcls;
    void *fid;
    void *buf;
    int fd, r;
    (void)cls;
    if (!fdobj || !jbuf)
        return -1;
    if (len <= 0)
        return 0;
    fcls = getcls(env, fdobj);
    if (!fcls)
        return -1;
    fid = gfield(env, fcls, "descriptor", "I");
    if (!fid)
        return -1;
    fd = getint(env, fdobj, fid);
    if (fd < 0)
        return -1;
    buf = getarr(env, jbuf, 0);
    if (!buf)
        return -1;
    r = (int)read(fd, (char *)buf + off, (size_t)len);
    relarr(env, jbuf, buf, 0);
    return r > 0 ? r : -1;
}

static int zyg_read_native(void *env, void *cls, void *fdobj)
{
    int fd = zyg_fd_of(env, fdobj);
    unsigned char c = 0;
    int r;
    (void)cls;
    if (fd < 0)
        return -1;
    r = (int)read(fd, &c, 1);
    return r == 1 ? (int)c : -1;
}

static void zyg_write_native(void *env, void *cls, int b, void *fdobj)
{
    int fd = zyg_fd_of(env, fdobj);
    char c = (char)b;
    (void)cls;
    if (fd >= 0)
        write(fd, &c, 1);
}

static void zyg_writeba_native(void *env, void *cls, void *jbuf, int off,
                               int len, void *fdobj)
{
    void **t = *(void ***)env;
    void *(*getarr)(void *, void *, unsigned char *) =
        (void *(*)(void *, void *, unsigned char *))t[184];
    void (*relarr)(void *, void *, void *, int) =
        (void (*)(void *, void *, void *, int))t[192];
    void *buf;
    int fd;
    (void)cls;
    if (len <= 0 || !jbuf)
        return;
    fd = zyg_fd_of(env, fdobj);
    if (fd < 0)
        return;
    buf = getarr(env, jbuf, 0);
    if (!buf)
        return;
    write(fd, (char *)buf + off, (size_t)len);
    relarr(env, jbuf, buf, 2);      /* JNI_ABORT */
}

static void *zyg_peer_credentials(void *env, void *cls, void *fdobj)
{
    void **t = *(void ***)env;
    void *(*fc)(void *, const char *) =
        (void *(*)(void *, const char *))t[6];
    void *(*gmid)(void *, void *, const char *, const char *) =
        (void *(*)(void *, void *, const char *, const char *))t[33];
    void *(*newobj)(void *, void *, void *, ...) =
        (void *(*)(void *, void *, void *, ...))t[28];
    void *c;
    void *m;
    (void)cls;
    (void)fdobj;
    c = fc(env, "android/net/Credentials");
    if (!c)
        return 0;
    m = gmid(env, c, "<init>", "(III)V");
    if (!m)
        return 0;
    return newobj(env, c, m, (int)getpid(), 1000, 1000);
}

static void zyg_noop_any(void *env, void *cls, ...)
{
    (void)env;
    (void)cls;
}

static int zyg_false_any(void *env, void *cls, ...)
{
    (void)env;
    (void)cls;
    return 0;
}

static void call_static_void(void *env, const char *cls, const char *name,
                             const char *sig)
{
    void **t = *(void ***)env;
    void *(*fc)(void *, const char *) =
        (void *(*)(void *, const char *))t[6];
    void *(*gsmid)(void *, void *, const char *, const char *) =
        (void *(*)(void *, void *, const char *, const char *))t[113];
    void (*csvm)(void *, void *, void *) =
        (void (*)(void *, void *, void *))t[141];
    void (*excclear)(void *) = (void (*)(void *))t[17];
    void *c;
    void *m;
    if (!env)
        return;
    c = fc(env, cls);
    if (!c) {
        SAY("CALLSTATIC: no class ");
        write(2, cls, strlen(cls));
        SAY("\n");
        if (excclear)
            excclear(env);
        return;
    }
    m = gsmid(env, c, name, sig);
    if (!m) {
        SAY("CALLSTATIC: no method ");
        write(2, cls, strlen(cls));
        SAY(".");
        write(2, name, strlen(name));
        SAY("\n");
        if (excclear)
            excclear(env);
        return;
    }
    csvm(env, c, m);
    SAY("CALLSTATIC: ");
    write(2, cls, strlen(cls));
    SAY(".");
    write(2, name, strlen(name));
    SAY("\n");
}

static long long zyg_zero_any(void *env, void *cls, ...)
{
    (void)env;
    (void)cls;
    return 0;
}

/* Re-register the LocalSocketImpl natives after the real libandroid_runtime
 * registration.  This build's register table either omits several of them or
 * installs implementations that rely on Linux recvmsg/ancillary handling
 * (QNX returns ELOOP). */
static void register_lsocket_natives(void *env)
{
    void **t = *(void ***)env;
    void *(*fc)(void *, const char *) =
        (void *(*)(void *, const char *))t[6];
    int (*rn)(void *, void *, const void *, int) =
        (int (*)(void *, void *, const void *, int))t[215];
    struct zyg_jni_native m[5];
    void *cls = fc(env, "android/net/LocalSocketImpl");
    m[0].name = "getPeerCredentials_native";
    m[0].sig = "(Ljava/io/FileDescriptor;)Landroid/net/Credentials;";
    m[0].fn = (void *)zyg_peer_credentials;
    m[1].name = "readba_native";
    m[1].sig = "([BIILjava/io/FileDescriptor;)I";
    m[1].fn = (void *)zyg_readba_native;
    m[2].name = "write_native";
    m[2].sig = "(ILjava/io/FileDescriptor;)V";
    m[2].fn = (void *)zyg_write_native;
    m[3].name = "writeba_native";
    m[3].sig = "([BIILjava/io/FileDescriptor;)V";
    m[3].fn = (void *)zyg_writeba_native;
    m[4].name = "read_native";
    m[4].sig = "(Ljava/io/FileDescriptor;)I";
    m[4].fn = (void *)zyg_read_native;
    if (cls) {
        SAY("ZYG: RegisterNatives LocalSocketImpl -> ");
        say_num("", rn(env, cls, m, 5));
        SAY("\n");
    }
    {
        struct zyg_jni_native nm[1];
        void *ncls = fc(env, "android/net/NetworkUtils");
        nm[0].name = "setAllowNetworkingForProcess";
        nm[0].sig = "(Z)V";
        nm[0].fn = (void *)zyg_noop_any;
        if (ncls) {
            SAY("ZYG: RegisterNatives NetworkUtils -> ");
            say_num("", rn(env, ncls, nm, 1));
            SAY("\n");
        }
    }
    {
        struct zyg_jni_native lm[1];
        void *lcls = fc(env, "android/util/Log");
        lm[0].name = "isLoggable";
        lm[0].sig = "(Ljava/lang/String;I)Z";
        lm[0].fn = (void *)zyg_false_any;
        if (lcls) {
            SAY("ZYG: RegisterNatives Log.isLoggable -> ");
            say_num("", rn(env, lcls, lm, 1));
            SAY("\n");
        }
    }
    {
        struct zyg_jni_native sm[1];
        void *scls = fc(env, "android/app/admin/SecurityLog");
        sm[0].name = "isLoggingEnabled";
        sm[0].sig = "()Z";
        sm[0].fn = (void *)zyg_false_any;
        if (scls) {
            SAY("ZYG: RegisterNatives SecurityLog -> ");
            say_num("", rn(env, scls, sm, 1));
            SAY("\n");
        }
    }
}

static void *a11_fake_ctx(void *env, void *cls)
{
    void **t = *(void ***)env;
    void *(*fc)(void *, const char *) =
        (void *(*)(void *, const char *))t[6];
    void *(*gsmid)(void *, void *, const char *, const char *) =
        (void *(*)(void *, void *, const char *, const char *))t[113];
    void *(*csom)(void *, void *, void *) =
        (void *(*)(void *, void *, void *))t[114];
    void *c;
    void *m;
    (void)cls;
    c = fc(env, "FakeServiceManager");
    if (!c)
        return 0;
    m = gsmid(env, c, "get", "()Landroid/os/IBinder;");
    if (!m)
        return 0;
    return csom(env, c, m);
}

static void *zyg_null3(void *env, void *cls, void *a, void *b, int c)
{
    (void)env;
    (void)cls;
    (void)a;
    (void)b;
    (void)c;
    return 0;
}

static int zyg_minus_one(void *env, void *cls)
{
    (void)env;
    (void)cls;
    return -1;
}

static long long zyg_dummy_long(void *env, void *cls)
{
    (void)env;
    (void)cls;
    /* Never hand Java a small fake pointer: ColorSpace/SystemSensorManager
     * wrap this value in a native object, and a real JNI path can interpret
     * it as a RefBase* and call incStrong(0x1000). */
    return 0;
}

static long long zyg_zero_long(void *env, void *cls)
{
    (void)env;
    (void)cls;
    return 0;
}

/* ColorSpace$Rgb requires a non-zero native pointer, but the real
 * libandroid_runtime color-space path returns 0 in this QNX graphics
 * environment.  Hand Java a real malloc block plus a free() finalizer; the
 * DisplayManager only needs the Java color-space data. */
static long long zyg_color_dummy_long(void *env, void *cls)
{
    void *p;
    (void)env;
    (void)cls;
    p = malloc(64);
    if (!p)
        return 0x10000000;
    memset(p, 0, 64);
    return (long long)(uintptr_t)p;
}

static long long zyg_color_finalizer(void *env, void *cls)
{
    (void)env;
    (void)cls;
    return (long long)(uintptr_t)&free;
}

static void *zyg_int2_array(void *env, void *cls)
{
    void **t = *(void ***)env;
    void *(*newarr)(void *, int) = (void *(*)(void *, int))t[176];
    (void)cls;
    return newarr(env, 2);
}

static void *fake_display_obj(void *env, const char *name, const char *sig)
{
    void **t = *(void ***)env;
    void *(*fclass)(void *, const char *) =
        (void *(*)(void *, const char *))t[6];
    void *(*gsmid)(void *, void *, const char *, const char *) =
        (void *(*)(void *, void *, const char *, const char *))t[113];
    void *(*csom)(void *, void *, void *) =
        (void *(*)(void *, void *, void *))t[114];
    void *c, *m;
    c = fclass(env, "FakeDisplay");
    if (!c)
        return 0;
    m = gsmid(env, c, name, sig);
    if (!m)
        return 0;
    return csom(env, c, m);
}

static int fake_display_int(void *env, const char *name)
{
    void **t = *(void ***)env;
    void *(*fclass)(void *, const char *) =
        (void *(*)(void *, const char *))t[6];
    void *(*gsmid)(void *, void *, const char *, const char *) =
        (void *(*)(void *, void *, const char *, const char *))t[113];
    int (*cint)(void *, void *, void *) =
        (int (*)(void *, void *, void *))t[129];
    void *c, *m;
    c = fclass(env, "FakeDisplay");
    if (!c)
        return 0;
    m = gsmid(env, c, name, "()I");
    if (!m)
        return 0;
    return cint(env, c, m);
}

static void *sc_ids(void *env, void *cls)
{
    (void)cls;
    return fake_display_obj(env, "ids", "()[J");
}

static void *sc_token(void *env, void *cls, long long id)
{
    (void)cls;
    (void)id;
    return fake_display_obj(env, "token", "()Landroid/os/IBinder;");
}

static void *sc_info(void *env, void *cls, void *tok)
{
    (void)cls;
    (void)tok;
    return fake_display_obj(env, "info",
        "()Landroid/view/SurfaceControl$DisplayInfo;");
}

static void *sc_configs(void *env, void *cls, void *tok)
{
    (void)cls;
    (void)tok;
    return fake_display_obj(env, "configs",
        "()[Landroid/view/SurfaceControl$DisplayConfig;");
}

static int sc_active(void *env, void *cls, void *tok)
{
    (void)cls;
    (void)tok;
    return fake_display_int(env, "activeConfig");
}

static int sc_colormode(void *env, void *cls, void *tok)
{
    (void)cls;
    (void)tok;
    return fake_display_int(env, "activeColorMode");
}

static void *sc_desired(void *env, void *cls, void *tok)
{
    (void)cls;
    (void)tok;
    return fake_display_obj(env, "desired",
        "()Landroid/view/SurfaceControl$DesiredDisplayConfigSpecs;");
}

static void *sc_colormodes(void *env, void *cls, void *tok)
{
    (void)cls;
    (void)tok;
    return fake_display_obj(env, "colorModes", "()[I");
}

static void *sc_hdr(void *env, void *cls, void *tok)
{
    (void)cls;
    (void)tok;
    return fake_display_obj(env, "hdr",
        "()Landroid/view/Display$HdrCapabilities;");
}

static int sc_false(void *env, void *cls, void *tok)
{
    (void)env;
    (void)cls;
    (void)tok;
    return 0;
}

static int sc_false_f(void *env, void *cls, void *tok, float f)
{
    (void)env;
    (void)cls;
    (void)tok;
    (void)f;
    return 0;
}

static void sc_noop_tok_int(void *env, void *cls, void *tok, int v)
{
    (void)env;
    (void)cls;
    (void)tok;
    (void)v;
}

static void sc_noop_tok_bool(void *env, void *cls, void *tok, int v)
{
    (void)env;
    (void)cls;
    (void)tok;
    (void)v;
}

static void *zyg_hwbinder_getservice(void *env, void *cls, void *a, void *b, int c)
{
    static int logged;
    void **t = *(void ***)env;
    void *(*fclass)(void *, const char *) =
        (void *(*)(void *, const char *))t[6];
    const char *(*gstr)(void *, void *, unsigned char *) =
        (const char *(*)(void *, void *, unsigned char *))t[169];
    void (*relstr)(void *, void *, const char *) =
        (void (*)(void *, void *, const char *))t[170];
    long (*thrownew)(void *, void *, const char *) =
        (long (*)(void *, void *, const char *))t[14];
    unsigned char iscopy = 0;
    const char *name = 0;
    (void)cls;
    (void)b;
    (void)c;
    if (a)
        name = gstr(env, a, &iscopy);
    /* The HIDL service manager itself: callers such as Watchdog catch
     * RemoteException and treat it as "no HALs"; returning null would NPE
     * inside Watchdog.getInterestingHalPids(). */
    if (name && strstr(name, "android.hidl.manager")) {
        void *ec = fclass(env, "android/os/RemoteException");
        if (ec)
            thrownew(env, ec, "no hwservicemanager");
        if (name)
            relstr(env, a, name);
        return 0;
    }
    if (name)
        relstr(env, a, name);
    /* Every other HAL: absent (null) is the normal path; callers such as
     * OemLockService.isHalPresent() do not catch RemoteException. */
    if (!logged) {
        SAY("HWBINDER getService -> null (HAL absent)\n");
        logged = 1;
    }
    return 0;
}

static void zyg_noop(void *env, void *cls)
{
    (void)env;
    (void)cls;
}

static int zyg_false(void *env, void *cls)
{
    (void)env;
    (void)cls;
    return 0;
}

static int zyg_neg1(void *env, void *cls)
{
    (void)env;
    (void)cls;
    return -1;
}

static int zyg_4096(void *env, void *cls)
{
    (void)env;
    (void)cls;
    return 4096;
}

/* android.os.Trace: tracing disabled, so all tag queries are false. */
static long long zyg_trace_tags(void *env, void *cls)
{
    (void)env;
    (void)cls;
    return 0;
}

static int zyg_trace_is_enabled(void *env, void *cls, long long tag)
{
    (void)env;
    (void)cls;
    (void)tag;
    return 0;
}

/* android.util.EventLog natives: no event log service on QNX. */
static int zyg_event_write(void *env, void *cls, int tag)
{
    (void)env;
    (void)cls;
    (void)tag;
    return 0;
}

/* Minimal android.os.MessageQueue backing store: a mutex + condvar pair.
 * The Java side owns the message list; native only has to block until
 * nativeWake() or the requested timeout. */
struct zy_mq {
    pthread_mutex_t mu;
    pthread_cond_t cv;
    int waking;
    int polling;
};

static long long zyg_mq_init(void *env, void *cls)
{
    struct zy_mq *q = (struct zy_mq *)calloc(1, sizeof(*q));
    (void)env;
    (void)cls;
    if (!q)
        return 0;
    pthread_mutex_init(&q->mu, 0);
    pthread_cond_init(&q->cv, 0);
    return (long long)(unsigned long)q;
}

static void zyg_mq_destroy(void *env, void *cls, long long ptr)
{
    struct zy_mq *q = (struct zy_mq *)(unsigned long)ptr;
    (void)env;
    (void)cls;
    if (!q)
        return;
    pthread_mutex_destroy(&q->mu);
    pthread_cond_destroy(&q->cv);
    free(q);
}

static void zyg_mq_poll(void *env, void *cls, long long ptr,
                        int timeout_ms)
{
    struct zy_mq *q = (struct zy_mq *)(unsigned long)ptr;
    (void)env;
    (void)cls;
    if (!q)
        return;
    pthread_mutex_lock(&q->mu);
    q->polling = 1;
    if (!q->waking && timeout_ms != 0) {
        if (timeout_ms < 0) {
            pthread_cond_wait(&q->cv, &q->mu);
        } else {
            struct timespec ts;
            clock_gettime(CLOCK_REALTIME, &ts);
            ts.tv_sec += timeout_ms / 1000;
            ts.tv_nsec += (long)(timeout_ms % 1000) * 1000000L;
            if (ts.tv_nsec >= 1000000000L) {
                ts.tv_sec++;
                ts.tv_nsec -= 1000000000L;
            }
            pthread_cond_timedwait(&q->cv, &q->mu, &ts);
        }
    }
    q->waking = 0;
    q->polling = 0;
    pthread_mutex_unlock(&q->mu);
}

static void zyg_mq_wake(void *env, void *cls, long long ptr)
{
    struct zy_mq *q = (struct zy_mq *)(unsigned long)ptr;
    (void)env;
    (void)cls;
    if (!q)
        return;
    pthread_mutex_lock(&q->mu);
    q->waking = 1;
    pthread_cond_broadcast(&q->cv);
    pthread_mutex_unlock(&q->mu);
}

static int zyg_mq_is_polling(void *env, void *cls, long long ptr)
{
    struct zy_mq *q = (struct zy_mq *)(unsigned long)ptr;
    (void)env;
    (void)cls;
    return q ? q->polling : 0;
}

static void zyg_mq_set_fd_events(void *env, void *cls, long long ptr,
                                 int fd, int events)
{
    (void)env;
    (void)cls;
    (void)ptr;
    (void)fd;
    (void)events;
}

/* android.os.Process helpers.  No-ops are correct for the priority/scheduling
 * natives during bring-up; the memory values are only cosmetic. */
static void zyg_mark_zygoteinit(void *env, void *cls)
{
    (void)env;
    (void)cls;
    SAY("ZYGINIT: nativeZygoteInit reached\n");
}

static void zyg_noop_long(void *env, void *cls, long long v)
{
    (void)env;
    (void)cls;
    (void)v;
}

static long long zyg_dummy_handle(void *env, void *cls, ...)
{
    (void)env;
    (void)cls;
    return 0x5a5a0000LL;
}

static void *zyg_null(void *env, void *cls)
{
    (void)env;
    (void)cls;
    return 0;
}

static int zyg_ok_int(void *env, void *cls)
{
    (void)env;
    (void)cls;
    return 0;
}

static void zyg_ok_many(void *env, void *cls, ...)
{
    (void)env;
    (void)cls;
}

static long long zyg_elapsed_cpu(void *env, void *cls)
{
    struct timespec ts;
    (void)env;
    (void)cls;
    clock_gettime(CLOCK_PROCESS_CPUTIME_ID, &ts);
    return (long long)ts.tv_sec * 1000LL + ts.tv_nsec / 1000000L;
}

static long long zyg_free_memory(void *env, void *cls)
{
    (void)env;
    (void)cls;
    return 512LL << 20;
}

static long long zyg_total_memory(void *env, void *cls)
{
    (void)env;
    (void)cls;
    return 2048LL << 20;
}

static int zyg_uid_for_name(void *env, void *cls, void *name)
{
    (void)env;
    (void)cls;
    (void)name;
    return -1;
}

static void zyg_send_signal(void *env, void *cls, int pid, int sig)
{
    static int (*qkill)(int, int);
    if (!qkill) {
        void *hl = dlopen("/proc/boot/libc.so.3", RTLD_NOW);
        qkill = hl ? (int (*)(int, int))dlsym(hl, "kill") : 0;
    }
    (void)env;
    (void)cls;
    if (qkill)
        qkill(pid, sig);
}

static void zyg_read_proc_lines(void *env, void *cls, void *path,
                                void *fields, void *sizes)
{
    void **t = *(void ***)env;
    int (*alen)(void *, void *) = (int (*)(void *, void *))t[171];
    long long *(*getlongs)(void *, void *, unsigned char *) =
        (long long *(*)(void *, void *, unsigned char *))t[188];
    void (*rellongs)(void *, void *, long long *, int) =
        (void (*)(void *, void *, long long *, int))t[196];
    unsigned char copy = 0;
    int n, i;
    long long *buf;
    (void)cls;
    (void)path;
    (void)fields;
    if (!sizes || !alen || !getlongs || !rellongs)
        return;
    n = alen(env, sizes);
    if (n <= 0)
        return;
    buf = getlongs(env, sizes, &copy);
    if (!buf)
        return;
    for (i = 0; i < n; i++)
        buf[i] = 0;
    rellongs(env, sizes, buf, copy ? 2 : 0);
}
/* com.android.internal.os.Zygote early-init natives (libandroid_runtime). */
static int zyg_zygote_tagged(void *env, void *cls)
{
    (void)env;
    (void)cls;
    return 0;
}

static int zyg_zygote_parse_sigchld(void *env, void *cls, void *in,
                                    int len, void *out)
{
    (void)env;
    (void)cls;
    (void)in;
    (void)len;
    (void)out;
    return 0;
}

static int zyg_zygote_minus1(void *env, void *cls)
{
    (void)env;
    (void)cls;
    return -1;
}

static void ws1_call_probe(unsigned lr)
{
    Dl_info di;
    const char *mod = "?";
    unsigned off = 0;
    char b[256];
    int n;
    if (dladdr((void *)lr, &di) && di.dli_fname) {
        mod = di.dli_fname;
        off = (unsigned)(lr - (unsigned long)di.dli_fbase);
    }
    n = snprintf(b, sizeof(b), "WS1CALL lr=%08x %s+%06x\n",
                 lr, mod, off);
    if (n > 0)
        write(2, b, (size_t)n);
    _exit(42);
}

static void patch_ws1_stub(void)
{
    void *hl = dlopen(A11_HOME_PATH("shim/libc.so"), RTLD_NOW);
    void *slots = hl ? dlsym(hl, "ws1_slots") : 0;
    unsigned long base, stub;
    unsigned char *s;
    void *page;
    if (!slots) {
        SAY("WS1STUB: no slots\n");
        return;
    }
    base = (unsigned long)slots - 0x32e48UL;
    stub = base + 0x1bf98UL;
    page = (void *)(stub & ~0xfffUL);
    if (mprotect(page, 0x1000, PROT_READ | PROT_WRITE | PROT_EXEC) != 0) {
        SAY("WS1STUB: mprotect failed\n");
        return;
    }
    s = (unsigned char *)stub;
    *(unsigned short *)(s + 0) = 0xb500;   /* push {lr} */
    *(unsigned short *)(s + 2) = 0x4670;   /* mov r0, lr */
    *(unsigned short *)(s + 4) = 0x4900;   /* ldr r1, [pc, #0] */
    *(unsigned short *)(s + 6) = 0x4788;   /* blx r1 */
    *(unsigned int *)(s + 8) = (unsigned int)(unsigned long)ws1_call_probe;
    *(unsigned short *)(s + 12) = 0xbd00;  /* pop {pc} */
    __builtin___clear_cache((char *)s, (char *)s + 14);
    mprotect(page, 0x1000, PROT_READ | PROT_EXEC);
    SAY("WS1STUB: installed\n");
    {
        void *hj = dlopen("libjavacore.so", RTLD_NOW);
        void *sym = hj ? dlsym(hj, "JNI_OnLoad") : 0;
        Dl_info di;
        if (sym && dladdr(sym, &di) && di.dli_fbase) {
            unsigned *got = (unsigned *)((char *)di.dli_fbase + 0x274e8);
            char b[160];
            int n = snprintf(b, sizeof(b),
                             "WS1STUB base=%p got=%08x stub=%08x\n",
                             di.dli_fbase, *got, (unsigned)stub);
            if (n > 0) write(2, b, (size_t)n);
        }
    }
}

/* Bind selected ws1 trampoline slots straight to liba11compat.  Libraries
 * loaded after interpose_pthreads() never get their GOT patched, so their
 * calls would otherwise enter the shim's resolver (and spin on symbols with
 * no QNX binding).  Patching the slots themselves covers every caller. */
static void *a11_ifaddrs_stub(void)
{
    static void *stub;
    if (!stub) {
        unsigned char *p = (unsigned char *)mmap(
            0, 0x1000, PROT_READ | PROT_WRITE | PROT_EXEC,
            MAP_ANON | MAP_PRIVATE, -1, 0);
        if (p != MAP_FAILED) {
            /* Thumb: movs r1,#0; str r1,[r0]; movs r0,#0; bx lr */
            p[0] = 0x00; p[1] = 0x21;
            p[2] = 0x01; p[3] = 0x60;
            p[4] = 0x00; p[5] = 0x20;
            p[6] = 0x70; p[7] = 0x47;
            __builtin___clear_cache((char *)p, (char *)p + 8);
            stub = (void *)((unsigned long)p | 1UL);
        }
    }
    return stub;
}

static void patch_ws1_slots(void)
{
    void *hshim = dlopen(A11_HOME_PATH("shim/libc.so"), RTLD_NOW);
    void *hc = dlopen("liba11compat.so", RTLD_NOW | RTLD_GLOBAL);
    unsigned *nslots;
    struct ws1_slot_lite *slots;
    static const char *names[] = {
        "getsockname", "getpeername", "getsockopt", "setsockopt",
        "accept", "sendmsg", "recvmsg",
        "__gnu_strerror_r", "strerror_r",
        "__cxa_throw", "__cxa_rethrow", "__cxa_pure_virtual",
        "abort",
        "__read_chk", "__pread_chk", "__write_chk",
        "__strncpy_chk2", "__strncpy_chk",
        "readdir", "readdir64", "opendir", "fdopendir",
        "sysconf", "mmap", "mmap64", "mprotect",
        "open", "open64", "openat", "ioctl", "rename", "renameat",
        "setjmp", "longjmp", "sigsetjmp", "siglongjmp",
        "__ctype_get_mb_cur_max", "vasprintf", "getrandom",
        "pthread_once", "getauxval", "getifaddrs", "freeifaddrs",
        "android_getaddrinfofornet", "android_getaddrinfofornetcontext",
        "getaddrinfo", "freeaddrinfo",
        "android_set_abort_message", "android_get_abort_message",
        "eventfd_write", "eventfd_read",
        "read", "close",
    };
    unsigned i;
    int j, patched = 0;
    if (!hshim || !hc) {
        SAY("WS1SLOTS: missing handle\n");
        return;
    }
    nslots = (unsigned *)dlsym(hshim, "ws1_nslots");
    slots = (struct ws1_slot_lite *)dlsym(hshim, "ws1_slots");
    if (!nslots || !slots) {
        SAY("WS1SLOTS: no table\n");
        return;
    }
    g_slot_tab = slots;
    g_slot_n = *nslots;
    for (i = 0; i < *nslots && i < 4096; i++) {
        if (!slots[i].ptr || !slots[i].name)
            continue;
        if (!strcmp(slots[i].name, "pthread_mutex_lock") ||
            !strcmp(slots[i].name, "pthread_mutex_unlock") ||
            !strcmp(slots[i].name, "__futex_wait") ||
            !strcmp(slots[i].name, "__ctype_get_mb_cur_max")) {
            Dl_info di;
            void *cur = *slots[i].ptr;
            char b[256];
            int bn;
            const char *fn = "?";
            unsigned long off = 0;
            if (cur && dladdr(cur, &di) && di.dli_fname) {
                fn = di.dli_fname;
                off = (unsigned long)cur - (unsigned long)di.dli_fbase;
            }
            bn = snprintf(b, sizeof(b), "SLOTDBG %s idx=%u cur=%p %s+%lx\n",
                          slots[i].name, i, cur, fn, off);
            if (bn > 0)
                write(2, b, (size_t)bn);
        }
        for (j = 0; j < (int)(sizeof(names) / sizeof(names[0])); j++) {
            char alt[64];
            void *fn;
            int len;
            if (strcmp(slots[i].name, names[j]) != 0)
                continue;
            if (!strcmp(names[j], "getifaddrs") &&
                getenv("A11_STUB_IFADDRS")) {
                void *st = a11_ifaddrs_stub();
                if (st) {
                    *slots[i].ptr = st;
                    patched++;
                    break;
                }
            }
            len = snprintf(alt, sizeof(alt), "a11_%s", names[j]);
            fn = (len > 0 && len < (int)sizeof(alt)) ? dlsym(hc, alt) : 0;
            if (!fn)
                fn = dlsym(hc, names[j]);
            if (fn) {
                *slots[i].ptr = fn;
                patched++;
            }
            break;
        }
    }
    say_num("WS1SLOTS patched=", patched);
    {
        static const char *dbg[] = {
            "pthread_mutex_lock", "pthread_mutex_unlock", "__futex_wait"
        };
        unsigned k;
        for (k = 0; k < sizeof(dbg) / sizeof(dbg[0]); k++) {
            void *p = dlsym(RTLD_DEFAULT, dbg[k]);
            Dl_info di;
            char b[256];
            int bn;
            const char *fn = "?";
            unsigned long off = 0;
            if (p && dladdr(p, &di) && di.dli_fname) {
                fn = di.dli_fname;
                off = (unsigned long)p - (unsigned long)di.dli_fbase;
            }
            bn = snprintf(b, sizeof(b), "DLSYMDEF %s = %p %s+%lx\n",
                          dbg[k], p, fn, off);
            if (bn > 0)
                write(2, b, (size_t)bn);
            p = dlsym(hshim, dbg[k]);
            fn = "?";
            off = 0;
            if (p && dladdr(p, &di) && di.dli_fname) {
                fn = di.dli_fname;
                off = (unsigned long)p - (unsigned long)di.dli_fbase;
            }
            bn = snprintf(b, sizeof(b), "DLSYMSHIM %s = %p %s+%lx\n",
                          dbg[k], p, fn, off);
            if (bn > 0)
                write(2, b, (size_t)bn);
        }
    }
}
/* Watch the ws1 shim's binding slots and name any that resolved to the
 * unimplemented-symbol spin stub.  Runs in the forked child (the miss happens
 * there); the shim's own one-shot miss flag was already consumed pre-fork. */
static void *slot_watch_thread(void *arg)
{
    static unsigned char seen[4096];
    unsigned *nslots;
    struct ws1_slot_lite *slots;
    unsigned long base, stub;
    void *hl;
    (void)arg;
    hl = dlopen(A11_HOME_PATH("shim/libc.so"), RTLD_NOW);
    nslots = hl ? (unsigned *)dlsym(hl, "ws1_nslots") : 0;
    slots = hl ? (struct ws1_slot_lite *)dlsym(hl, "ws1_slots") : 0;
    if (!nslots || !slots) {
        SAY("SLOTWATCH: no ws1_slots\n");
        return 0;
    }
    base = (unsigned long)slots - 0x32e48UL;
    stub = base + 0x1bf98UL;
    SAY("SLOTWATCH: start\n");
    for (;;) {
        unsigned i, n = *nslots;
        for (i = 0; i < n && i < 4096; i++) {
            void *p = slots[i].ptr ? *slots[i].ptr : 0;
            if (p && ((unsigned long)p & ~1UL) == stub && !seen[i] &&
                slots[i].name) {
                char b[160];
                int k = snprintf(b, sizeof(b), "SLOTMISS %u %s\n", i,
                                 slots[i].name);
                if (k > 0)
                    write(2, b, (size_t)k);
                seen[i] = 1;
            }
        }
        {
            struct timespec ts;
            ts.tv_sec = 2;
            ts.tv_nsec = 0;
            nanosleep(&ts, 0);
        }
    }
    return 0;
}
/* Child-side runtime reinit that libandroid_runtime normally performs inside
 * nativeForkSystemServer: Zygote.callPostForkChildHooks() ->
 * ZygoteHooks.nativePostForkChild(), which creates the region space and
 * converts the forked heap out of zygote mode.  Without it the child aborts
 * with "No region space mem map" on the first GC. The token is the current
 * art::Thread*, found through JNIEnvExt::SelfOffset. */
static unsigned g_self_off = 20;
static void zyg_selfoff_init(void)
{
    static int done;
    void *hl;
    unsigned (*selfoff)(unsigned);
    if (done)
        return;
    done = 1;
    hl = dlopen("libart.so", RTLD_NOW);
    selfoff = hl ? (unsigned (*)(unsigned))dlsym(
                       hl, "_ZN3art9JNIEnvExt10SelfOffsetEj") : 0;
    if (selfoff)
        g_self_off = selfoff(4);
}

static void a11_afw_init(void)
{
    static int done;
    void *h;
    unsigned long base = 0;
    int i;
    if (done)
        return;
    done = 1;
    h = dlopen("libandroidfw.so", RTLD_NOW | RTLD_GLOBAL);
    if (!h) {
        SAY("AFWINIT: dlopen failed\n");
        return;
    }
    {
        void *s = dlsym(h, "_ZNK7android9ApkAssets10IsUpToDateEv");
        Dl_info di;
        if (s && dladdr(s, &di) && di.dli_fbase)
            base = (unsigned long)di.dli_fbase;
    }
    if (!base) {
        load_maps();
        for (i = 0; i < g_nmaps; i++) {
            if (strstr(g_maps[i].name, "androidfw")) {
                base = g_maps[i].base;
                break;
            }
        }
    }
    if (!base) {
        SAY("AFWINIT: no base\n");
        return;
    }
    {
        void (*fn)(void) = (void (*)(void))(base + 0x25dc8 + 1);
        fn();
    }
    SAY("AFWINIT: called\n");
}

static void a11_interpose_loaded(void)
{
    load_maps();
    interpose_pthreads();
}

static void *g_art_handle;
static JavaVM *g_player_vm;
extern void a11_set_java_vm(void *vm);
extern void *a11_find_loaded_handle(const char *path);

/* Cache art::Thread::pthread_key_self_ so tls_fixup can recover a thread's
 * Thread* when the bionic TLS self slot at tp+0x1c reads back as null. */
static void set_art_self_key(void *h)
{
    void *k = h ? dlsym(h, "_ZN3art6Thread17pthread_key_self_E") : 0;
    g_art_self_key = (pthread_key_t *)k;
    if (!k)
        SAY("ARTKEY: pthread_key_self_ not found\n");
}

/* QNX fork() hands the child clean file-backed code pages, so every runtime
 * patch made in the parent has to be re-applied after the fork. */
static void install_refbase_got_guards(void);

/* libandroid_runtime exposes AndroidRuntime::mJavaVM, which is normally set by
 * AndroidRuntime::start().  The probe calls JNI_CreateJavaVM directly, so the
 * static stays null; any libandroid_runtime code that uses
 * AndroidRuntime::getJNIEnv() (e.g. the JNIAudioPortCallback destructor)
 * dereferences null.  Publish our VM just like app_process would. */
/* CursorWindow's default size is the 2 MB config_cursorWindowSize resource.
 * Repeated SQLite queries (PhoneWindowManager/LineageSettings, package
 * settings, ...) allocate a new window each time; on QNX the finalizers do
 * not reliably unmap them and system_server exhausts native memory.  Set the
 * (private, non-final) static override once in the zygote so every child
 * inherits 128 KB windows. */
static void set_cursor_window_size(void *env, int size)
{
    void **t = *(void ***)env;
    void *(*fc)(void *, const char *) =
        (void *(*)(void *, const char *))t[6];
    void *(*gsfid)(void *, void *, const char *, const char *) =
        (void *(*)(void *, void *, const char *, const char *))t[144];
    void (*ssif)(void *, void *, void *, int) =
        (void (*)(void *, void *, void *, int))t[159];
    void *cls;
    void *fid;
    if (!env)
        return;
    cls = fc(env, "android/database/CursorWindow");
    if (!cls)
        return;
    fid = gsfid(env, cls, "sCursorWindowSize", "I");
    if (!fid)
        return;
    ssif(env, cls, fid, size);
    SAY("CWSIZE: 128k\n");
}

static void set_androidruntime_javavm(void *vm)
{
    void *hr = dlopen("libandroid_runtime.so", RTLD_NOW);
    void **slot = hr ? (void **)dlsym(hr,
        "_ZN7android14AndroidRuntime7mJavaVME") : 0;
    if (slot) {
        *slot = vm;
        SAY("ARVM: mJavaVM set\n");
    } else {
        SAY("ARVM: no mJavaVM symbol\n");
    }
}

static void reapply_code_patches(const char *who)
{
    void *h = g_art_handle;
    char b[96];
    int n;
    if (!h)
        h = dlopen("libart.so", RTLD_NOW);
    load_maps();
    set_art_self_key(h);
    patch_stackchk();
    patch_ws1_unimpl();
    patch_ws1_glue();
    install_ws1_resolve_hook();
    clear_ws1_stub_slots();
    if (h) {
        a11_install_tls();
        /* install_defineclass_lock(h); */
        install_setupclass_probe(h);
        install_artbase_zero_hooks();
        /* patch_art_tls(h); reverted: blind mrc scan hits literal pools */
        patch_skip_canary(h);
        patch_skip_jni_canary(h);
        patch_thread_started(h);
        patch_runtime_abort(h);
        patch_fault_manager(h);
        patch_sentinel_check(h);
        if (!getenv("A11_IMAGE"))
            patch_skip_init_from_image(h);
        else {
            patch_force_boot_image(h);
            patch_return_false(h,
                "_ZN3art11ClassLinker16InitWithoutImageENSt3__16vectorINS1_10unique_ptrIKNS_7DexFileENS1_14default_deleteIS5_EEEENS1_9allocatorIS8_EEEEPNS1_12basic_stringIcNS1_11char_traitsIcEENS9_IcEEEE",
                "NOIMGPATCH");
        }
        patch_skip_root_clinits(h);
        patch_noop_symbol(h,
            "_ZN3art7Runtime14RunRootClinitsEPNS_6ThreadE", "RCLINITPATCH");
        patch_noop_symbol(h,
            "_ZN3art23ScopedThreadStateChange33ScopedThreadChangeDestructorCheckEv",
            "CHECKPATCH");
        patch_prefork_check(h);
        patch_unwind_exidx();
    }
    patch_qnx_slots();
    {
        void *hcrypto = dlopen("libcrypto.so", RTLD_NOW);
        if (hcrypto)
            patch_return_true(hcrypto, "BORINGSSL_self_test", "FIPSPATCH");
    }
    n = snprintf(b, sizeof(b), "REPATCH %s done\n", who);
    if (n > 0)
        write(2, b, (size_t)n);
    a11_interpose_loaded();
    ensure_flat_stubs();
}

static void *g_child_main_pthread;

/* Some Java wrappers end up holding small fake "native" tokens (the fake
 * SurfaceControl/ColorSpace JNI returns 0 now, but a stale 0x1000 can still
 * reach RefBase::incStrong from libandroid_runtime).  Guard the GOT slots in
 * libandroid_runtime: small pointers are ignored, real objects go through. */
static void (*g_real_incstrong)(void *, const void *);
static void (*g_real_decstrong)(void *, const void *);
static int g_refreject_logged;

/* Log the first few rejected fake refs: identifies the caller that still
 * hands a small token to RefBase, without letting it crash the process. */
static void refreject(const char *what, void *self, void *id, void *ra)
{
    char b[288];
    const char *nm = "?";
    unsigned long off = 0;
    int n, i;
    if (g_refreject_logged >= 8)
        return;
    g_refreject_logged++;
    for (i = 0; i < g_nmaps; i++) {
        if ((unsigned long)ra >= g_maps[i].start &&
            (unsigned long)ra < g_maps[i].end) {
            nm = g_maps[i].name;
            off = (unsigned long)ra - g_maps[i].base;
            break;
        }
    }
    n = snprintf(b, sizeof(b),
                 "REFREJECT %s self=%p id=%p ra=%p %s+%lx pid=%d\n",
                 what, self, id, ra, nm, off, (int)getpid());
    if (n > 0)
        write(2, b, (size_t)n);
}

static void a11_incstrong_guard(void *self, const void *id)
{
    unsigned long s = (unsigned long)self;
    unsigned long refs;
    /* Small values are the fabricated JNI tokens (0x1000, 0x10004, ...).
     * QNX's /proc/self/mappings does not list anonymous mappings in a form
     * load_maps() can use, so sc_range_known() rejects real heap RefBases
     * (observed self=0xb71ac88 on the ART heap); only screen out the fake
     * token range instead. */
    if (s < 0x1000000UL) {
        refreject("inc-low", self, (void *)id, __builtin_return_address(0));
        return;
    }
    refs = *(unsigned long *)(s + 4);
    if (refs < 0x1000000UL) {
        refreject("inc-badrefs", self, (void *)id,
                  __builtin_return_address(0));
        return;
    }
    if (g_real_incstrong)
        g_real_incstrong(self, id);
}

static void a11_decstrong_guard(void *self, const void *id)
{
    unsigned long s = (unsigned long)self;
    unsigned long refs;
    if (s < 0x1000000UL) {
        refreject("dec-low", self, (void *)id, __builtin_return_address(0));
        return;
    }
    refs = *(unsigned long *)(s + 4);
    if (refs < 0x1000000UL) {
        refreject("dec-badrefs", self, (void *)id,
                  __builtin_return_address(0));
        return;
    }
    if (g_real_decstrong)
        g_real_decstrong(self, id);
}

/* Replace a PLT veneer with an absolute jump to our guard.  Every call to
 * inc/decStrong from libandroid_runtime goes through these 16-byte stubs, so
 * this works even while the GOT slot is still unresolved (the lazy resolver
 * never runs and cannot overwrite the guard). */
static void refbase_patch_plt(unsigned long addr, void *guard, const char *what)
{
    unsigned long page = addr & ~0xfffUL;
    unsigned int *code = (unsigned int *)addr;
    if (mprotect((void *)page, 0x1000, PROT_READ | PROT_WRITE | PROT_EXEC) != 0) {
        SAY("REFGUARD: plt mprotect failed for ");
        SAY(what);
        SAY("\n");
        return;
    }
    code[0] = 0xe51ff004UL;              /* ldr pc, [pc, #-4] */
    code[1] = (unsigned int)(unsigned long)guard;
    __builtin___clear_cache((char *)addr, (char *)addr + 8);
    mprotect((void *)page, 0x1000, PROT_READ | PROT_EXEC);
}

static void install_refbase_got_guards(void)
{
    void *hr = dlopen("libandroid_runtime.so", RTLD_NOW);
    void *hs = dlopen("libutils.so", RTLD_NOW);
    void *inc = hs ? dlsym(hs, "_ZNK7android7RefBase9incStrongEPKv") : 0;
    void *dec = hs ? dlsym(hs, "_ZNK7android7RefBase9decStrongEPKv") : 0;
    Dl_info di;
    unsigned long base = 0;
    unsigned long *slot;
    unsigned long page;
    if (!hr || !hs || !inc || !dec) {
        SAY("REFGUARD: missing symbols\n");
        return;
    }
    /* dli_fbase is the load bias; g_maps' name parsing is unreliable on QNX
     * (the mappings file has extra fields), and a wrong base in zy479 wrote
     * into an unrelated library's page. */
    {
        void *anchor = dlsym(hr,
            "_ZN7android29register_android_view_SurfaceEP7_JNIEnv");
        if (!anchor)
            anchor = dlsym(hr, "JNI_OnLoad");
        if (!anchor || !dladdr(anchor, &di) || !di.dli_fbase) {
            SAY("REFGUARD: no runtime base\n");
            return;
        }
        base = (unsigned long)di.dli_fbase;
    }
    /* No load_maps() here: parsing QNX's per-page mappings file is O(n^2)
     * and can take minutes, which stalled the watcher while the main thread
     * was creating threads.  The guards only compare pointer values now, so
     * they do not need the map table. */
    g_real_incstrong = (void (*)(void *, const void *))inc;
    g_real_decstrong = (void (*)(void *, const void *))dec;
    /* Guard the PLT veneers (code) and the GOT slots (data).  This runs only
     * from the watcher thread, long after fork and with the loader idle, so
     * patching an unresolved GOT slot cannot race the resolver. */
    refbase_patch_plt(base + 0x109510UL, (void *)&a11_incstrong_guard,
                      "incStrong");
    refbase_patch_plt(base + 0x1087e0UL, (void *)&a11_decstrong_guard,
                      "decStrong");
    slot = (unsigned long *)(base + 0x11bd38UL);
    page = (unsigned long)slot & ~0xfffUL;
    if (mprotect((void *)page, 0x1000, PROT_READ | PROT_WRITE) == 0) {
        *slot = (unsigned long)&a11_incstrong_guard;
    }
    slot = (unsigned long *)(base + 0x11b9ecUL);
    page = (unsigned long)slot & ~0xfffUL;
    if (mprotect((void *)page, 0x1000, PROT_READ | PROT_WRITE) == 0) {
        *slot = (unsigned long)&a11_decstrong_guard;
    }
    SAY("REFGUARD: incStrong+decStrong PLT/GOT guarded\n");
}

static void *child_dump_thread(void *arg)
{
    struct timespec ts;
    (void)arg;
    ts.tv_sec = 30;
    ts.tv_nsec = 0;
    nanosleep(&ts, 0);
    SAY("CHILDDUMP: signalling main thread\n");
    pthread_kill((pthread_t)g_child_main_pthread, SIGABRT);
    return 0;
}

static void *installd_server_thread(void *arg)
{
    int s, c;
    struct sockaddr_un sa;
    const char *ipath = A11_RUN_PATH("installd.sock");
    (void)arg;
    unlink(ipath);
    s = socket(AF_UNIX, SOCK_STREAM, 0);
    if (s < 0) {
        SAY("INSTALLDSRV: socket failed\n");
        return 0;
    }
    memset(&sa, 0, sizeof(sa));
    sa.sun_family = AF_UNIX;
    strncpy(sa.sun_path, ipath,
            sizeof(sa.sun_path) - 1);
    if (bind(s, (struct sockaddr *)&sa, sizeof(sa)) != 0) {
        SAY("INSTALLDSRV: bind failed\n");
        close(s);
        return 0;
    }
    if (listen(s, 4) != 0) {
        SAY("INSTALLDSRV: listen failed\n");
        close(s);
        return 0;
    }
    SAY("INSTALLDSRV: listening\n");
    {
        void *hc = dlopen("/proc/boot/libc.so.3", RTLD_NOW);
        void *qa = hc ? dlsym(hc, "accept") : 0;
        for (;;) {
            unsigned char lb[4], rb[8];
            unsigned len, got;
            char cmd[4097];
            int n;
            c = qa ? ((int (*)(int, void *, void *))qa)(s, 0, 0) : -1;
            if (c < 0)
                continue;
        SAY("INSTALLDSRV: accept\n");
        for (;;) {
            n = 0;
            while (n < 4) {
                int r = read(c, lb + n, 4 - n);
                if (r <= 0)
                    break;
                n += r;
            }
            if (n < 4)
                break;
            len = (unsigned)lb[0] | ((unsigned)lb[1] << 8) |
                  ((unsigned)lb[2] << 16) | ((unsigned)lb[3] << 24);
            if (len > 4096)
                break;
            got = 0;
            while (got < len) {
                int r = read(c, cmd + got, (int)(len - got));
                if (r <= 0)
                    break;
                got += (unsigned)r;
            }
            if (got < len)
                break;
            cmd[len] = 0;
            {
                char b[200];
                int bn = snprintf(b, sizeof(b), "INSTALLDSRV: cmd=%.100s\n", cmd);
                if (bn > 0)
                    write(2, b, (size_t)bn);
            }
            memset(rb, 0, sizeof(rb));
            write(c, rb, sizeof(rb));
        }
        close(c);
    }
    }
    return 0;
}

static void *g_real_postforkchild;
static volatile int g_patches_applied;

/* Force the Java Typeface class (and its native default) to initialize in the
 * forked child.  Without this, system_server can reach a text-layout call with
 * gDefaultTypeface still null (libhwui asserts and then SIGSEGVs in
 * MinikinUtils::doLayout) even when /system/fonts is present, because nothing
 * has created a Typeface in that process yet. */
static void force_typeface_init(void *env)
{
    void **t = *(void ***)env;
    void *(*fclass)(void *, const char *) =
        (void *(*)(void *, const char *))t[6];
    void *(*gsfid)(void *, void *, const char *, const char *) =
        (void *(*)(void *, void *, const char *, const char *))t[144];
    void *(*gsof)(void *, void *, void *) =
        (void *(*)(void *, void *, void *))t[145];
    void *(*excp)(void *) = (void *(*)(void *))t[15];
    void (*excdesc)(void *) = (void (*)(void *))t[16];
    void (*excclear)(void *) = (void (*)(void *))t[17];
    void *cls, *fid, *obj;
    cls = fclass(env, "android/graphics/Typeface");
    if (!cls || excp(env)) {
        SAY("TYPEFACE: no class\n");
        if (excp(env)) { excdesc(env); excclear(env); }
        return;
    }
    fid = gsfid(env, cls, "DEFAULT", "Landroid/graphics/Typeface;");
    if (!fid || excp(env)) {
        SAY("TYPEFACE: no DEFAULT field\n");
        if (excp(env)) { excdesc(env); excclear(env); }
        return;
    }
    obj = gsof(env, cls, fid);
    if (excp(env)) {
        SAY("TYPEFACE: DEFAULT threw\n");
        excdesc(env);
        excclear(env);
        return;
    }
    say_num("TYPEFACE: DEFAULT -> ", obj != 0);
}

/* ---- boot completion watcher -------------------------------------------
 * This image has no SystemUI/Launcher, so no activity ever reports idle and
 * ActivityManagerService.finishBooting() is never called; boot stops right
 * before PHASE_BOOT_COMPLETED (1000).  Once AMS.systemReady() has set
 * mBooting, call IActivityManager.bootAnimationComplete() and
 * ActivityManagerInternal.finishBooting() from a helper thread to drive the
 * final phase.  The system-server class loader is installed by RuntimeInit
 * *after* the fork, so every lookup is retried until it resolves. */
static void *g_boot_vm;

static void *boot_complete_watcher(void *unused)
{
    void **vt, **jt;
    void *env = 0;
    int (*attach)(void *, void **, void *);
    void *(*fclass)(void *, const char *);
    void *(*gmeth)(void *, void *, const char *, const char *);
    void *(*gsmid)(void *, void *, const char *, const char *);
    void *(*sobj)(void *, void *, void *);
    void *(*sobjv)(void *, void *, ...);
    void *(*oobj)(void *, void *, void *);
    void *(*oobjv)(void *, void *, ...);
    void (*ovoid)(void *, void *, ...);
    int (*obool)(void *, void *, ...);
    void *(*excp)(void *);
    void (*excdesc)(void *);
    void (*excclear)(void *);
    void (*delref)(void *, void *);
    void *(*newstr)(void *, const char *);
    void *(*newobjA)(void *, void *, void *, void *);
    void (*cvoidA)(void *, void *, void *, void *);
    void (*cstaticA)(void *, void *, void *, void *);
    void (*cvoidS)(void *, void *, ...);
    void *(*gfield)(void *, void *, const char *, const char *);
    int (*gint)(void *, void *, void *);
    void *looper_cls, *am_cls, *thread_cls, *cl_cls, *ami_cls, *iam_cls;
    void *looper_mid, *am_mid, *thread_mid, *ccl_mid, *load_mid;
    void *looper = 0, *thread = 0, *loader = 0;
    void *ls_cls = 0, *getsvc_mid = 0, *ami = 0;
    void *isb_mid = 0, *fin_mid = 0, *boot_mid = 0, *am = 0;
    int i;
    (void)unused;
    if (!g_boot_vm)
        return 0;
    vt = *(void ***)g_boot_vm;
    attach = (int (*)(void *, void **, void *))vt[4];
    if (attach(g_boot_vm, (void **)&env, 0) != 0 || !env) {
        SAY("BOOTWATCH: attach failed\n");
        return 0;
    }
    jt = *(void ***)env;
    fclass = (void *(*)(void *, const char *))jt[6];
    gmeth = (void *(*)(void *, void *, const char *, const char *))jt[33];
    gsmid = (void *(*)(void *, void *, const char *, const char *))jt[113];
    sobj = (void *(*)(void *, void *, void *))jt[114];
    sobjv = (void *(*)(void *, void *, ...))jt[114];
    oobj = (void *(*)(void *, void *, void *))jt[34];
    oobjv = (void *(*)(void *, void *, ...))jt[34];
    ovoid = (void (*)(void *, void *, ...))jt[61];
    obool = (int (*)(void *, void *, ...))jt[37];
    excp = (void *(*)(void *))jt[15];
    excdesc = (void (*)(void *))jt[16];
    excclear = (void (*)(void *))jt[17];
    delref = (void (*)(void *, void *))jt[23];
    newstr = (void *(*)(void *, const char *))jt[167];
    newobjA = (void *(*)(void *, void *, void *, void *))jt[30];
    cvoidA = (void (*)(void *, void *, void *, void *))jt[63];
    cstaticA = (void (*)(void *, void *, void *, void *))jt[143];
    cvoidS = (void (*)(void *, void *, ...))jt[141];
    gfield = (void *(*)(void *, void *, const char *, const char *))jt[94];
    gint = (int (*)(void *, void *, void *))jt[100];
    (void)sobj; (void)sobjv; (void)oobj; (void)oobjv;

    looper_cls = fclass(env, "android/os/Looper");
    am_cls = fclass(env, "android/app/ActivityManager");
    thread_cls = fclass(env, "java/lang/Thread");
    cl_cls = fclass(env, "java/lang/ClassLoader");
    ami_cls = fclass(env, "android/app/ActivityManagerInternal");
    iam_cls = fclass(env, "android/app/IActivityManager");
    if (excp(env))
        excclear(env);
    if (!looper_cls || !am_cls || !thread_cls || !cl_cls || !ami_cls ||
        !iam_cls) {
        SAY("BOOTWATCH: class lookup failed\n");
        goto out;
    }
    looper_mid = gsmid(env, looper_cls, "getMainLooper",
                       "()Landroid/os/Looper;");
    am_mid = gsmid(env, am_cls, "getService",
                   "()Landroid/app/IActivityManager;");
    thread_mid = gmeth(env, looper_cls, "getThread", "()Ljava/lang/Thread;");
    ccl_mid = gmeth(env, thread_cls, "getContextClassLoader",
                    "()Ljava/lang/ClassLoader;");
    load_mid = gmeth(env, cl_cls, "loadClass",
                     "(Ljava/lang/String;)Ljava/lang/Class;");
    boot_mid = gmeth(env, iam_cls, "bootAnimationComplete", "()V");
    if (excp(env))
        excclear(env);
    if (!looper_mid || !am_mid || !thread_mid || !ccl_mid || !load_mid ||
        !boot_mid) {
        SAY("BOOTWATCH: method lookup failed\n");
        goto out;
    }

    /* Services' PHASE_BOOT_COMPLETED handlers create Handlers (e.g.
     * BatteryService -> LineageBatteryLights); give this thread a Looper so
     * those creations are legal. */
    {
        void *prep = gsmid(env, looper_cls, "prepare", "()V");
        if (prep) {
            cvoidS(env, looper_cls, prep);
            SAY("BOOTWATCH: looper prepared\n");
        }
        if (excp(env)) {
            excdesc(env);
            excclear(env);
        }
    }

    /* Wait for RuntimeInit to install the system-server PathClassLoader on
     * the main thread, then reach LocalServices/ActivityManagerInternal. */
    {
        void *ls_name = newstr(env, "com.android.server.LocalServices");
        for (i = 0; i < 900; i++) {
            void *old;
            if (!looper)
                looper = sobj(env, looper_cls, looper_mid);
            if (looper && !thread)
                thread = oobj(env, looper, thread_mid);
            if (thread) {
                old = loader;
                loader = oobj(env, thread, ccl_mid);
                if (old)
                    delref(env, old);
            }
            if (loader) {
                void *s = ls_cls;
                ls_cls = oobjv(env, loader, load_mid, ls_name);
                if (s)
                    delref(env, s);
                if (ls_cls && !excp(env)) {
                    getsvc_mid = gsmid(env, ls_cls, "getService",
                                       "(Ljava/lang/Class;)Ljava/lang/Object;");
                    if (getsvc_mid) {
                        ami = sobjv(env, ls_cls, getsvc_mid, ami_cls);
                        if (ami && !excp(env))
                            break;
                    }
                }
            }
            if (excp(env)) {
                /* Expected until RuntimeInit installs the system-server
                 * class loader; clear silently. */
                excclear(env);
            }
            sleep(2);
        }
        delref(env, ls_name);
    }
    if (i >= 900 || !ami) {
        SAY("BOOTWATCH: no ActivityManagerInternal\n");
        goto out;
    }
    isb_mid = gmeth(env, ami_cls, "isBooting", "()Z");
    fin_mid = gmeth(env, ami_cls, "finishBooting", "()V");
    if (excp(env))
        excclear(env);
    if (!isb_mid || !fin_mid) {
        SAY("BOOTWATCH: no boot methods\n");
        goto out;
    }
    for (i = 0; i < 1800; i++) {
        if (obool(env, ami, isb_mid))
            break;
        if (excp(env)) {
            excdesc(env);
            excclear(env);
        }
        sleep(2);
    }
    if (i >= 1800) {
        SAY("BOOTWATCH: never booting\n");
        goto out;
    }
    SAY("BOOTWATCH: booting -> finish\n");
    /* The first real incStrong call goes through the lazy PLT resolver and
     * overwrites the GOT slot we patched at fork time.  Re-apply the guards
     * now that the runtime has had minutes of binding activity. */
    install_refbase_got_guards();
    am = sobj(env, am_cls, am_mid);
    if (am && !excp(env)) {
        ovoid(env, am, boot_mid);
        if (excp(env)) {
            SAY("BOOTWATCH: bootAnimationComplete threw\n");
            excdesc(env);
            excclear(env);
        } else {
            SAY("BOOTWATCH: bootAnimationComplete ok\n");
        }
    }
    if (excp(env))
        excclear(env);
    /* finishBooting() blocks in ZYGOTE_PROCESS.bootCompleted() when the
     * single-threaded zygote server is busy forking an app (our environment
     * then never completes the socket read).  Dispatch PHASE_BOOT_COMPLETED
     * directly through SystemServiceManager, which is registered in
     * LocalServices, and mark the boot-complete properties. */
    {
        void *ssm_name = newstr(env, "com.android.server.SystemServiceManager");
        void *ssm_cls = oobjv(env, loader, load_mid, ssm_name);
        void *ssm = 0, *phase_fid = 0, *ssm_getsvc = 0;
        char b[192];
        int n;
        delref(env, ssm_name);
        if (ssm_cls && !excp(env)) {
            ssm_getsvc = gsmid(env, ls_cls, "getService",
                               "(Ljava/lang/Class;)Ljava/lang/Object;");
            if (ssm_getsvc)
                ssm = sobjv(env, ls_cls, ssm_getsvc, ssm_cls);
        }
        if (excp(env)) {
            SAY("BOOTWATCH: no SystemServiceManager\n");
            excdesc(env);
            excclear(env);
        }
        if (ssm) {
            phase_fid = gfield(env, ssm_cls, "mCurrentPhase", "I");
            n = snprintf(b, sizeof(b),
                         "BOOTWATCH: current phase %d (deferring 1000)\n",
                         phase_fid ? gint(env, ssm, phase_fid) : -999);
            if (n > 0)
                write(2, b, (size_t)n);
            /* ActivityTaskManagerService.postFinishBooting() calls
             * AMS.finishBooting(), which drives PHASE_BOOT_COMPLETED exactly
             * once.  Calling startBootPhase(1000) here as well makes the
             * framework throw "Next phase must be larger than previous"
             * and kills the system server.  A11Home now reports idle, so
             * defer this phase to the framework. */
            install_refbase_got_guards();
        }
        /* Mark boot complete for anything polling the properties. */
        if (excp(env))
            excclear(env);
        {
            void *prop_cls = fclass(env, "android/os/SystemProperties");
            void *prop_set = prop_cls ?
                gsmid(env, prop_cls, "set",
                      "(Ljava/lang/String;Ljava/lang/String;)V") : 0;
            if (prop_set) {
                union { long long j; int i; void *l; unsigned char z; }
                    jv3[2] __attribute__((aligned(8)));
                jv3[0].l = newstr(env, "sys.boot_completed");
                jv3[1].l = newstr(env, "1");
                cstaticA(env, prop_cls, prop_set, jv3);
                jv3[0].l = newstr(env, "dev.bootcomplete");
                cstaticA(env, prop_cls, prop_set, jv3);
                SAY("BOOTWATCH: boot properties set\n");
            }
            if (excp(env))
                excclear(env);
        }
        /* In-process HOME/package diagnostic: run after PHASE_BOOT_COMPLETED
         * and the boot properties so a PM lock stall cannot hold up the
         * boot phase.  Uses LocalServices/PackageManagerInternal through the
         * system-server class loader (the interface lives in services.jar). */
        {
            void *pkgcls = fclass(env, "PkgDiag2");
            if (pkgcls) {
                void *pmid = gsmid(env, pkgcls, "dump",
                                   "(Ljava/lang/ClassLoader;)V");
                if (pmid) {
                    union { long long j; int i; void *l;
                            unsigned char z; }
                        pj[1] __attribute__((aligned(8)));
                    pj[0].l = loader;
                    cstaticA(env, pkgcls, pmid, pj);
                    SAY("BOOTWATCH: PkgDiag2 called\n");
                }
            }
            if (excp(env)) {
                excdesc(env);
                excclear(env);
            }
        }
        /* Run the watcher thread's message queue so handlers created above
         * (e.g. LineageBatteryLights) can service their posted messages. */
        {
            void *loop_mid = gsmid(env, looper_cls, "loop", "()V");
            if (loop_mid) {
                SAY("BOOTWATCH: looper loop\n");
                cvoidS(env, looper_cls, loop_mid);
            }
            if (excp(env)) {
                SAY("BOOTWATCH: looper loop threw\n");
                excdesc(env);
                excclear(env);
            }
        }
    }
    (void)fin_mid;
out:
    {
        void (*detach)(void *) = (void (*)(void *))vt[5];
        if (detach)
            detach(g_boot_vm);
    }
    return 0;
}

static void start_boot_watcher(void *env)
{
    void *vm = 0;
    int (*getvm)(void *, void **);
    void **jt = *(void ***)env;
    pthread_t bt;
    getvm = (int (*)(void *, void **))jt[219];
    if (!getvm || getvm(env, &vm) != 0 || !vm) {
        SAY("BOOTWATCH: no JavaVM\n");
        return;
    }
    g_boot_vm = vm;
    /* Use the compat thread wrapper: it installs the bionic TLS block that
     * ART's AttachCurrentThread expects.  A raw QNX pthread has tls==0 and
     * crashes inside libart on attach. */
    if (a11_pthread_create((unsigned *)&bt, 0, boot_complete_watcher, 0) != 0)
        SAY("BOOTWATCH: thread create failed\n");
    else
        SAY("BOOTWATCH: thread started\n");
}

static void a11_noop_free(void *p)
{
    (void)p;
}

static long long zyg_fake_holder(void *env, void *cls)
{
    (void)env;
    (void)cls;
    /* Must be non-null for NativeAllocationRegistry; above the 16 MB fake
     * token floor used by the RefBase guards. */
    return 0x20000000LL;
}

static long long zyg_finalizer(void *env, void *cls)
{
    (void)env;
    (void)cls;
    return (long long)(uintptr_t)&a11_noop_free;
}

/* ---- native bridge transport ----
 * Java networking in the app child hangs in the WS1 libc shim
 * (libjavacore.so+0x198dd).  Speak the A11Bridge protocol with a plain QNX
 * socket instead and hand each Parcel frame to A11Bridge.deliverFrame(). */
static int a11_sock_write_all(int fd, const void *buf, size_t len)
{
    const char *p = (const char *)buf;
    while (len) {
        ssize_t n = write(fd, p, len);
        if (n < 0)
            return -1;
        if (n == 0)
            return -1;
        p += n;
        len -= (size_t)n;
    }
    return 0;
}

static int a11_sock_read_all(int fd, void *buf, size_t len)
{
    char *p = (char *)buf;
    while (len) {
        ssize_t n = read(fd, p, len);
        if (n < 0)
            return -1;
        if (n == 0)
            return -1;
        p += n;
        len -= (size_t)n;
    }
    return 0;
}

static volatile int g_app_attached;

struct a11_me {
    int deviceId, source, displayId, action, flags, edgeFlags;
    int metaState, buttonState, classification, actionButton;
    int pointerCount, historySize;
    float x, y, xOffset, yOffset, xPrecision, yPrecision;
    float cursorX, cursorY;
    long long downTime, eventTime;
};

static void *a11_me_jni(void *env, int idx)
{
    return ((void **)(*(void ***)env))[idx];
}

static void a11_me_set_float(void *env, void *obj, const char *name, float v)
{
    void *(*goc)(void *, void *) = a11_me_jni(env, 31);
    void *(*gfid)(void *, void *, const char *, const char *) =
        a11_me_jni(env, 94);
    void (*sff)(void *, void *, void *, float) = a11_me_jni(env, 111);
    void *c, *f;
    if (!obj)
        return;
    c = goc(env, obj);
    f = gfid(env, c, name, "F");
    if (f)
        sff(env, obj, f, v);
}

static void a11_me_set_int(void *env, void *obj, const char *name, int v)
{
    void *(*goc)(void *, void *) = a11_me_jni(env, 31);
    void *(*gfid)(void *, void *, const char *, const char *) =
        a11_me_jni(env, 94);
    void (*sif)(void *, void *, void *, int) = a11_me_jni(env, 109);
    void *c, *f;
    if (!obj)
        return;
    c = goc(env, obj);
    f = gfid(env, c, name, "I");
    if (f)
        sif(env, obj, f, v);
}

static long long a11_me_initialize(void *env, void *cls, long long ptr,
        int deviceId, int source, int displayId, int action, int flags,
        int edgeFlags, int metaState, int buttonState, int classification,
        float xOffset, float yOffset, float xPrecision, float yPrecision,
        long long downTime, long long eventTime, int pointerCount,
        void *props, void *coords)
{
    struct a11_me *me = (struct a11_me *)calloc(1, sizeof(*me));
    (void)cls;
    (void)props;
    if (ptr)
        free((void *)(size_t)ptr);
    if (!me)
        return 0;
    me->deviceId = deviceId;
    me->source = source ? source : 0x1002;
    me->displayId = displayId;
    me->action = action;
    me->flags = flags;
    me->edgeFlags = edgeFlags;
    me->metaState = metaState;
    me->buttonState = buttonState;
    me->classification = classification;
    me->xOffset = xOffset;
    me->yOffset = yOffset;
    me->xPrecision = xPrecision;
    me->yPrecision = yPrecision;
    me->downTime = downTime;
    me->eventTime = eventTime;
    me->pointerCount = pointerCount > 0 ? pointerCount : 1;
    if (coords) {
        void *(*goae)(void *, void *, int) = a11_me_jni(env, 173);
        void *pc = goae(env, coords, 0);
        if (pc) {
            void *(*goc)(void *, void *) = a11_me_jni(env, 31);
            void *(*gfid)(void *, void *, const char *, const char *) =
                a11_me_jni(env, 94);
            float (*gff)(void *, void *, void *) = a11_me_jni(env, 102);
            void *c = goc(env, pc);
            void *fx = gfid(env, c, "x", "F");
            void *fy = gfid(env, c, "y", "F");
            if (fx)
                me->x = gff(env, pc, fx);
            if (fy)
                me->y = gff(env, pc, fy);
        }
    }
    say_num("INPUT: me init -> ", (unsigned long)(size_t)me);
    return (long long)(size_t)me;
}

static void a11_me_dispose(long long ptr)
{
    if (ptr)
        free((void *)(size_t)ptr);
}

static void a11_me_add_batch(void *env, void *cls, long long ptr,
        long long eventTime, void *coords, int metaState)
{
    struct a11_me *me = (struct a11_me *)(size_t)ptr;
    (void)env;
    (void)cls;
    (void)coords;
    (void)metaState;
    if (me)
        me->eventTime = eventTime;
}

static void a11_me_get_coords(void *env, void *cls, long long ptr,
        int pointerIndex, int historyPos, void *out)
{
    struct a11_me *me = (struct a11_me *)(size_t)ptr;
    (void)cls;
    (void)pointerIndex;
    (void)historyPos;
    if (!me)
        return;
    a11_me_set_float(env, out, "x", me->x);
    a11_me_set_float(env, out, "y", me->y);
    a11_me_set_float(env, out, "pressure", 1.0f);
    a11_me_set_float(env, out, "size", 1.0f);
    a11_me_set_float(env, out, "touchMajor", 1.0f);
    a11_me_set_float(env, out, "touchMinor", 1.0f);
    a11_me_set_float(env, out, "toolMajor", 1.0f);
    a11_me_set_float(env, out, "toolMinor", 1.0f);
    a11_me_set_float(env, out, "orientation", 0.0f);
}

static void a11_me_get_props(void *env, void *cls, long long ptr,
        int pointerIndex, void *out)
{
    (void)cls;
    (void)ptr;
    (void)pointerIndex;
    a11_me_set_int(env, out, "id", 0);
    a11_me_set_int(env, out, "toolType", 1);
}

static int a11_me_get_pointer_id(void *env, void *cls, long long ptr,
        int pointerIndex)
{
    (void)env;
    (void)cls;
    (void)ptr;
    (void)pointerIndex;
    return 0;
}

static int a11_me_get_tool_type(void *env, void *cls, long long ptr,
        int pointerIndex)
{
    (void)env;
    (void)cls;
    (void)ptr;
    (void)pointerIndex;
    return 1;
}

static long long a11_me_get_event_time(void *env, void *cls, long long ptr,
        int historyPos)
{
    struct a11_me *me = (struct a11_me *)(size_t)ptr;
    (void)env;
    (void)cls;
    (void)historyPos;
    return me ? me->eventTime : 0;
}

static float a11_me_get_axis(void *env, void *cls, long long ptr, int axis,
        int pointerIndex, int historyPos)
{
    struct a11_me *me = (struct a11_me *)(size_t)ptr;
    (void)env;
    (void)cls;
    (void)pointerIndex;
    (void)historyPos;
    if (!me)
        return 0;
    if (axis == 0)
        return me->x;
    if (axis == 1)
        return me->y;
    if (axis >= 2 && axis <= 7)
        return 1.0f;
    return 0.0f;
}

static void a11_me_transform(void *env, void *cls, long long ptr, void *matrix)
{
    (void)env;
    (void)cls;
    (void)ptr;
    (void)matrix;
}

static long long a11_me_copy(long long dest, long long src, unsigned char keep)
{
    struct a11_me *s = (struct a11_me *)(size_t)src;
    struct a11_me *d;
    (void)keep;
    if (!s)
        return 0;
    d = (struct a11_me *)calloc(1, sizeof(*d));
    if (!d)
        return 0;
    memcpy(d, s, sizeof(*d));
    if (dest)
        free((void *)(size_t)dest);
    return (long long)(size_t)d;
}

static int a11_me_get_id(long long p) { (void)p; return 0; }
static int a11_me_get_device_id(long long p) { struct a11_me *m=(struct a11_me *)(size_t)p; return m?m->deviceId:0; }
static int a11_me_get_source(long long p) { struct a11_me *m=(struct a11_me *)(size_t)p; return m?m->source:0x1002; }
static void a11_me_set_source(long long p, int v) { struct a11_me *m=(struct a11_me *)(size_t)p; if(m)m->source=v; }
static int a11_me_get_display_id(long long p) { struct a11_me *m=(struct a11_me *)(size_t)p; return m?m->displayId:0; }
static void a11_me_set_display_id(long long p, int v) { struct a11_me *m=(struct a11_me *)(size_t)p; if(m)m->displayId=v; }
static int a11_me_get_action(long long p) { struct a11_me *m=(struct a11_me *)(size_t)p; return m?m->action:0; }
static void a11_me_set_action(long long p, int v) { struct a11_me *m=(struct a11_me *)(size_t)p; if(m)m->action=v; }
static unsigned char a11_me_is_touch(long long p) { (void)p; return 1; }
static int a11_me_get_flags(long long p) { struct a11_me *m=(struct a11_me *)(size_t)p; return m?m->flags:0; }
static void a11_me_set_flags(long long p, int v) { struct a11_me *m=(struct a11_me *)(size_t)p; if(m)m->flags=v; }
static int a11_me_get_edge(long long p) { struct a11_me *m=(struct a11_me *)(size_t)p; return m?m->edgeFlags:0; }
static void a11_me_set_edge(long long p, int v) { struct a11_me *m=(struct a11_me *)(size_t)p; if(m)m->edgeFlags=v; }
static int a11_me_get_meta(long long p) { struct a11_me *m=(struct a11_me *)(size_t)p; return m?m->metaState:0; }
static int a11_me_get_button(long long p) { struct a11_me *m=(struct a11_me *)(size_t)p; return m?m->buttonState:0; }
static void a11_me_set_button(long long p, int v) { struct a11_me *m=(struct a11_me *)(size_t)p; if(m)m->buttonState=v; }
static int a11_me_get_classification(long long p) { (void)p; return 0; }
static int a11_me_get_action_button(long long p) { struct a11_me *m=(struct a11_me *)(size_t)p; return m?m->actionButton:0; }
static void a11_me_set_action_button(long long p, int v) { struct a11_me *m=(struct a11_me *)(size_t)p; if(m)m->actionButton=v; }
static void a11_me_offset(long long p, float dx, float dy) { struct a11_me *m=(struct a11_me *)(size_t)p; if(m){m->x+=dx;m->y+=dy;m->xOffset+=dx;m->yOffset+=dy;} }
static float a11_me_get_xoff(long long p) { struct a11_me *m=(struct a11_me *)(size_t)p; return m?m->xOffset:0; }
static float a11_me_get_yoff(long long p) { struct a11_me *m=(struct a11_me *)(size_t)p; return m?m->yOffset:0; }
static float a11_me_get_xprec(long long p) { struct a11_me *m=(struct a11_me *)(size_t)p; return m?m->xPrecision:1; }
static float a11_me_get_yprec(long long p) { struct a11_me *m=(struct a11_me *)(size_t)p; return m?m->yPrecision:1; }
static float a11_me_get_xcursor(long long p) { struct a11_me *m=(struct a11_me *)(size_t)p; return m?m->cursorX:0; }
static float a11_me_get_ycursor(long long p) { struct a11_me *m=(struct a11_me *)(size_t)p; return m?m->cursorY:0; }
static void a11_me_set_cursor(long long p, float x, float y) { struct a11_me *m=(struct a11_me *)(size_t)p; if(m){m->cursorX=x;m->cursorY=y;} }
static long long a11_me_get_down(long long p) { struct a11_me *m=(struct a11_me *)(size_t)p; return m?m->downTime:0; }
static void a11_me_set_down(long long p, long long v) { struct a11_me *m=(struct a11_me *)(size_t)p; if(m)m->downTime=v; }
static int a11_me_get_count(long long p) { struct a11_me *m=(struct a11_me *)(size_t)p; return m?m->pointerCount:1; }
static int a11_me_find_index(long long p, int id) { (void)p; (void)id; return 0; }
static int a11_me_get_history(long long p) { struct a11_me *m=(struct a11_me *)(size_t)p; return m?m->historySize:0; }
static void a11_me_scale(long long p, float s) { struct a11_me *m=(struct a11_me *)(size_t)p; if(m){m->x*=s;m->y*=s;} }

static long long a11_me_read_parcel(void *env, void *cls, long long ptr, void *parcel)
{
    (void)env; (void)cls; (void)ptr; (void)parcel; return 0;
}
static void a11_me_write_parcel(void *env, void *cls, long long ptr, void *parcel)
{
    (void)env; (void)cls; (void)ptr; (void)parcel;
}
static void *a11_me_axis_to_string(void *env, void *cls, int axis)
{
    (void)env; (void)cls; (void)axis; return 0;
}
static int a11_me_axis_from_string(void *env, void *cls, void *label)
{
    (void)env; (void)cls; (void)label; return 0;
}

static void a11bridge_ensure_motion_natives(void *env)
{
    static int done;
    static const struct {
        const char *name;
        const char *sig;
        void *fn;
    } tab[] = {
        {"nativeInitialize", "(JIIIIIIIIIFFFFJJI[Landroid/view/MotionEvent$PointerProperties;[Landroid/view/MotionEvent$PointerCoords;)J", (void *)a11_me_initialize},
        {"nativeDispose", "(J)V", (void *)a11_me_dispose},
        {"nativeAddBatch", "(JJ[Landroid/view/MotionEvent$PointerCoords;I)V", (void *)a11_me_add_batch},
        {"nativeGetPointerCoords", "(JIILandroid/view/MotionEvent$PointerCoords;)V", (void *)a11_me_get_coords},
        {"nativeGetPointerProperties", "(JILandroid/view/MotionEvent$PointerProperties;)V", (void *)a11_me_get_props},
        {"nativeReadFromParcel", "(JLandroid/os/Parcel;)J", (void *)a11_me_read_parcel},
        {"nativeWriteToParcel", "(JLandroid/os/Parcel;)V", (void *)a11_me_write_parcel},
        {"nativeAxisToString", "(I)Ljava/lang/String;", (void *)a11_me_axis_to_string},
        {"nativeAxisFromString", "(Ljava/lang/String;)I", (void *)a11_me_axis_from_string},
        {"nativeGetPointerId", "(JI)I", (void *)a11_me_get_pointer_id},
        {"nativeGetToolType", "(JI)I", (void *)a11_me_get_tool_type},
        {"nativeGetEventTimeNanos", "(JI)J", (void *)a11_me_get_event_time},
        {"nativeGetRawAxisValue", "(JIII)F", (void *)a11_me_get_axis},
        {"nativeGetAxisValue", "(JIII)F", (void *)a11_me_get_axis},
        {"nativeTransform", "(JLandroid/graphics/Matrix;)V", (void *)a11_me_transform},
        {"nativeCopy", "(JJZ)J", (void *)a11_me_copy},
        {"nativeGetId", "(J)I", (void *)a11_me_get_id},
        {"nativeGetDeviceId", "(J)I", (void *)a11_me_get_device_id},
        {"nativeGetSource", "(J)I", (void *)a11_me_get_source},
        {"nativeSetSource", "(JI)V", (void *)a11_me_set_source},
        {"nativeGetDisplayId", "(J)I", (void *)a11_me_get_display_id},
        {"nativeSetDisplayId", "(JI)V", (void *)a11_me_set_display_id},
        {"nativeGetAction", "(J)I", (void *)a11_me_get_action},
        {"nativeSetAction", "(JI)V", (void *)a11_me_set_action},
        {"nativeIsTouchEvent", "(J)Z", (void *)a11_me_is_touch},
        {"nativeGetFlags", "(J)I", (void *)a11_me_get_flags},
        {"nativeSetFlags", "(JI)V", (void *)a11_me_set_flags},
        {"nativeGetEdgeFlags", "(J)I", (void *)a11_me_get_edge},
        {"nativeSetEdgeFlags", "(JI)V", (void *)a11_me_set_edge},
        {"nativeGetMetaState", "(J)I", (void *)a11_me_get_meta},
        {"nativeGetButtonState", "(J)I", (void *)a11_me_get_button},
        {"nativeSetButtonState", "(JI)V", (void *)a11_me_set_button},
        {"nativeGetClassification", "(J)I", (void *)a11_me_get_classification},
        {"nativeGetActionButton", "(J)I", (void *)a11_me_get_action_button},
        {"nativeSetActionButton", "(JI)V", (void *)a11_me_set_action_button},
        {"nativeOffsetLocation", "(JFF)V", (void *)a11_me_offset},
        {"nativeGetXOffset", "(J)F", (void *)a11_me_get_xoff},
        {"nativeGetYOffset", "(J)F", (void *)a11_me_get_yoff},
        {"nativeGetXPrecision", "(J)F", (void *)a11_me_get_xprec},
        {"nativeGetYPrecision", "(J)F", (void *)a11_me_get_yprec},
        {"nativeGetXCursorPosition", "(J)F", (void *)a11_me_get_xcursor},
        {"nativeGetYCursorPosition", "(J)F", (void *)a11_me_get_ycursor},
        {"nativeSetCursorPosition", "(JFF)V", (void *)a11_me_set_cursor},
        {"nativeGetDownTimeNanos", "(J)J", (void *)a11_me_get_down},
        {"nativeSetDownTimeNanos", "(JJ)V", (void *)a11_me_set_down},
        {"nativeGetPointerCount", "(J)I", (void *)a11_me_get_count},
        {"nativeFindPointerIndex", "(JI)I", (void *)a11_me_find_index},
        {"nativeGetHistorySize", "(J)I", (void *)a11_me_get_history},
        {"nativeScale", "(JF)V", (void *)a11_me_scale},
    };
    void *(*fc)(void *, const char *) = a11_me_jni(env, 6);
    int (*rn)(void *, void *, const void *, int) = a11_me_jni(env, 215);
    void *c;
    if (done)
        return;
    done = 1;
    c = fc(env, "android/view/MotionEvent");
    if (!c) {
        SAY("INPUT: MotionEvent class missing\n");
        return;
    }
    say_num("INPUT: MotionEvent shim register -> ",
            (unsigned long)rn(env, c, tab, (int)(sizeof(tab) / sizeof(tab[0]))));
}

static int a11bridge_read_touch_native(void *env, void *cls)
{
    static int lfd = -1;
    static int cfd = -1;
    char line[128];
    int n = 0;
    (void)env;
    (void)cls;
    /* Reaching the app input loop means this child completed its Java
     * startup; do not let the bindApplication watchdog kill it. */
    g_app_attached = 1;
    a11bridge_ensure_motion_natives(env);
    if (lfd < 0) {
        struct sockaddr_in sa;
        int one = 1;
        lfd = socket(AF_INET, SOCK_STREAM, 0);
        if (lfd < 0)
            return -1;
        setsockopt(lfd, SOL_SOCKET, SO_REUSEADDR, &one, sizeof(one));
        memset(&sa, 0, sizeof(sa));
        sa.sin_family = AF_INET;
        sa.sin_port = htons(4462);
        sa.sin_addr.s_addr = htonl(0x7f000001);
        if (bind(lfd, (struct sockaddr *)&sa, sizeof(sa)) != 0) {
            close(lfd);
            lfd = -1;
            return -1;
        }
        if (listen(lfd, 2) != 0) {
            close(lfd);
            lfd = -1;
            return -1;
        }
        SAY("APPCHILD: input server on 4462\n");
    }
    if (cfd < 0) {
        cfd = accept(lfd, 0, 0);
        if (cfd < 0)
            return -1;
        SAY("APPCHILD: input client connected\n");
    }
    for (;;) {
        char c;
        int r = (int)read(cfd, &c, 1);
        if (r != 1) {
            close(cfd);
            cfd = -1;
            return -1;
        }
        if (c == '\n')
            break;
        if (n < (int)sizeof(line) - 1)
            line[n++] = c;
    }
    line[n] = 0;
    {
        int x = 0, y = 0, a = 0;
        if (sscanf(line, "T %d %d %d", &x, &y, &a) != 3)
            return -1;
        if (x < 0) x = 0;
        if (y < 0) y = 0;
        if (x > 2047) x = 2047;
        if (y > 2047) y = 2047;
        return (x & 0x7ff) | ((y & 0x7ff) << 11) | ((a & 0xf) << 22);
    }
}

static int a11bridge_attach_native(void *env, void *cls, int pid, void *proc)
{
    void **t = *(void ***)env;
    void *(*newba)(void *, int) = (void *(*)(void *, int))t[176];
    void (*setba)(void *, void *, int, int, const void *) =
        (void (*)(void *, void *, int, int, const void *))t[208];
    void (*csvoid)(void *, void *, void *, ...) =
        (void (*)(void *, void *, void *, ...))t[141];
    void *(*gsmid)(void *, void *, const char *, const char *) =
        (void *(*)(void *, void *, const char *, const char *))t[113];
    void *(*excp)(void *) = (void *(*)(void *))t[15];
    void (*excclear)(void *) = (void (*)(void *))t[17];
    struct sockaddr_in sa;
    char line[128];
    char b[160];
    int fd, n;
    void *deliver;
    (void)proc;

    deliver = gsmid(env, cls, "deliverFrame", "([B)V");
    if (!deliver) {
        SAY("APPCHILD: no A11Bridge.deliverFrame\n");
        return -10;
    }
    fd = socket(AF_INET, SOCK_STREAM, 0);
    if (fd < 0) {
        SAY("APPCHILD: bridge socket failed\n");
        return -1;
    }
    memset(&sa, 0, sizeof(sa));
    sa.sin_family = AF_INET;
    sa.sin_port = htons(4461);
    sa.sin_addr.s_addr = htonl(0x7f000001);
    if (connect(fd, (struct sockaddr *)&sa, sizeof(sa)) != 0) {
        SAY("APPCHILD: bridge connect failed\n");
        close(fd);
        return -2;
    }
    n = snprintf(line, sizeof(line), "ATTACH %d a11.home\n", pid);
    if (a11_sock_write_all(fd, line, (size_t)n) != 0) {
        close(fd);
        return -3;
    }
    SAY("APPCHILD: bridge connected\n");
    for (;;) {
        unsigned char hdr[4];
        unsigned char *buf;
        int len;
        if (a11_sock_read_all(fd, hdr, 4) != 0)
            break;
        len = (int)((unsigned)hdr[0] | ((unsigned)hdr[1] << 8) |
                    ((unsigned)hdr[2] << 16) | ((unsigned)hdr[3] << 24));
        if (len <= 0 || len > (8 << 20)) {
            n = snprintf(b, sizeof(b), "APPCHILD: bridge bad frame %d\n",
                         len);
            if (n > 0)
                write(2, b, (size_t)n);
            break;
        }
        buf = (unsigned char *)malloc((size_t)len);
        if (!buf)
            break;
        if (a11_sock_read_all(fd, buf, (size_t)len) != 0) {
            free(buf);
            break;
        }
        g_app_attached = 1;
        {
            void *ba = newba(env, len);
            if (ba) {
                setba(env, ba, 0, len, buf);
                csvoid(env, cls, deliver, ba);
                if (excp(env)) {
                    SAY("APPCHILD: deliverFrame threw\n");
                    excclear(env);
                }
            }
        }
        free(buf);
    }
    close(fd);
    SAY("APPCHILD: bridge disconnected\n");
    return 0;
}

static int g_bridge_conn = -1;
static volatile int g_app_conn = -1;

/* Direct-launched app children never receive ActivityThread.bindApplication,
 * but they are fully alive.  Let A11Bridge mark them so the orphan watchdog
 * does not kill a visible Home/MapProbe after three minutes. */
static void a11_app_mark_attached_native(void *env, void *cls)
{
    (void)env;
    (void)cls;
    g_app_attached = 1;
    SAY("APPCHILD: direct-launch marked attached\n");
}

static void *a11_app_watchdog(void *arg)
{
    int i;
    (void)arg;
    for (i = 0; i < 180; i++) {
        sleep(1);
        if (g_app_attached)
            return 0;
    }
    SAY("APPCHILD: watchdog: no bindApplication, exiting\n");
    _exit(3);
    return 0;
}

static void start_app_watchdog(void)
{
    pthread_t t;
    if (pthread_create(&t, 0, a11_app_watchdog, 0) == 0) {
        pthread_detach(t);
        SAY("APPCHILD: watchdog armed\n");
    }
}

static int a11bridge_start_server_native(void *env, void *cls)
{
    void **t = *(void ***)env;
    void *(*gsmid)(void *, void *, const char *, const char *) =
        (void *(*)(void *, void *, const char *, const char *))t[113];
    void (*csvoid)(void *, void *, void *, ...) =
        (void (*)(void *, void *, void *, ...))t[141];
    int (*csint)(void *, void *, void *, ...) =
        (int (*)(void *, void *, void *, ...))t[129];
    void *(*newstr)(void *, const char *) =
        (void *(*)(void *, const char *))t[167];
    struct sockaddr_in sa;
    char line[4096];
    int lfd, one = 1;
    void *mid;
    void *lmid;

    mid = gsmid(env, cls, "handleAttach", "(I)I");
    if (!mid) {
        SAY("BRIDGE: no handleAttach\n");
        return -10;
    }
    lmid = gsmid(env, cls, "launchFromUri", "(Ljava/lang/String;)V");
    if (!lmid)
        SAY("BRIDGE: no launchFromUri\n");
    lfd = socket(AF_INET, SOCK_STREAM, 0);
    if (lfd < 0) {
        SAY("BRIDGE: server socket failed\n");
        return -1;
    }
    setsockopt(lfd, SOL_SOCKET, SO_REUSEADDR, &one, sizeof(one));
    memset(&sa, 0, sizeof(sa));
    sa.sin_family = AF_INET;
    sa.sin_port = htons(4461);
    sa.sin_addr.s_addr = htonl(0x7f000001);
    if (bind(lfd, (struct sockaddr *)&sa, sizeof(sa)) != 0) {
        SAY("BRIDGE: server bind failed\n");
        close(lfd);
        return -2;
    }
    if (listen(lfd, 4) != 0) {
        SAY("BRIDGE: server listen failed\n");
        close(lfd);
        return -3;
    }
    fcntl(lfd, F_SETFL, fcntl(lfd, F_GETFL, 0) | O_NONBLOCK);
    SAY("BRIDGE: listening on 4461\n");
    for (;;) {
        static char last_uri[2048];
        struct timespec delay;
        struct pollfd pfd;
        int fd;
        int pr;

        /* Poll the shell->A11 launch handoff while waiting for app attaches.
         * The shell writes /dev/shmem/a11_launch_uri; calling the Java helper
         * from this already-attached ART thread avoids a second Java thread
         * and its file-I/O/TLS setup. */
        {
            char ubuf[2048];
            int ufd = open("/dev/shmem/a11_launch_uri", O_RDONLY);
            if (ufd >= 0) {
                int un = (int)read(ufd, ubuf, sizeof(ubuf) - 1);
                close(ufd);
                if (un > 0) {
                    int changed;
                    ubuf[un] = 0;
                    while (un > 0 && (ubuf[un - 1] == '\n' ||
                                      ubuf[un - 1] == '\r'))
                        ubuf[--un] = 0;
                    changed = strcmp(ubuf, last_uri) != 0;
                    if (lmid && ubuf[0] && changed) {
                        void *js;
                        strncpy(last_uri, ubuf, sizeof(last_uri) - 1);
                        last_uri[sizeof(last_uri) - 1] = 0;
                        SAY("BRIDGE: launch uri\n");
                        js = newstr(env, ubuf);
                        if (js)
                            csvoid(env, cls, lmid, js);
                    }
                }
            }
        }

        pfd.fd = lfd;
        pfd.events = POLLIN;
        pfd.revents = 0;
        pr = poll(&pfd, 1, 200);
        fd = (pr > 0 && (pfd.revents & POLLIN)) ? accept(lfd, 0, 0) : -1;
        {
            int n = 0;
            int pid = -1;
            int waits = 0;
            if (fd < 0)
                continue;
            fcntl(fd, F_SETFL, fcntl(fd, F_GETFL, 0) | O_NONBLOCK);
        while (n < (int)sizeof(line) - 1) {
            char c;
            ssize_t r = read(fd, &c, 1);
            if (r == 1) {
                if (c == '\n')
                    break;
                line[n++] = c;
                continue;
            }
            if (r < 0) {
                delay.tv_sec = 0;
                delay.tv_nsec = 20 * 1000 * 1000;
                nanosleep(&delay, 0);
                if (++waits > 100)
                    break;
                continue;
            }
            break;
        }
        line[n] = 0;
        if (sscanf(line, "ATTACH %d", &pid) == 1 && pid > 0) {
            int keep;
            int prev = g_bridge_conn;
            g_bridge_conn = fd;
            keep = csint(env, cls, mid, pid);
            if (keep) {
                if (g_app_conn >= 0 && g_app_conn != fd)
                    close(g_app_conn);
                g_app_conn = fd;
                g_bridge_conn = fd;
                SAY("BRIDGE: app connection kept\n");
            } else {
                g_bridge_conn = prev;
                close(fd);
            }
        } else if (strncmp(line, "LAUNCH ", 7) == 0 && line[7] && lmid) {
            void *js = newstr(env, line + 7);
            SAY("BRIDGE: launch line\n");
            if (js)
                csvoid(env, cls, lmid, js);
            close(fd);
        } else {
            SAY("BRIDGE: bad line\n");
            close(fd);
        }
        }
    }
    close(lfd);
    return 0;
}

static void a11bridge_send_frame_native(void *env, void *cls, void *ba)
{
    void **t = *(void ***)env;
    int (*alen)(void *, void *) = (int (*)(void *, void *))t[171];
    void (*getreg)(void *, void *, int, int, void *) =
        (void (*)(void *, void *, int, int, void *))t[200];
    unsigned char hdr[4];
    unsigned char *buf;
    int fd = g_bridge_conn;
    int len;
    (void)cls;
    if (fd < 0 || !ba)
        return;
    len = alen(env, ba);
    if (len <= 0 || len > (8 << 20))
        return;
    buf = (unsigned char *)malloc((size_t)len);
    if (!buf)
        return;
    getreg(env, ba, 0, len, buf);
    hdr[0] = (unsigned char)(len & 0xff);
    hdr[1] = (unsigned char)((len >> 8) & 0xff);
    hdr[2] = (unsigned char)((len >> 16) & 0xff);
    hdr[3] = (unsigned char)((len >> 24) & 0xff);
    if (a11_sock_write_all(fd, hdr, 4) == 0)
        a11_sock_write_all(fd, buf, (size_t)len);
    free(buf);
}

static screen_context_t g_screen_ctx;
static screen_window_t g_screen_win;
static int g_screen_w = 720;
static int g_screen_h = 720;

static int a11_display_init_native(void *env, void *cls)
{
    int rc;
    int size[2];
    int format = SCREEN_FORMAT_RGBA8888;
    int usage = SCREEN_USAGE_WRITE | SCREEN_USAGE_READ;
    (void)env;
    (void)cls;
    if (g_screen_win)
        return 0;
    if (getenv("A11_NO_LOCAL_SCREEN")) {
        SAY("DISPLAY: local screen disabled (a11dispd owns the window)\n");
        return 0;
    }
    rc = screen_create_context(&g_screen_ctx, SCREEN_APPLICATION_CONTEXT);
    if (rc != 0) {
        SAY("DISPLAY: screen_create_context failed\n");
        return -1;
    }
    rc = screen_create_window(&g_screen_win, g_screen_ctx);
    if (rc != 0) {
        SAY("DISPLAY: screen_create_window failed\n");
        return -2;
    }
    size[0] = g_screen_w;
    size[1] = g_screen_h;
    screen_set_window_property_iv(g_screen_win, SCREEN_PROPERTY_SIZE, size);
    screen_set_window_property_iv(g_screen_win, SCREEN_PROPERTY_FORMAT, &format);
    screen_set_window_property_iv(g_screen_win, SCREEN_PROPERTY_USAGE, &usage);
    rc = screen_create_window_buffers(g_screen_win, 2);
    if (rc != 0) {
        SAY("DISPLAY: screen_create_window_buffers failed\n");
        return -3;
    }
    {
        int visible = 1;
        int zorder = 1000;
        screen_set_window_property_iv(g_screen_win, SCREEN_PROPERTY_VISIBLE,
                                      &visible);
        screen_set_window_property_iv(g_screen_win, SCREEN_PROPERTY_ZORDER,
                                      &zorder);
    }
    SAY("DISPLAY: QNX screen window ready 720x720\n");
    return 0;
}

/* Send frames to a11dispd, which owns a visible screen window (the app
 * child's own window is hidden by the BB10 window manager).  The socket send
 * runs on a private thread: a 7.9 MB write from the UI thread can block for
 * seconds and froze the main looper in zy626.  Only changed frames are
 * copied/queued; a static home screen therefore costs one transfer. */
#define A11_DISP_MAX_W 1440
#define A11_DISP_MAX_H 1440

static int g_disp_fd = -1;
static int g_disp_sends;
static int g_disp_thread_started;
static int g_disp_lock_inited;
static pthread_t g_disp_thread;
static pthread_mutex_t g_disp_lock;
static int *g_disp_buf;
static int *g_disp_sendbuf;
static int g_disp_w;
static int g_disp_h;
static volatile int g_disp_pending;
static unsigned long long g_disp_pending_sum;
static unsigned long long g_disp_sent_sum;
static int g_disp_sent_valid;
static unsigned long long g_disp_failed_sum;
static int g_disp_failed;
static int g_disp_last_w;
static int g_disp_last_h;
static unsigned long long g_disp_last_sum;
static long g_disp_last_time;

static int a11_disp_send_all(int fd, const void *buf, size_t len)
{
    const char *p = (const char *)buf;
    while (len) {
        ssize_t n = send(fd, p, len, MSG_NOSIGNAL);
        if (n < 0)
            return -1;
        if (n == 0)
            return -1;
        p += n;
        len -= (size_t)n;
    }
    return 0;
}

static int a11_disp_connect(void)
{
    struct sockaddr_in sa;
    struct timeval tv;
    int fd = socket(AF_INET, SOCK_STREAM, 0);
    if (fd < 0)
        return -1;
    tv.tv_sec = 3;
    tv.tv_usec = 0;
    setsockopt(fd, SOL_SOCKET, SO_SNDTIMEO, &tv, sizeof(tv));
    memset(&sa, 0, sizeof(sa));
    sa.sin_family = AF_INET;
    sa.sin_port = htons(4470);
    sa.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    if (connect(fd, (struct sockaddr *)&sa, sizeof(sa)) != 0) {
        close(fd);
        return -1;
    }
    return fd;
}

static void a11_disp_requeue(int w, int h)
{
    pthread_mutex_lock(&g_disp_lock);
    if (!g_disp_pending) {
        memcpy(g_disp_buf, g_disp_sendbuf, (size_t)w * (size_t)h * 4);
        g_disp_w = w;
        g_disp_h = h;
        g_disp_pending = 1;
    }
    pthread_mutex_unlock(&g_disp_lock);
}

static void *a11_disp_thread_main(void *arg)
{
    uint32_t hdr[4];
    int retries = 0;
    (void)arg;
    for (;;) {
        int w = 0, h = 0;
        unsigned long long sum = 0;
        int have = 0;
        pthread_mutex_lock(&g_disp_lock);
        if (g_disp_pending) {
            w = g_disp_w;
            h = g_disp_h;
            sum = g_disp_pending_sum;
            memcpy(g_disp_sendbuf, g_disp_buf, (size_t)w * (size_t)h * 4);
            g_disp_pending = 0;
            have = 1;
            retries = 0;
        }
        pthread_mutex_unlock(&g_disp_lock);
        if (!have) {
            struct timespec ts;
            ts.tv_sec = 0;
            ts.tv_nsec = 100 * 1000 * 1000;
            nanosleep(&ts, 0);
            continue;
        }
        if (g_disp_fd < 0)
            g_disp_fd = a11_disp_connect();
        if (g_disp_fd >= 0) {
            hdr[0] = 0x41313144u;
            hdr[1] = (uint32_t)w;
            hdr[2] = (uint32_t)h;
            hdr[3] = (uint32_t)(w * h * 4);
            if (a11_disp_send_all(g_disp_fd, hdr, sizeof(hdr)) == 0 &&
                a11_disp_send_all(g_disp_fd, g_disp_sendbuf,
                                  (size_t)w * (size_t)h * 4) == 0) {
                pthread_mutex_lock(&g_disp_lock);
                g_disp_sent_sum = sum;
                g_disp_sent_valid = 1;
                g_disp_failed = 0;
                g_disp_last_w = w;
                g_disp_last_h = h;
                g_disp_last_sum = sum;
                g_disp_last_time = (long)time(NULL);
                g_disp_sends++;
                pthread_mutex_unlock(&g_disp_lock);
                {
                    char b[96];
                    int n = snprintf(b, sizeof(b),
                                     "DISPLAY: sent frame to a11dispd n=%d\n",
                                     g_disp_sends);
                    if (n > 0)
                        write(2, b, (size_t)n);
                }
                continue;
            }
            close(g_disp_fd);
            g_disp_fd = -1;
        }
        retries++;
        if (retries == 1 || (retries % 10) == 0) {
            char b[96];
            int n = snprintf(b, sizeof(b),
                             "DISPLAY: a11dispd send retry %d\n", retries);
            if (n > 0)
                write(2, b, (size_t)n);
        }
        if (retries < 30) {
            a11_disp_requeue(w, h);
            {
                struct timespec ts;
                ts.tv_sec = 0;
                ts.tv_nsec = 500 * 1000 * 1000;
                nanosleep(&ts, 0);
            }
        } else {
            pthread_mutex_lock(&g_disp_lock);
            g_disp_failed = 1;
            g_disp_failed_sum = sum;
            pthread_mutex_unlock(&g_disp_lock);
            {
                char b[96];
                int n = snprintf(b, sizeof(b),
                                 "DISPLAY: a11dispd send gave up\n");
                if (n > 0)
                    write(2, b, (size_t)n);
            }
        }
    }
    return 0;
}

static void a11_disp_enqueue(const int *pixels, int w, int h)
{
    unsigned long long sum = 0;
    int i;
    if (!pixels || w <= 0 || h <= 0 ||
        w > A11_DISP_MAX_W || h > A11_DISP_MAX_H)
        return;
    for (i = 0; i < w * h; i += 31)
        sum += (unsigned int)pixels[i];
    if (!g_disp_lock_inited) {
        pthread_mutex_init(&g_disp_lock, 0);
        g_disp_lock_inited = 1;
    }
    if (!g_disp_buf) {
        g_disp_buf = (int *)malloc((size_t)A11_DISP_MAX_W *
                                   (size_t)A11_DISP_MAX_H * sizeof(int));
        g_disp_sendbuf = (int *)malloc((size_t)A11_DISP_MAX_W *
                                       (size_t)A11_DISP_MAX_H * sizeof(int));
        if (!g_disp_buf || !g_disp_sendbuf)
            return;
    }
    if (!g_disp_thread_started) {
        g_disp_thread_started = 1;
        if (pthread_create(&g_disp_thread, 0, a11_disp_thread_main, 0) != 0) {
            g_disp_thread_started = 0;
            return;
        }
    }
    pthread_mutex_lock(&g_disp_lock);
    if (g_disp_failed && sum == g_disp_failed_sum) {
        pthread_mutex_unlock(&g_disp_lock);
        return;
    }
    if (g_disp_sent_valid && sum == g_disp_sent_sum && !g_disp_pending) {
        pthread_mutex_unlock(&g_disp_lock);
        return;
    }
    if (g_disp_pending && sum == g_disp_pending_sum) {
        pthread_mutex_unlock(&g_disp_lock);
        return;
    }
    memcpy(g_disp_buf, pixels, (size_t)w * (size_t)h * sizeof(int));
    g_disp_w = w;
    g_disp_h = h;
    g_disp_pending_sum = sum;
    g_disp_pending = 1;
    pthread_mutex_unlock(&g_disp_lock);
}

static void a11_display_present_native(void *env, void *cls, void *arr,
                                       int w, int h)
{
    void **t = *(void ***)env;
    void (*getreg)(void *, void *, int, int, void *) =
        (void (*)(void *, void *, int, int, void *))t[203];
    screen_buffer_t buf = 0;
    void *ptr = 0;
    int stride = 0;
    int rect[4];
    int *pixels;
    int x, y;
    (void)cls;
    if (!arr)
        return;
    if (w <= 0 || h <= 0 || w > A11_DISP_MAX_W || h > A11_DISP_MAX_H)
        return;
    pixels = (int *)malloc((size_t)w * (size_t)h * sizeof(int));
    if (!pixels)
        return;
    getreg(env, arr, 0, w * h, pixels);
    a11_disp_enqueue(pixels, w, h);
    {
        static int shown;
        if (!shown) {
            unsigned long long sum = 0;
            int i;
            for (i = 0; i < w * h; i++)
                sum += (unsigned int)pixels[i];
            shown = 1;
            {
                char b[128];
                int n = snprintf(b, sizeof(b),
                                 "DISPLAY: first frame sum=%llu\n", sum);
                if (n > 0)
                    write(2, b, (size_t)n);
            }
        }
        {
            static unsigned long long last_sum;
            static int changes;
            unsigned long long fsum = 0;
            int i;
            for (i = 0; i < w * h; i += 31)
                fsum += (unsigned int)pixels[i];
            if (fsum != last_sum && changes < 24) {
                char b[128];
                int n;
                last_sum = fsum;
                changes++;
                n = snprintf(b, sizeof(b),
                             "DISPLAY: frame change sum=%llu n=%d\n",
                             fsum, changes);
                if (n > 0)
                    write(2, b, (size_t)n);
                if (changes == 2) {
                    int vis = -1, focus = -1, pos[2] = {-1, -1};
                    int size2[2] = {-1, -1}, z = -1;
                    screen_get_window_property_iv(g_screen_win,
                                                  SCREEN_PROPERTY_VISIBLE,
                                                  &vis);
                    /* 84 == SCREEN_PROPERTY_FOCUS; the QNX 6.5 SDK header
                     * used by the build predates the rename. */
                    screen_get_window_property_iv(g_screen_win, 84, &focus);
                    screen_get_window_property_iv(g_screen_win,
                                                  SCREEN_PROPERTY_POSITION,
                                                  pos);
                    screen_get_window_property_iv(g_screen_win,
                                                  SCREEN_PROPERTY_SIZE,
                                                  size2);
                    screen_get_window_property_iv(g_screen_win,
                                                  SCREEN_PROPERTY_ZORDER,
                                                  &z);
                    n = snprintf(b, sizeof(b),
                                 "DISPLAY: win vis=%d focus=%d pos=%d,%d "
                                 "size=%d,%d z=%d\n",
                                 vis, focus, pos[0], pos[1],
                                 size2[0], size2[1], z);
                    if (n > 0)
                        write(2, b, (size_t)n);
                }
            }
        }
    }
    /* The app child's own window is invisible under the BB10 window manager
     * (vis=0), and posting to it blocks the UI once its two buffers are
     * exhausted.  a11dispd owns the visible window, so skip local posting
     * unless explicitly requested for debugging. */
    if (!getenv("A11_LOCAL_DISPLAY")) {
        free(pixels);
        return;
    }
    if (!g_screen_win) {
        free(pixels);
        return;
    }
    if (screen_get_window_property_pv(g_screen_win,
                                      SCREEN_PROPERTY_RENDER_BUFFERS,
                                      (void **)&buf) != 0 || !buf) {
        free(pixels);
        return;
    }
    if (screen_get_buffer_property_pv(buf, SCREEN_PROPERTY_POINTER,
                                      &ptr) != 0 || !ptr) {
        free(pixels);
        return;
    }
    if (screen_get_buffer_property_iv(buf, SCREEN_PROPERTY_STRIDE,
                                      &stride) != 0 || stride <= 0) {
        free(pixels);
        return;
    }
    for (y = 0; y < h; y++) {
        uint32_t *dst = (uint32_t *)((char *)ptr + (size_t)y * stride);
        int *src = pixels + (size_t)y * w;
        for (x = 0; x < w; x++) {
            uint32_t v = (uint32_t)src[x];
            /* Android ARGB int -> QNX RGBA8888 bytes */
            dst[x] = (v & 0xFF00FF00u) |
                     ((v & 0x00FF0000u) >> 16) |
                     ((v & 0x000000FFu) << 16);
        }
    }
    rect[0] = 0;
    rect[1] = 0;
    rect[2] = w;
    rect[3] = h;
    screen_post_window(g_screen_win, buf, 1, rect, 0);
    free(pixels);
}

/* Print the pending exception without assuming it is a Throwable.  ART's
 * ExceptionDescribe calls printStackTrace() on whatever object is pending and
 * aborts when it is not a Throwable, so do the class lookup by hand. */
static void a11_exc_dump(void *env)
{
    void **t = *(void ***)env;
    void *(*excp)(void *) = (void *(*)(void *))t[15];
    void (*excclear)(void *) = (void (*)(void *))t[17];
    void *(*fclass)(void *, const char *) = (void *(*)(void *, const char *))t[6];
    void *(*gcls)(void *, void *) = (void *(*)(void *, void *))t[31];
    int (*isinst)(void *, void *, void *) = (int (*)(void *, void *, void *))t[32];
    void *(*gmid)(void *, void *, const char *, const char *) =
        (void *(*)(void *, void *, const char *, const char *))t[33];
    void *(*com)(void *, void *, void *, ...) =
        (void *(*)(void *, void *, void *, ...))t[34];
    const char *(*gstr)(void *, void *, int *) =
        (const char *(*)(void *, void *, int *))t[169];
    void (*rstr)(void *, void *, const char *) =
        (void (*)(void *, void *, const char *))t[170];
    void *ex = excp(env);
    void *ecls;
    void *nm;
    void *str;
    void *thr;
    char b[512];
    int n;
    if (!ex) {
        SAY("EXCDUMP: none\n");
        return;
    }
    /* JNI only allows ExceptionClear (not GetObjectClass) while an
     * exception is pending; clearing first keeps the exception local ref
     * valid and lets us inspect the real Throwable. */
    excclear(env);
    ecls = gcls(env, ex);
    if (!ecls) {
        SAY("EXCDUMP: no class\n");
        return;
    }
    nm = gmid(env, gcls(env, ecls), "getName", "()Ljava/lang/String;");
    str = nm ? com(env, ecls, nm) : 0;
    if (str) {
        const char *s = gstr(env, str, 0);
        n = snprintf(b, sizeof(b), "EXCDUMP: class=%s\n", s ? s : "?");
        if (n > 0)
            write(2, b, (size_t)n);
        rstr(env, str, s);
    }
    thr = fclass(env, "java/lang/Throwable");
    if (thr && isinst(env, ex, thr)) {
        void *pm = gmid(env, gcls(env, ex), "printStackTrace", "()V");
        SAY("EXCDUMP: is Throwable, printing stack\n");
        if (pm)
            com(env, ex, pm);
    } else {
        nm = gmid(env, gcls(env, ex), "toString", "()Ljava/lang/String;");
        str = nm ? com(env, ex, nm) : 0;
        if (str) {
            const char *s = gstr(env, str, 0);
            n = snprintf(b, sizeof(b), "EXCDUMP: obj=%s\n", s ? s : "?");
            if (n > 0)
                write(2, b, (size_t)n);
            rstr(env, str, s);
        }
    }
}

/* Invoke ActivityThread.handleBindApplication directly through JNI. */
static void a11_handle_bind_native(void *env, void *cls, void *at, void *data)
{
    void **t = *(void ***)env;
    void *(*gcls)(void *, void *) = (void *(*)(void *, void *))t[31];
    void *(*gmid)(void *, void *, const char *, const char *) =
        (void *(*)(void *, void *, const char *, const char *))t[33];
    void (*cvm)(void *, void *, void *, ...) =
        (void (*)(void *, void *, void *, ...))t[61];
    void *(*excp)(void *) = (void *(*)(void *))t[15];
    void *acls;
    void *mid;
    (void)cls;
    if (!at || !data) {
        SAY("BIND: null args\n");
        return;
    }
    acls = gcls(env, at);
    mid = gmid(env, acls, "handleBindApplication",
               "(Landroid/app/ActivityThread$AppBindData;)V");
    if (!mid) {
        SAY("BIND: no handleBindApplication\n");
        return;
    }
    SAY("BIND: calling handleBindApplication\n");
    cvm(env, at, mid, data);
    if (excp(env)) {
        SAY("BIND threw:\n");
        a11_exc_dump(env);
    } else {
        SAY("BIND returned ok\n");
    }
}

static void a11_patch_handle_bind_native(void *env, void *cls)
{
    void **t = *(void ***)env;
    void *(*fc)(void *, const char *) = (void *(*)(void *, const char *))t[6];
    void *(*gmid)(void *, void *, const char *, const char *) =
        (void *(*)(void *, void *, const char *, const char *))t[33];
    void (*excclear)(void *) = (void (*)(void *))t[17];
    struct { const char *cls; const char *name; const char *sig; } targets[] = {
        {"android/app/ActivityThread", "handleBindApplication",
         "(Landroid/app/ActivityThread$AppBindData;)V"},
        {"android/app/ActivityThread", "handleLaunchActivity",
         "(Landroid/app/ActivityThread$ActivityClientRecord;"
         "Landroid/app/servertransaction/PendingTransactionActions;"
         "Landroid/content/Intent;)Landroid/app/Activity;"},
        {"android/app/ActivityThread", "performLaunchActivity",
         "(Landroid/app/ActivityThread$ActivityClientRecord;"
         "Landroid/content/Intent;)Landroid/app/Activity;"},
        {"android/app/ActivityThread", "handleResumeActivity",
         "(Landroid/os/IBinder;ZZLjava/lang/String;)V"},
        {"android/app/servertransaction/TransactionExecutor", "execute",
         "(Landroid/app/servertransaction/ClientTransaction;)V"},
        {"android/app/servertransaction/LaunchActivityItem", "execute",
         "(Landroid/app/ClientTransactionHandler;Landroid/os/IBinder;"
         "Landroid/app/servertransaction/PendingTransactionActions;)V"},
    };
    void *bridge;
    size_t i;
    (void)cls;
    bridge = dlsym(RTLD_DEFAULT, "artQuickToInterpreterBridge");
    if (!bridge) {
        void *h = dlopen("libart.so", RTLD_NOW);
        bridge = h ? dlsym(h, "artQuickToInterpreterBridge") : 0;
    }
    if (!bridge) {
        SAY("PATCHHB: no interpreter bridge\n");
        return;
    }
    /* Android 11 32-bit ArtMethod: entry_point_from_quick_compiled_code_
     * is at +0x18 (verified from ClassLinker::SetEntryPointsToInterpreter
     * and ArtMethod::Invoke in this libart build). */
    for (i = 0; i < sizeof(targets) / sizeof(targets[0]); i++) {
        void *c = fc(env, targets[i].cls);
        void *mid = c ? gmid(env, c, targets[i].name, targets[i].sig) : 0;
        if (mid) {
            *(void **)((char *)mid + 0x18) = bridge;
            SAY("PATCHHB: forced ");
            write(2, targets[i].cls, strlen(targets[i].cls));
            SAY(".");
            write(2, targets[i].name, strlen(targets[i].name));
            SAY("\n");
        } else {
            SAY("PATCHHB: missing ");
            write(2, targets[i].cls, strlen(targets[i].cls));
            SAY(".");
            write(2, targets[i].name, strlen(targets[i].name));
            SAY("\n");
            if (excclear)
                excclear(env);
        }
    }
}

/* System.loadLibrary in this runtime loads the ELF at the reserved address,
 * but does not always run the library's JNI_OnLoad.  Call it explicitly after
 * the app's Application has loaded its native libraries. */
static void a11_jni_onload_native(void *env, void *cls, void *jpath)
{
    void **t = *(void ***)env;
    const char *(*gstr)(void *, void *, unsigned char *) =
        (const char *(*)(void *, void *, unsigned char *))t[169];
    void (*rstr)(void *, void *, const char *) =
        (void (*)(void *, void *, const char *))t[170];
    unsigned char copy = 0;
    const char *path;
    void *h;
    int (*onload)(JavaVM *, void *);
    (void)cls;
    if (!jpath)
        return;
    path = gstr(env, jpath, &copy);
    if (!path)
        return;
    SAY("JNI_ONLOAD dlopen begin ");
    write(2, path, strlen(path));
    SAY("\n");
    h = dlopen(path, RTLD_NOW | RTLD_GLOBAL);
    if (!h) {
        SAY("JNI_ONLOAD dlopen fail ");
        write(2, path, strlen(path));
        SAY("\n");
        rstr(env, jpath, path);
        return;
    }
    say_num("JNI_ONLOAD dlopen ok handle=", (int)(unsigned long)h);
    onload = (int (*)(JavaVM *, void *))dlsym(h, "JNI_OnLoad");
    say_num("JNI_ONLOAD dlsym onload=", (int)(unsigned long)onload);
    if (!onload) {
        SAY("JNI_ONLOAD no symbol ");
        write(2, path, strlen(path));
        SAY("\n");
    } else if (g_player_vm) {
        int rc;
        SAY("JNI_ONLOAD invoking\n");
        rc = onload(g_player_vm, 0);
        say_num("JNI_ONLOAD rc -> ", rc);
        SAY(" ");
        write(2, path, strlen(path));
        SAY("\n");
    }
    rstr(env, jpath, path);
}

#ifndef RTLD_NOLOAD
#define RTLD_NOLOAD 0
#endif

struct p_elf_hdr {
    unsigned char ident[16];
    unsigned short type, machine;
    unsigned version, entry, phoff, shoff, flags;
    unsigned short ehsize, phentsize, phnum, shentsize, shnum, shstrndx;
};
struct p_elf_shdr {
    unsigned name, type, flags, addr, offset, size, link, info,
             addralign, entsize;
};
struct p_elf_sym {
    unsigned name, value, size;
    unsigned char info, other;
    unsigned short shndx;
};

static unsigned long p_elf_symbol(const char *file, const char *want)
{
    int fd;
    struct p_elf_hdr eh;
    struct p_elf_shdr sh[128];
    int i, ns;
    unsigned long result = 0;

    fd = open(file, O_RDONLY);
    if (fd < 0)
        return 0;
    if (read(fd, &eh, sizeof(eh)) != (int)sizeof(eh) ||
        eh.ident[0] != 0x7f || eh.ident[1] != 'E' ||
        eh.ident[2] != 'L' || eh.ident[3] != 'F' ||
        eh.ident[4] != 1) {
        close(fd);
        return 0;
    }
    ns = eh.shnum < 128 ? eh.shnum : 128;
    if (eh.shoff == 0 || eh.shentsize != sizeof(struct p_elf_shdr) ||
        lseek(fd, eh.shoff, SEEK_SET) < 0 ||
        read(fd, sh, ns * (int)sizeof(struct p_elf_shdr)) !=
            ns * (int)sizeof(struct p_elf_shdr)) {
        close(fd);
        return 0;
    }
    for (i = 0; i < ns && !result; i++) {
        struct p_elf_sym *syms;
        char *str;
        int n;
        if (sh[i].type != 11 || sh[i].entsize != sizeof(struct p_elf_sym) ||
            sh[i].size == 0 || sh[i].link >= (unsigned)ns)
            continue;
        n = (int)(sh[i].size / sizeof(struct p_elf_sym));
        syms = (struct p_elf_sym *)malloc(sh[i].size);
        str = (char *)malloc(sh[sh[i].link].size + 1);
        if (!syms || !str) {
            free(syms);
            free(str);
            break;
        }
        if (lseek(fd, sh[i].offset, SEEK_SET) >= 0 &&
            read(fd, syms, sh[i].size) == (int)sh[i].size &&
            lseek(fd, sh[sh[i].link].offset, SEEK_SET) >= 0 &&
            read(fd, str, sh[sh[i].link].size) ==
                (int)sh[sh[i].link].size) {
            int k;
            str[sh[sh[i].link].size] = 0;
            for (k = 0; k < n; k++) {
                if (syms[k].name < sh[sh[i].link].size &&
                    strcmp(str + syms[k].name, want) == 0) {
                    result = syms[k].value;
                    break;
                }
            }
        }
        free(syms);
        free(str);
    }
    close(fd);
    return result;
}

static unsigned long p_jni_onload_addr(const char *path)
{
    const char *base = strrchr(path, '/');
    int i;
    unsigned long value;
    if (!base)
        base = path;
    else
        base++;
    load_maps();
    for (i = 0; i < g_nmaps; i++) {
        if (!strstr(g_maps[i].name, base) &&
            !strstr(g_maps[i].name, "libtmessages"))
            continue;
        value = p_elf_symbol(path, "JNI_OnLoad");
        if (value)
            return g_maps[i].base + value;
    }
    return 0;
}

/* Called from a helper class whose DexClassLoader parent is the app's class
 * loader, so JNI_OnLoad's FindClass can see the target app classes. */
extern void a11_store_loaded_handle(const char *path, void *h);
extern void *a11_find_loaded_handle(const char *path);

typedef void (*a11_sym_cb)(const char *name, unsigned long value, void *ctx);

static void p_elf_java_syms(const char *file, a11_sym_cb cb, void *ctx)
{
    int fd;
    struct p_elf_hdr eh;
    struct p_elf_shdr sh[128];
    int i, ns;
    fd = open(file, O_RDONLY);
    if (fd < 0)
        return;
    if (read(fd, &eh, sizeof(eh)) != (int)sizeof(eh) ||
        eh.ident[0] != 0x7f || eh.ident[1] != 'E' ||
        eh.ident[2] != 'L' || eh.ident[3] != 'F' || eh.ident[4] != 1) {
        close(fd);
        return;
    }
    ns = eh.shnum < 128 ? eh.shnum : 128;
    if (eh.shoff == 0 || eh.shentsize != sizeof(struct p_elf_shdr) ||
        lseek(fd, eh.shoff, SEEK_SET) < 0 ||
        read(fd, sh, ns * (int)sizeof(struct p_elf_shdr)) !=
            ns * (int)sizeof(struct p_elf_shdr)) {
        close(fd);
        return;
    }
    for (i = 0; i < ns; i++) {
        struct p_elf_sym *syms;
        char *str;
        int n, k;
        if (sh[i].type != 11 || sh[i].entsize != sizeof(struct p_elf_sym) ||
            sh[i].size == 0 || sh[i].link >= (unsigned)ns)
            continue;
        n = (int)(sh[i].size / sizeof(struct p_elf_sym));
        syms = (struct p_elf_sym *)malloc(sh[i].size);
        str = (char *)malloc(sh[sh[i].link].size + 1);
        if (!syms || !str) {
            free(syms);
            free(str);
            break;
        }
        if (lseek(fd, sh[i].offset, SEEK_SET) >= 0 &&
            read(fd, syms, sh[i].size) == (int)sh[i].size &&
            lseek(fd, sh[sh[i].link].offset, SEEK_SET) >= 0 &&
            read(fd, str, sh[sh[i].link].size) ==
                (int)sh[sh[i].link].size) {
            str[sh[sh[i].link].size] = 0;
            for (k = 0; k < n; k++) {
                const char *nm;
                if (syms[k].name >= sh[sh[i].link].size ||
                    syms[k].value == 0)
                    continue;
                if ((syms[k].info & 0xf) != 2)   /* STT_FUNC */
                    continue;
                nm = str + syms[k].name;
                if (strncmp(nm, "Java_", 5) != 0)
                    continue;
                cb(nm, syms[k].value, ctx);
            }
        }
        free(syms);
        free(str);
    }
    close(fd);
}

static int a11_hexval(char c)
{
    if (c >= '0' && c <= '9')
        return c - '0';
    if (c >= 'a' && c <= 'f')
        return c - 'a' + 10;
    if (c >= 'A' && c <= 'F')
        return c - 'A' + 10;
    return 0;
}

/* Decode JNI name escapes.  class_mode turns raw '_' into '/'. */
static void a11_jni_decode(const char *s, int len, char *out, int outn,
                           int class_mode)
{
    int i = 0, o = 0;
    while (i < len && o < outn - 1) {
        if (s[i] == '_' && i + 1 < len) {
            char c = s[i + 1];
            if (c == '1') { out[o++] = '_'; i += 2; continue; }
            if (c == '2') { out[o++] = ';'; i += 2; continue; }
            if (c == '3') { out[o++] = '['; i += 2; continue; }
            if (c == '0' && i + 5 < len) {
                int v = (a11_hexval(s[i + 2]) << 12) |
                        (a11_hexval(s[i + 3]) << 8) |
                        (a11_hexval(s[i + 4]) << 4) |
                        a11_hexval(s[i + 5]);
                out[o++] = (char)v;
                i += 6;
                continue;
            }
            out[o++] = class_mode ? '/' : '_';
            i++;
            continue;
        }
        out[o++] = s[i++];
    }
    out[o] = 0;
}

struct a11_regctx {
    void *env;
    unsigned long base;
    int ok;
    int fail;
    int logged;
};

struct a11_jni_tab {
    void *(*fc)(void *, const char *);
    void *(*goc)(void *, void *);
    void *(*gmid)(void *, void *, const char *, const char *);
    void *(*com)(void *, void *, void *);
    int (*cim)(void *, void *, void *);
    int (*arl)(void *, void *);
    void *(*gaoe)(void *, void *, int);
    const char *(*gstr)(void *, void *, unsigned char *);
    void (*rstr)(void *, void *, const char *);
    void (*excclear)(void *);
    int (*rn)(void *, void *, const void *, int);
};

static void a11_class_desc(struct a11_jni_tab *j, void *env, void *cls,
                           char *out, int outn)
{
    void *ccls = j->fc(env, "java/lang/Class");
    void *gn = j->gmid(env, ccls, "getName", "()Ljava/lang/String;");
    void *so = j->com(env, cls, gn);
    unsigned char cp = 0;
    const char *s = so ? j->gstr(env, so, &cp) : 0;
    int o = 0;
    out[0] = 0;
    if (!s)
        return;
    if (s[0] == '[') {
        while (*s && o < outn - 1) {
            out[o++] = (*s == '.') ? '/' : *s;
            s++;
        }
    } else if (!strcmp(s, "void")) {
        out[o++] = 'V';
    } else if (!strcmp(s, "boolean")) {
        out[o++] = 'Z';
    } else if (!strcmp(s, "byte")) {
        out[o++] = 'B';
    } else if (!strcmp(s, "char")) {
        out[o++] = 'C';
    } else if (!strcmp(s, "short")) {
        out[o++] = 'S';
    } else if (!strcmp(s, "int")) {
        out[o++] = 'I';
    } else if (!strcmp(s, "long")) {
        out[o++] = 'J';
    } else if (!strcmp(s, "float")) {
        out[o++] = 'F';
    } else if (!strcmp(s, "double")) {
        out[o++] = 'D';
    } else {
        out[o++] = 'L';
        while (*s && o < outn - 2) {
            out[o++] = (*s == '.') ? '/' : *s;
            s++;
        }
        out[o++] = ';';
    }
    out[o] = 0;
    if (so)
        j->rstr(env, so, s);
}

static void reg_sym_cb(const char *name, unsigned long val, void *vctx)
{
    struct a11_regctx *c = (struct a11_regctx *)vctx;
    struct a11_jni_tab jj, *j = &jj;
    void *env = c->env;
    const char *p = name + 5;
    const char *dbl = strstr(p, "__");
    int len = dbl ? (int)(dbl - p) : (int)strlen(p);
    int sep = -1, i;
    char clsname[256], methname[128], sig[512];
    void *cls, *mcls, *gdm, *arr, *gnm, *gmod, *gpt, *grt, *ccls;
    int n, k;

    for (i = 0; i < len; i++) {
        if (p[i] == '_' &&
            !(p[i + 1] >= '0' && p[i + 1] <= '9'))
            sep = i;
    }
    if (sep <= 0)
        return;
    a11_jni_decode(p, sep, clsname, sizeof(clsname), 1);
    a11_jni_decode(p + sep + 1, len - sep - 1, methname, sizeof(methname), 0);

    j->fc = a11_me_jni(env, 6);
    j->goc = a11_me_jni(env, 31);
    j->gmid = a11_me_jni(env, 33);
    j->com = a11_me_jni(env, 34);
    j->cim = a11_me_jni(env, 49);
    j->arl = a11_me_jni(env, 171);
    j->gaoe = a11_me_jni(env, 173);
    j->gstr = a11_me_jni(env, 169);
    j->rstr = a11_me_jni(env, 170);
    j->excclear = a11_me_jni(env, 17);
    j->rn = a11_me_jni(env, 215);

    cls = j->fc(env, clsname);
    if (!cls) {
        j->excclear(env);
        c->fail++;
        return;
    }
    mcls = j->fc(env, "java/lang/reflect/Method");
    ccls = j->fc(env, "java/lang/Class");
    gdm = j->gmid(env, ccls, "getDeclaredMethods",
                  "()[Ljava/lang/reflect/Method;");
    arr = j->com(env, cls, gdm);
    if (!arr) {
        j->excclear(env);
        c->fail++;
        return;
    }
    n = j->arl(env, arr);
    for (k = 0; k < n; k++) {
        void *m = j->gaoe(env, arr, k);
        void *so;
        unsigned char cp = 0;
        const char *mn;
        int mods;
        void *pt, *rt;
        char ptmp[64];
        int pi, pn;
        int o;
        if (!m)
            continue;
        gnm = j->gmid(env, mcls, "getName", "()Ljava/lang/String;");
        so = j->com(env, m, gnm);
        mn = so ? j->gstr(env, so, &cp) : 0;
        if (!mn || strcmp(mn, methname) != 0) {
            if (so)
                j->rstr(env, so, mn);
            continue;
        }
        gmod = j->gmid(env, mcls, "getModifiers", "()I");
        mods = j->cim(env, m, gmod);
        if (!(mods & 0x100)) {          /* ACC_NATIVE */
            j->rstr(env, so, mn);
            continue;
        }
        gpt = j->gmid(env, mcls, "getParameterTypes",
                      "()[Ljava/lang/Class;");
        pt = j->com(env, m, gpt);
        grt = j->gmid(env, mcls, "getReturnType", "()Ljava/lang/Class;");
        rt = j->com(env, m, grt);
        o = 0;
        sig[o++] = '(';
        pn = pt ? j->arl(env, pt) : 0;
        for (pi = 0; pi < pn && o < (int)sizeof(sig) - 32; pi++) {
            void *pc = j->gaoe(env, pt, pi);
            a11_class_desc(j, env, pc, ptmp, sizeof(ptmp));
            o += snprintf(sig + o, sizeof(sig) - o, "%s", ptmp);
        }
        sig[o++] = ')';
        a11_class_desc(j, env, rt, ptmp, sizeof(ptmp));
        o += snprintf(sig + o, sizeof(sig) - o, "%s", ptmp);
        sig[o] = 0;
        {
            struct {
                const char *n;
                const char *s;
                void *f;
            } nm;
            int rc;
            nm.n = methname;
            nm.s = sig;
            nm.f = (void *)(c->base + val);
            rc = j->rn(env, cls, &nm, 1);
            if (rc != 0)
                j->excclear(env);
            c->ok++;
            if (c->logged < 200) {
                char b[320];
                int bn = snprintf(b, sizeof(b),
                                  "IMPLREG %s.%s %s rc=%d mods=%x\n",
                                  clsname, methname, sig, rc, mods);
                if (bn > 0)
                    write(2, b, (size_t)bn);
                c->logged++;
            }
            j->rstr(env, so, mn);
            return;
        }
    }
    c->fail++;
    if (c->logged < 200) {
        char b[240];
        int bn = snprintf(b, sizeof(b), "IMPLMISS %s.%s\n", clsname,
                          methname);
        if (bn > 0)
            write(2, b, (size_t)bn);
        c->logged++;
    }
}

static void a11_register_implicit_natives(void *env, const char *path,
                                          unsigned long base)
{
    struct a11_regctx c;
    memset(&c, 0, sizeof(c));
    c.env = env;
    c.base = base;
    p_elf_java_syms(path, reg_sym_cb, &c);
    {
        char b[160];
        int n = snprintf(b, sizeof(b), "IMPLREG done ok=%d fail=%d\n",
                         c.ok, c.fail);
        if (n > 0)
            write(2, b, (size_t)n);
    }
}

static int a11_helper_run(void *env, void *cls, void *jpath)
{
    void **t = *(void ***)env;
    const char *(*gstr)(void *, void *, unsigned char *) =
        (const char *(*)(void *, void *, unsigned char *))t[169];
    void (*rstr)(void *, void *, const char *) =
        (void (*)(void *, void *, const char *))t[170];
    unsigned char copy = 0;
    const char *path;
    void *h;
    int (*onload)(JavaVM *, void *);
    int rc = -1;
    (void)cls;
    if (!jpath)
        return -1;
    path = gstr(env, jpath, &copy);
    if (!path)
        return -1;
    h = a11_find_loaded_handle(path);
    if (!h)
        h = RTLD_NOLOAD ? dlopen(path, RTLD_NOW | RTLD_GLOBAL | RTLD_NOLOAD) : 0;
    if (!h)
        h = dlopen(path, RTLD_NOW | RTLD_GLOBAL);
    if (!h) {
        unsigned long addr = p_jni_onload_addr(path);
        if (addr && g_player_vm) {
            char b[160];
            int n = snprintf(b, sizeof(b),
                             "HELPER mapped JNI_OnLoad addr=%lx\n", addr);
            if (n > 0)
                write(2, b, (size_t)n);
            rc = ((int (*)(void *, void *))addr)(g_player_vm, 0);
            say_num("HELPER mapped rc -> ", rc);
            SAY(" ");
            write(2, path, strlen(path));
            SAY("\n");
            rstr(env, jpath, path);
            return rc;
        }
        SAY("HELPER dlopen fail ");
        write(2, path, strlen(path));
        SAY("\n");
        rstr(env, jpath, path);
        return -1;
    }
    a11_store_loaded_handle(path, h);
    onload = (int (*)(JavaVM *, void *))dlsym(h, "JNI_OnLoad");
    if (!onload) {
        SAY("HELPER no JNI_OnLoad ");
        write(2, path, strlen(path));
        SAY("\n");
    } else if (g_player_vm) {
        Dl_info hdi;
        rc = onload(g_player_vm, 0);
        say_num("HELPER JNI_OnLoad rc -> ", rc);
        SAY(" ");
        write(2, path, strlen(path));
        SAY("\n");
        if (rc == 65542 && dladdr((void *)onload, &hdi) &&
            hdi.dli_fbase) {
            a11_register_implicit_natives(env, path,
                                          (unsigned long)hdi.dli_fbase);
        }
    }
    rstr(env, jpath, path);
    return rc;
}

static int a11_helper_run_handle(void *env, void *cls, long long handle)
{
    void *h = (void *)(unsigned long)handle;
    void *sym;
    int rc;
    char b[128];
    int n;
    (void)cls;
    if (!h)
        return -1;
    sym = dlsym(h, "JNI_OnLoad");
    if (!sym) {
        SAY("HELPER handle no JNI_OnLoad\n");
        return -1;
    }
    rc = ((int (*)(void *, void *))sym)(g_player_vm, 0);
    n = snprintf(b, sizeof(b), "HELPER handle JNI_OnLoad rc=%d\n", rc);
    if (n > 0)
        write(2, b, (size_t)n);
    return rc;
}

static void a11_register_jni_helper_native(void *env, void *cls, void *helper)
{
    void **t = *(void ***)env;
    int (*rn)(void *, void *, const void *, int) =
        (int (*)(void *, void *, const void *, int))t[215];
    struct zyg_jni_native nm[2];
    (void)cls;
    nm[0].name = "run";
    nm[0].sig = "(Ljava/lang/String;)I";
    nm[0].fn = (void *)a11_helper_run;
    nm[1].name = "runHandle";
    nm[1].sig = "(J)I";
    nm[1].fn = (void *)a11_helper_run_handle;
    if (helper) {
        SAY("HELPER RegisterNatives -> ");
        say_num("", rn(env, helper, nm, 2));
        SAY("\n");
    }
}

/* Call libnativeloader's exported OpenNativeLibrary with the target app's
 * ClassLoader.  It returns the loader's handle without invoking JNI_OnLoad;
 * the helper class then invokes JNI_OnLoad from the app class-loader
 * namespace. */
static long long a11_open_native_library_native(void *env, void *cls,
                                                void *jpath, void *jloader,
                                                void *jsearch)
{
    void **t = *(void ***)env;
    const char *(*gstr)(void *, void *, unsigned char *) =
        (const char *(*)(void *, void *, unsigned char *))t[169];
    void (*rstr)(void *, void *, const char *) =
        (void (*)(void *, void *, const char *))t[170];
    unsigned char c1 = 0, c2 = 0;
    const char *path, *search;
    void *hl, *h = 0;
    void *(*openlib)(void *, int, const char *, void *, const char *, int,
                     void *);
    (void)cls;
    if (!jpath)
        return 0;
    path = gstr(env, jpath, &c1);
    search = jsearch ? gstr(env, jsearch, &c2) : "";
    hl = dlopen("libnativeloader.so", RTLD_NOW | RTLD_GLOBAL);
    openlib = hl ? (void *(*)(void *, int, const char *, void *, const char *,
                              int, void *))dlsym(hl, "OpenNativeLibrary") : 0;
    if (openlib) {
        void (*init)(void) = hl
            ? (void (*)(void))dlsym(hl, "InitializeNativeLoader") : 0;
        void *(*findns)(void *, void *) = hl
            ? (void *(*)(void *, void *))dlsym(hl,
                    "FindNativeLoaderNamespaceByClassLoader") : 0;
        void *(*openns)(void *, const char *, void *, void *) = hl
            ? (void *(*)(void *, const char *, void *, void *))dlsym(hl,
                    "OpenNativeLibraryInNamespace") : 0;
        void *ns = findns ? findns(env, jloader) : 0;
        if (init) {
            SAY("OPENNATIVE init\n");
            init();
        }
        say_num("OPENNATIVE namespace -> ", (int)(unsigned long)ns);
        SAY("OPENNATIVE call ");
        write(2, path, strlen(path));
        SAY("\n");
        if (ns && openns)
            h = openns(env, path, ns, 0);
        else
            h = openlib(env, 30, path, jloader, search ? search : "",
                        0, 0);
        say_num("OPENNATIVE handle -> ", (int)(unsigned long)h);
    } else {
        SAY("OPENNATIVE no symbol\n");
    }
    rstr(env, jpath, path);
    if (jsearch)
        rstr(env, jsearch, search);
    return (long long)(unsigned long)h;
}

static void a11_set_source_dir_native(void *env, void *cls, void *jdir);
static void a11_set_library_path_native(void *env, void *cls, void *jdir);

/* Diagnostic replacement for android.os.Parcel.nativeReadStrongBinder.
 * Logs both the C++ IBinder and the Java object so a null
 * ServiceManager.checkService() result can be attributed to the Parcel
 * parse or to javaObjectForIBinder(). */
static void *a11_readstrong_probe(void *a0, void *a1, void *a2, void *a3)
{
    char b[192];
    int n = snprintf(b, sizeof(b),
                     "RSPROBE a0=%p a1=%p a2=%p a3=%p\n", a0, a1, a2, a3);
    if (n > 0)
        write(2, b, (size_t)n);
    return 0;
}

struct a11_sp1 { void *p; };

static void *a11_readstrong_diag(void *env, void *method,
                                 unsigned long long ptr)
{
    static struct a11_sp1 (*readstrong)(void *);
    static void *(*javaobj)(void *, void *);
    struct a11_sp1 binder;
    void *obj = 0;
    binder.p = 0;
    if (!readstrong) {
        void *hb = dlopen("libbinder.so", RTLD_NOW | RTLD_GLOBAL);
        void *ha = dlopen(
            A11_HOME_PATH("androidlibs/libandroid_runtime.so"),
            RTLD_NOW | RTLD_GLOBAL);
        readstrong = hb ? (struct a11_sp1 (*)(void *))dlsym(
            hb, "_ZNK7android6Parcel16readStrongBinderEv") : 0;
        javaobj = ha ? (void *(*)(void *, void *))dlsym(
            ha, "_ZN7android20javaObjectForIBinderEP7_JNIEnvRKNS_2spINS_7IBinderEEE") : 0;
    }
    if (readstrong && ptr)
        binder = readstrong((void *)(uintptr_t)ptr);
    if (binder.p && javaobj)
        obj = javaobj(env, &binder);
    {
        char b[160];
        int n = snprintf(b, sizeof(b),
                         "READSTRONG ptr=%llx b=%p obj=%p rs=%p jo=%p\n",
                         ptr, binder.p, obj, (void *)readstrong,
                         (void *)javaobj);
        if (n > 0)
            write(2, b, (size_t)n);
    }
    (void)method;
    return obj;
}

static void register_app_binder_natives(void *env)
{
    void **t = *(void ***)env;
    void *(*fc)(void *, const char *) =
        (void *(*)(void *, const char *))t[6];
    int (*rn)(void *, void *, const void *, int) =
        (int (*)(void *, void *, const void *, int))t[215];
    int real_binder = getenv("A11_REAL_BINDER") != 0;
    struct zyg_jni_native bm[2];
    void *bcls;
    if (!real_binder) {
    bcls = fc(env, "android/os/Binder");
    bm[0].name = "getNativeBBinderHolder";
    bm[0].sig = "()J";
    bm[0].fn = (void *)zyg_fake_holder;
    bm[1].name = "getNativeFinalizer";
    bm[1].sig = "()J";
    bm[1].fn = (void *)zyg_finalizer;
    if (bcls) {
        SAY("APPCHILD: RegisterNatives Binder fake holder -> ");
        say_num("", rn(env, bcls, bm, 2));
        SAY("\n");
    }
    {
        struct zyg_jni_native bi[2];
        void *bic = fc(env, "com/android/internal/os/BinderInternal");
        bi[0].name = "joinThreadPool";
        bi[0].sig = "()V";
        bi[0].fn = (void *)zyg_noop_any;
        bi[1].name = "getContextObject";
        bi[1].sig = "()Landroid/os/IBinder;";
        bi[1].fn = (void *)a11_fake_ctx;
        if (bic) {
            SAY("APPCHILD: RegisterNatives BinderInternal -> ");
            say_num("", rn(env, bic, bi, 2));
            SAY("\n");
        }
    }
    {
        struct zyg_jni_native bb[3];
        void *bbcls = fc(env, "android/os/Binder");
        bb[0].name = "blockUntilThreadAvailable";
        bb[0].sig = "()V";
        bb[0].fn = (void *)zyg_noop_any;
        bb[1].name = "clearCallingIdentity";
        bb[1].sig = "()J";
        bb[1].fn = (void *)zyg_zero_any;
        bb[2].name = "restoreCallingIdentity";
        bb[2].sig = "(J)V";
        bb[2].fn = (void *)zyg_noop_any;
        if (bbcls) {
            SAY("APPCHILD: RegisterNatives Binder identity -> ");
            say_num("", rn(env, bbcls, bb, 3));
            SAY("\n");
        }
    }
    }
    {
        /* The app child is forked from the zygote parent, which only has the
         * minimal Zygote registration.  Parcel.nativeCreate and the other
         * framework JNI entry points are registered by the full CHILDREG pass
         * in system_server, not in the parent.  Register the parcel/runtime
         * subset here before ActivityThread.attach() calls Parcel.obtain(). */
        /* The stub libhwui.so in stubs/ is first in LD_LIBRARY_PATH and its
         * zero-filled weak VectorDrawable vtables would interpose the real
         * ones through libandroid_runtime's NEEDED entry.  Preload the real
         * libhwui.so (same SONAME) so the loader reuses it instead. */
        dlopen(A11_HOME_PATH("androidlibs/libhwui.so"),
               RTLD_NOW | RTLD_GLOBAL);
        void *har = dlopen(A11_HOME_PATH("androidlibs/libandroid_runtime.so"),
                           RTLD_NOW | RTLD_GLOBAL);
        static const char *syms[] = {
            "_ZN7android26register_android_os_ParcelEP7_JNIEnv",
            "_ZN7android35register_android_app_ActivityThreadEP7_JNIEnv",
            "_Z27register_android_os_ProcessP7_JNIEnv",
            "_ZN7android32register_android_os_MessageQueueEP7_JNIEnv",
            "_ZN7android37register_android_content_AssetManagerEP7_JNIEnv",
            "_ZN7android38register_android_content_res_ApkAssetsEP7_JNIEnv",
            "_ZN7android42register_android_content_res_ConfigurationEP7_JNIEnv",
            "_ZN7android36register_android_content_StringBlockEP7_JNIEnv",
            "_ZN7android33register_android_content_XmlBlockEP7_JNIEnv",
            "_ZN7android38register_android_text_AndroidCharacterEP7_JNIEnv",
            "_ZN7android32register_android_text_HyphenatorEP7_JNIEnv",
            "_ZN7android39register_android_os_GraphicsEnvironmentEP7_JNIEnv",
            "_ZN7android52register_com_android_internal_util_VirtualRefBasePtrEP7_JNIEnv",
            "_ZN7android25register_android_util_LogEP7_JNIEnv",
            "_ZN7android30register_android_util_EventLogEP7_JNIEnv",
            "_ZN7android36register_android_util_MemoryIntArrayEP7_JNIEnv",
            "_ZN7android39register_android_util_jar_StrictJarFileEP7_JNIEnv",
        };
        int i;
        if (!har) {
            SAY("APPCHILD: no libandroid_runtime for Parcel\n");
        } else {
            for (i = 0; i < (int)(sizeof(syms) / sizeof(syms[0])); i++) {
                void (*fn)(void *) = (void (*)(void *))dlsym(har, syms[i]);
                if (fn) {
                    fn(env);
                    SAY("APPCHILD: registered runtime native ");
                    say_num("", i);
                    SAY("\n");
                } else {
                    SAY("APPCHILD: runtime native missing\n");
                }
            }
            if (getenv("A11_READSTRONG_PROBE")) {
                struct zyg_jni_native pr[1];
                void *pcls = fc(env, "android/os/Parcel");
                pr[0].name = "nativeReadStrongBinder";
                pr[0].sig = "(J)Landroid/os/IBinder;";
                pr[0].fn = (void *)a11_readstrong_probe;
                if (pcls) {
                    SAY("APPCHILD: RSPROBE -> ");
                    say_num("", rn(env, pcls, pr, 1));
                    SAY("\n");
                }
            }
            if (getenv("A11_READSTRONG_DIAG")) {
                struct zyg_jni_native pr[1];
                void *pcls = fc(env, "android/os/Parcel");
                pr[0].name = "nativeReadStrongBinder";
                pr[0].sig = "(J)Landroid/os/IBinder;";
                pr[0].fn = (void *)a11_readstrong_diag;
                if (pcls) {
                    SAY("APPCHILD: READSTRONG diag -> ");
                    say_num("", rn(env, pcls, pr, 1));
                    SAY("\n");
                }
            }
            {
                void *hw = dlopen(
                    A11_HOME_PATH("androidlibs/libhwui.so"),
                    RTLD_NOW | RTLD_GLOBAL);
                if (hw) {
                    load_maps_key();
                    interpose_pthreads();
                }
                void (*rg)(void *) = hw ? (void (*)(void *))dlsym(
                    hw, "register_android_graphics_classes") : 0;
                if (!rg)
                    rg = (void (*)(void *))dlsym(
                        har, "register_android_graphics_classes");
                if (!rg)
                    rg = (void (*)(void *))dlsym(
                        RTLD_DEFAULT, "register_android_graphics_classes");
                if (rg) {
                    rg(env);
                    SAY("APPCHILD: graphics classes registered\n");
                } else {
                    SAY("APPCHILD: no graphics registration\n");
                }
                /* This libhwui build's register_android_graphics_classes
                 * omits the Matrix JNI table, so WindowManagerService dies in
                 * Matrix.<clinit> with "No implementation found for
                 * nCreate".  Bind the 42-entry Matrix table directly. */
                if (rg) {
                    Dl_info hdi;
                    if (dladdr((void *)rg, &hdi) && hdi.dli_fbase &&
                        hdi.dli_fname &&
                        strstr(hdi.dli_fname, "libhwui")) {
                        void *mcls = fc(env, "android/graphics/Matrix");
                        const void *mtab =
                            (const char *)hdi.dli_fbase + 0x5a9190;
                        int mrc = mcls ? rn(env, mcls, mtab, 42) : -1;
                        char mb[192];
                        int mn = snprintf(mb, sizeof(mb),
                            "APPCHILD: Matrix JNI -> %d base=%p tab=%p "
                            "f0=%p f1=%p\n", mrc, hdi.dli_fbase, mtab,
                            ((void * const *)mtab)[2],
                            ((void * const *)mtab)[5]);
                        if (mn > 0)
                            write(2, mb, (size_t)mn);
                    } else {
                        SAY("APPCHILD: Matrix JNI skipped (stub hwui)\n");
                    }
                }
            }
            {
                void (*rb)(void *) = (void (*)(void *))dlsym(
                    har, "_Z26register_android_os_BinderP7_JNIEnv");
                if (rb) {
                    rb(env);
                    SAY("APPCHILD: real Binder registered\n");
                }
            }
            {
                /* java.lang.ref.Reference.getReferent()/clearReferent() are
                 * @FastNative.  The zygote parent never ran libart's
                 * register_java_lang_ref_Reference(), so ThreadLocalMap's
                 * expungeStaleEntries() jumps through a null ArtMethod entry
                 * (pc=0 in libart).  Bind the real libart table here. */
                void (*rr)(void *) = (void (*)(void *))dlsym(
                    RTLD_DEFAULT,
                    "_ZN3art32register_java_lang_ref_ReferenceEP7_JNIEnv");
                if (!rr) {
                    void *la = dlopen(A11_HOME_PATH("libart.so"),
                                      RTLD_NOW | RTLD_GLOBAL);
                    if (la)
                        rr = (void (*)(void *))dlsym(
                            la,
                            "_ZN3art32register_java_lang_ref_ReferenceEP7_JNIEnv");
                }
                if (rr) {
                    rr(env);
                    SAY("APPCHILD: java.lang.ref.Reference natives registered\n");
                } else {
                    SAY("APPCHILD: no java.lang.ref.Reference natives\n");
                }
            }
            {
                /* ActivityThread.main() calls Process.setArgV0("<pre-initialized>")
                 * and A11Bridge.setUpApp() calls Process.setArgv0("a11.home").
                 * Both land in AndroidRuntime::setArgv0(), which dereferences
                 * the global gRuntime; the probe created the VM with
                 * JNI_CreateJavaVM and only published mJavaVM, so gRuntime is
                 * not valid here and the call faults at
                 * libandroid_runtime+0x691c8.  The process name is cosmetic for
                 * this bring-up, so shadow the native with a no-op. */
                struct zyg_jni_native pn[1];
                void *pcls = fc(env, "android/os/Process");
                pn[0].name = "setArgV0";
                pn[0].sig = "(Ljava/lang/String;)V";
                pn[0].fn = (void *)zyg_noop_any;
                if (pcls) {
                    SAY("APPCHILD: RegisterNatives Process.setArgV0 -> ");
                    say_num("", rn(env, pcls, pn, 1));
                    SAY("\n");
                }
            }
            {
                struct zyg_jni_native bn[12];
                void *bcls = fc(env, "A11Bridge");
                bn[0].name = "nativeAttachBridge";
                bn[0].sig = "(ILjava/lang/String;)I";
                bn[0].fn = (void *)a11bridge_attach_native;
                bn[1].name = "nativeDisplayInit";
                bn[1].sig = "()I";
                bn[1].fn = (void *)a11_display_init_native;
                bn[2].name = "nativeDisplayPresent";
                bn[2].sig = "([III)V";
                bn[2].fn = (void *)a11_display_present_native;
                bn[3].name = "nativePatchHandleBind";
                bn[3].sig = "()V";
                bn[3].fn = (void *)a11_patch_handle_bind_native;
                bn[4].name = "nativeHandleBind";
                bn[4].sig = "(Ljava/lang/Object;Ljava/lang/Object;)V";
                bn[4].fn = (void *)a11_handle_bind_native;
                bn[5].name = "nativeReadTouch";
                bn[5].sig = "()I";
                bn[5].fn = (void *)a11bridge_read_touch_native;
                bn[6].name = "nativeMarkAttached";
                bn[6].sig = "()V";
                bn[6].fn = (void *)a11_app_mark_attached_native;
                bn[7].name = "nativeJniOnLoad";
                bn[7].sig = "(Ljava/lang/String;)V";
                bn[7].fn = (void *)a11_jni_onload_native;
                bn[8].name = "nativeRegisterJniHelper";
                bn[8].sig = "(Ljava/lang/Class;)V";
                bn[8].fn = (void *)a11_register_jni_helper_native;
                bn[9].name = "nativeOpenNativeLibrary";
                bn[9].sig = "(Ljava/lang/String;Ljava/lang/ClassLoader;Ljava/lang/String;)J";
                bn[9].fn = (void *)a11_open_native_library_native;
                bn[10].name = "nativeSetSourceDir";
                bn[10].sig = "(Ljava/lang/String;)V";
                bn[10].fn = (void *)a11_set_source_dir_native;
                bn[11].name = "nativeSetLibraryPath";
                bn[11].sig = "(Ljava/lang/String;)V";
                bn[11].fn = (void *)a11_set_library_path_native;
                if (bcls) {
                    SAY("APPCHILD: RegisterNatives A11Bridge -> ");
                    say_num("", rn(env, bcls, bn, 12));
                    SAY("\n");
                } else {
                    SAY("APPCHILD: no A11Bridge class\n");
                }
            }
        }
    }
}

/* Standalone app-player registration: the app process has no zygote parent
 * to install the property shim.  Build.<clinit> indexes SUPPORTED_ABIS[0],
 * so the empty QNX property area must be replaced with the A11 ABI values
 * before Resources.getSystem() initializes Build. */
static char g_app_source_dir[512];
static char g_app_lib_path[2048];

static void a11_set_library_path_native(void *env, void *cls, void *jdir)
{
    void **t = *(void ***)env;
    const char *(*gstr)(void *, void *, unsigned char *) =
        (const char *(*)(void *, void *, unsigned char *))t[169];
    void (*rstr)(void *, void *, const char *) =
        (void (*)(void *, void *, const char *))t[170];
    unsigned char c = 0;
    const char *s;
    (void)cls;
    if (!jdir)
        return;
    s = gstr(env, jdir, &c);
    if (s) {
        strncpy(g_app_lib_path, s, sizeof(g_app_lib_path) - 1);
        g_app_lib_path[sizeof(g_app_lib_path) - 1] = 0;
        SAY("LIBPATH set ");
        write(2, g_app_lib_path, strlen(g_app_lib_path));
        SAY("\n");
    }
    rstr(env, jdir, s);
}

static void a11_set_source_dir_native(void *env, void *cls, void *jdir)
{
    void **t = *(void ***)env;
    const char *(*gstr)(void *, void *, unsigned char *) =
        (const char *(*)(void *, void *, unsigned char *))t[169];
    void (*rstr)(void *, void *, const char *) =
        (void (*)(void *, void *, const char *))t[170];
    unsigned char c = 0;
    const char *s;
    (void)cls;
    if (!jdir)
        return;
    s = gstr(env, jdir, &c);
    if (s) {
        strncpy(g_app_source_dir, s, sizeof(g_app_source_dir) - 1);
        g_app_source_dir[sizeof(g_app_source_dir) - 1] = 0;
        SAY("SOURCE dir set ");
        write(2, g_app_source_dir, strlen(g_app_source_dir));
        SAY("\n");
    }
    rstr(env, jdir, s);
}

static void *a11_runtime_native_load_common(void *env, void *jfile,
                                            void *jloader)
{
    void **t = *(void ***)env;
    const char *(*gstr)(void *, void *, unsigned char *) =
        (const char *(*)(void *, void *, unsigned char *))t[169];
    void (*rstr)(void *, void *, const char *) =
        (void (*)(void *, void *, const char *))t[170];
    unsigned char c1 = 0;
    const char *path;
    char full[768];
    void *h;
    void *sym;
    char b[400];
    int n;
    if (!jfile)
        return 0;
    path = gstr(env, jfile, &c1);
    if (path && a11_find_loaded_handle(path)) {
        n = snprintf(b, sizeof(b),
                     "NATIVELOAD already preloaded %s\n", path);
        if (n > 0)
            write(2, b, (size_t)n);
        rstr(env, jfile, path);
        return 0;
    }
    full[0] = 0;
    if (path && !strchr(path, '/') && g_app_source_dir[0]) {
        snprintf(full, sizeof(full), "%s!/lib/armeabi-v7a/%s",
                 g_app_source_dir, path);
    } else if (path) {
        strncpy(full, path, sizeof(full) - 1);
        full[sizeof(full) - 1] = 0;
    }
    n = snprintf(b, sizeof(b), "NATIVELOAD path=%s full=%s\n",
                 path ? path : "(null)", full);
    if (n > 0)
        write(2, b, (size_t)n);
    h = 0;
    if (0 && full[0] && jloader) {
        void *hl = dlopen("libnativeloader.so", RTLD_NOW | RTLD_GLOBAL);
        void *(*openlib)(void *, int, const char *, void *, const char *,
                         int, void *) = hl
            ? (void *(*)(void *, int, const char *, void *, const char *,
                         int, void *))dlsym(hl, "OpenNativeLibrary") : 0;
        if (openlib) {
            h = openlib(env, 30, full, jloader,
                        g_app_lib_path[0] ? g_app_lib_path : "", 0, 0);
            n = snprintf(b, sizeof(b), "NATIVELOAD opennative=%p libpath=%s\n",
                         h, g_app_lib_path[0] ? g_app_lib_path : "");
            if (n > 0)
                write(2, b, (size_t)n);
            n = snprintf(b, sizeof(b), "NATIVELOAD opennative=%p\n", h);
            if (n > 0)
                write(2, b, (size_t)n);
        }
    }
    if (!h)
        h = full[0] ? dlopen(full, RTLD_LAZY | RTLD_GLOBAL) : 0;
    if (!h) {
        const char *e = dlerror();
        n = snprintf(b, sizeof(b), "NATIVELOAD dlopen fail: %s\n",
                     e ? e : "?");
        if (n > 0)
            write(2, b, (size_t)n);
    } else {
        n = snprintf(b, sizeof(b), "NATIVELOAD handle=%p\n", h);
        if (n > 0)
            write(2, b, (size_t)n);
        sym = dlsym(h, "JNI_OnLoad");
        if (sym && g_player_vm) {
            int rc = ((int (*)(void *, void *))sym)(g_player_vm, 0);
            n = snprintf(b, sizeof(b), "NATIVELOAD JNI_OnLoad rc=%d\n", rc);
            if (n > 0)
                write(2, b, (size_t)n);
        } else {
            SAY("NATIVELOAD no JNI_OnLoad\n");
        }
    }
    rstr(env, jfile, path);
    return 0;
}

static void *a11_runtime_native_load2(void *env, void *cls, void *jfile,
                                      void *jloader)
{
    (void)cls;
    return a11_runtime_native_load_common(env, jfile, jloader);
}

static void *a11_runtime_native_load3(void *env, void *cls, void *jfile,
                                      void *jloader, void *jcaller)
{
    (void)cls;
    (void)jcaller;
    return a11_runtime_native_load_common(env, jfile, jloader);
}

/* ClassLoaderFactory's namespace helper normally comes from libnativeloader.
 * The player has no Android linker namespaces, so return null and let the
 * framework fall back to a plain PathClassLoader. */
static void *clf_create_classloader_namespace(void *env, void *cls,
        void *parent, int target_sdk, void *search_path, void *permitted_path,
        int shared, void *soname)
{
    (void)env;
    (void)cls;
    (void)parent;
    (void)target_sdk;
    (void)search_path;
    (void)permitted_path;
    (void)shared;
    (void)soname;
    return 0;
}

/* The real libinput VelocityTracker crashes on this bionic/QNX mix during
 * nativeInitialize.  The tracker is only needed for fling velocity; register
 * inert JNI stubs so a tap (DOWN/UP) still reaches the view tree. */
static long a11_vt_init(void *env, void *cls, void *str)
{
    (void)env; (void)cls; (void)str;
    return 1;
}
static void a11_vt_add(void *env, void *cls, long p, void *ev)
{
    (void)env; (void)cls; (void)p; (void)ev;
}
static void a11_vt_compute(void *env, void *cls, long p, int units, float maxv)
{
    (void)env; (void)cls; (void)p; (void)units; (void)maxv;
}
static float a11_vt_getx(void *env, void *cls, long p, int id)
{
    (void)env; (void)cls; (void)p; (void)id;
    return 0.0f;
}
static float a11_vt_gety(void *env, void *cls, long p, int id)
{
    (void)env; (void)cls; (void)p; (void)id;
    return 0.0f;
}
static unsigned char a11_vt_estimator(void *env, void *cls, long p, int id,
                                      void *out)
{
    (void)env; (void)cls; (void)p; (void)id; (void)out;
    return 0;
}
static void a11_vt_clear(void *env, void *cls, long p)
{
    (void)env; (void)cls; (void)p;
}
static void a11_vt_dispose(void *env, void *cls, long p)
{
    (void)env; (void)cls; (void)p;
}

static void register_player_props(void *env)
{
    void **t = *(void ***)env;
    void *(*fc)(void *, const char *) =
        (void *(*)(void *, const char *))t[6];
    int (*rn)(void *, void *, const void *, int) =
        (int (*)(void *, void *, const void *, int))t[215];
    struct zyg_jni_native pm[8];
    void *pcls = fc(env, "android/os/SystemProperties");
    pm[0].name = "native_get";
    pm[0].sig = "(Ljava/lang/String;Ljava/lang/String;)Ljava/lang/String;";
    pm[0].fn = (void *)zyg_prop_get2;
    pm[1].name = "native_get_int";
    pm[1].sig = "(Ljava/lang/String;I)I";
    pm[1].fn = (void *)zyg_prop_get_int;
    pm[2].name = "native_get_long";
    pm[2].sig = "(Ljava/lang/String;J)J";
    pm[2].fn = (void *)zyg_prop_get_long;
    pm[3].name = "native_get_boolean";
    pm[3].sig = "(Ljava/lang/String;Z)Z";
    pm[3].fn = (void *)zyg_prop_get_bool;
    pm[4].name = "native_set";
    pm[4].sig = "(Ljava/lang/String;Ljava/lang/String;)V";
    pm[4].fn = (void *)zyg_prop_set;
    pm[5].name = "native_add_change_callback";
    pm[5].sig = "()V";
    pm[5].fn = (void *)zyg_noop;
    pm[6].name = "native_report_sysprop_change";
    pm[6].sig = "()V";
    pm[6].fn = (void *)zyg_noop;
    pm[7].name = "native_find";
    pm[7].sig = "(Ljava/lang/String;)J";
    pm[7].fn = (void *)zyg_zero_long;
    say_num("PLAYER: FindClass SystemProperties -> ", pcls != 0);
    say_num("PLAYER: RegisterNatives SystemProperties -> ",
            pcls ? rn(env, pcls, pm, 8) : -1);
    {
        struct zyg_jni_native rl[1];
        void *rcls = fc(env, "java/lang/Runtime");
        rl[0].name = "nativeLoad";
        rl[0].sig =
            "(Ljava/lang/String;Ljava/lang/ClassLoader;Ljava/lang/Class;)Ljava/lang/String;";
        rl[0].fn = (void *)a11_runtime_native_load3;
        say_num("PLAYER: RegisterNatives Runtime.nativeLoad -> ",
                rcls ? rn(env, rcls, rl, 1) : -1);
    }
    {
        /* The standalone player also calls A11Bridge.setUpApp(), which uses
         * the display/JNI/native-library entry points.  The app-child path
         * registers this table later, but the player never forks, so register
         * it here as well.  Without nativeJniOnLoad the player aborts in
         * setUpApp with NoSuchMethodError. */
        struct zyg_jni_native bn[12];
        void *bcls = fc(env, "A11Bridge");
        bn[0].name = "nativeAttachBridge";
        bn[0].sig = "(ILjava/lang/String;)I";
        bn[0].fn = (void *)a11bridge_attach_native;
        bn[1].name = "nativeDisplayInit";
        bn[1].sig = "()I";
        bn[1].fn = (void *)a11_display_init_native;
        bn[2].name = "nativeDisplayPresent";
        bn[2].sig = "([III)V";
        bn[2].fn = (void *)a11_display_present_native;
        bn[3].name = "nativePatchHandleBind";
        bn[3].sig = "()V";
        bn[3].fn = (void *)a11_patch_handle_bind_native;
        bn[4].name = "nativeHandleBind";
        bn[4].sig = "(Ljava/lang/Object;Ljava/lang/Object;)V";
        bn[4].fn = (void *)a11_handle_bind_native;
        bn[5].name = "nativeReadTouch";
        bn[5].sig = "()I";
        bn[5].fn = (void *)a11bridge_read_touch_native;
        bn[6].name = "nativeMarkAttached";
        bn[6].sig = "()V";
        bn[6].fn = (void *)a11_app_mark_attached_native;
        bn[7].name = "nativeJniOnLoad";
        bn[7].sig = "(Ljava/lang/String;)V";
        bn[7].fn = (void *)a11_jni_onload_native;
        bn[8].name = "nativeRegisterJniHelper";
        bn[8].sig = "(Ljava/lang/Class;)V";
        bn[8].fn = (void *)a11_register_jni_helper_native;
        bn[9].name = "nativeOpenNativeLibrary";
        bn[9].sig = "(Ljava/lang/String;Ljava/lang/ClassLoader;Ljava/lang/String;)J";
        bn[9].fn = (void *)a11_open_native_library_native;
        bn[10].name = "nativeSetSourceDir";
        bn[10].sig = "(Ljava/lang/String;)V";
        bn[10].fn = (void *)a11_set_source_dir_native;
        bn[11].name = "nativeSetLibraryPath";
        bn[11].sig = "(Ljava/lang/String;)V";
        bn[11].fn = (void *)a11_set_library_path_native;
        say_num("PLAYER: RegisterNatives A11Bridge -> ",
                bcls ? rn(env, bcls, bn, 12) : -1);
        SAY("\n");
    }
    {
        struct zyg_jni_native cn[1];
        void *ccls = fc(env, "com/android/internal/os/ClassLoaderFactory");
        cn[0].name = "createClassloaderNamespace";
        cn[0].sig = "(Ljava/lang/ClassLoader;ILjava/lang/String;"
                    "Ljava/lang/String;ZLjava/lang/String;)"
                    "Ljava/lang/String;";
        cn[0].fn = (void *)clf_create_classloader_namespace;
        say_num("PLAYER: RegisterNatives ClassLoaderFactory -> ",
                ccls ? rn(env, ccls, cn, 1) : -1);
        SAY("\n");
    }
    if (getenv("A11_SQLITE_REG")) {
        /* Player mode skips AndroidRuntime::startReg(), so register the
         * SQLite JNI table explicitly.  Preload libsqlite and interpose the
         * bionic pthread/mutex ABI over QNX's before the JNI table is
         * registered: SQLiteGlobal calls sqlite3_initialize, which creates a
         * bionic-sized mutex on the stack.  Without the interposition QNX
         * writes a larger mutex over the stack canary and aborts. */
        void *hsql = dlopen(A11_HOME_PATH("androidlibs/libsqlite.so"),
                            RTLD_NOW | RTLD_GLOBAL);
        say_num("PLAYER: libsqlite preload -> ", hsql ? 1 : 0);
        SAY("\n");
        /* libinput is loaded lazily by VelocityTracker/MotionEvent.  Preload
         * it so the pthread/String8 GOT pass below covers it too. */
        void *hinp = dlopen(A11_HOME_PATH("stubs/libinput.so"),
                            RTLD_NOW | RTLD_GLOBAL);
        say_num("PLAYER: libinput preload -> ", hinp ? 1 : 0);
        SAY("\n");
        load_maps_key();
        interpose_pthreads();
        void *hr = dlopen("libandroid_runtime.so", RTLD_NOW);
        static const char *ssyms[] = {
            "_ZN7android42register_android_database_SQLiteConnectionEP7_JNIEnv",
            "_ZN7android38register_android_database_SQLiteGlobalEP7_JNIEnv",
            "_ZN7android37register_android_database_SQLiteDebugEP7_JNIEnv",
            "_ZN7android38register_android_database_CursorWindowEP7_JNIEnv"
        };
        int si;
        for (si = 0; si < 4; si++) {
            void (*sfn)(void *) = hr
                ? (void (*)(void *))dlsym(hr, ssyms[si]) : 0;
            say_num("PLAYER: SQLite register -> ", sfn ? 1 : 0);
            if (sfn)
                sfn(env);
        }
        /* Touch/gesture natives used by AppCompat/RecyclerView.  These are
         * part of the same libandroid_runtime JNI table that player mode
         * skips; without VelocityTracker every drag throws and the click is
         * never delivered. */
        static const char *vsyms[] = {
            "_ZN7android37register_android_view_VelocityTrackerEP7_JNIEnv",
            "_ZN7android33register_android_view_MotionEventEP7_JNIEnv",
            "_ZN7android30register_android_view_KeyEventEP7_JNIEnv",
            "_ZN7android33register_android_view_InputDeviceEP7_JNIEnv",
            "_ZN7android34register_android_view_InputChannelEP7_JNIEnv",
            "_ZN7android40register_android_view_InputEventReceiverEP7_JNIEnv",
            "_ZN7android32register_android_view_InputQueueEP7_JNIEnv",
            "_ZN7android33register_android_view_PointerIconEP7_JNIEnv"
        };
        int vi;
        for (vi = 0; vi < 8; vi++) {
            void (*vfn)(void *) = hr
                ? (void (*)(void *))dlsym(hr, vsyms[vi]) : 0;
            say_num("PLAYER: VIEW register -> ", vfn ? 1 : 0);
            if (vfn)
                vfn(env);
        }
        {
            struct zyg_jni_native vt[8];
            void *vcls = fc(env, "android/view/VelocityTracker");
            vt[0].name = "nativeInitialize";
            vt[0].sig = "(Ljava/lang/String;)J";
            vt[0].fn = (void *)a11_vt_init;
            vt[1].name = "nativeAddMovement";
            vt[1].sig = "(JLandroid/view/MotionEvent;)V";
            vt[1].fn = (void *)a11_vt_add;
            vt[2].name = "nativeComputeCurrentVelocity";
            vt[2].sig = "(JIF)V";
            vt[2].fn = (void *)a11_vt_compute;
            vt[3].name = "nativeGetXVelocity";
            vt[3].sig = "(JI)F";
            vt[3].fn = (void *)a11_vt_getx;
            vt[4].name = "nativeGetYVelocity";
            vt[4].sig = "(JI)F";
            vt[4].fn = (void *)a11_vt_gety;
            vt[5].name = "nativeGetEstimator";
            vt[5].sig = "(JILandroid/view/VelocityTracker$Estimator;)Z";
            vt[5].fn = (void *)a11_vt_estimator;
            vt[6].name = "nativeClear";
            vt[6].sig = "(J)V";
            vt[6].fn = (void *)a11_vt_clear;
            vt[7].name = "nativeDispose";
            vt[7].sig = "(J)V";
            vt[7].fn = (void *)a11_vt_dispose;
            say_num("PLAYER: VT stubs -> ",
                    vcls ? rn(env, vcls, vt, 8) : -1);
            SAY("\n");
        }
    } else {
        /* The SQLiteGlobal registration runs sqlite3_initialize and trips
         * libsqlite's bionic/QNX TLS canary mismatch.  The UI/player path
         * does not need it; enable with A11_SQLITE_REG=1 once the canary
         * interposition is fixed. */
        SAY("PLAYER: SQLite JNI registration skipped\n");
    }
}

/* App children fork through the real Zygote.nativeForkAndSpecialize and then
 * call ZygoteHooks.nativePostForkChild from Java.  QNX hands the child clean
 * file-backed code pages, so re-apply the probe's in-memory patches there
 * before the runtime reinitializes.  The system_server child already did this
 * in zyg_child_post_fork (g_patches_applied is set) and simply passes
 * through.  The native is in libart (not libandroid_runtime). */
/* The real libandroid_servers pulls in the HIDL service chain and crashes on
 * QNX before DisplayManagerService.  Keep the generated server stubs, but
 * register the real libandroid_runtime core natives (graphics, ColorSpace,
 * SurfaceControl, ...) in the system server with the same startReg entry the
 * app child already uses. */
static void register_system_server_runtime(void *env)
{
    void *har = dlopen("libandroid_runtime.so", RTLD_NOW);
    int (*start)(void *) = har ? (int (*)(void *))dlsym(har,
        "_ZN7android14AndroidRuntime8startRegEP7_JNIEnv") : 0;
    if (start) {
        int rc = start(env);
        say_num("SYSSERVER: startReg -> ", rc);
        SAY("\n");
    } else {
        SAY("SYSSERVER: startReg missing\n");
    }
}

static void *memlog_thread(void *unused)
{
    (void)unused;
    for (;;) {
        struct rusage ru;
        char b[192];
        int n;
        memset(&ru, 0, sizeof(ru));
        if (getrusage(RUSAGE_SELF, &ru) == 0) {
            n = snprintf(b, sizeof(b),
                "MEMLOG pid=%d maxrss=%ld ixrss=%ld idrss=%ld isrss=%ld "
                "nvcsw=%ld nivcsw=%ld\n",
                (int)getpid(), (long)ru.ru_maxrss, (long)ru.ru_ixrss,
                (long)ru.ru_idrss, (long)ru.ru_isrss,
                (long)ru.ru_nvcsw, (long)ru.ru_nivcsw);
        } else {
            n = snprintf(b, sizeof(b),
                "MEMLOG pid=%d getrusage failed\n", (int)getpid());
        }
        if (n > 0)
            write(2, b, (size_t)n);
        ws1_scan_stub_slots();
        sleep(5);
    }
    return 0;
}

static void start_memlog(void)
{
    static int started;
    unsigned t;
    if (started)
        return;
    started = 1;
    if (a11_pthread_create(&t, 0, memlog_thread, 0) != 0)
        SAY("MEMLOG: thread create failed\n");
}

static void zyg_postforkchild(void *env, void *cls, long long token,
                              int flags, int is_system_server,
                              int is_zygote, void *isa)
{
    start_memlog();
    {
        char ab[96];
        int an = snprintf(ab, sizeof(ab),
                          "APPCHILD enter pid=%d token=%lld patched=%d\n",
                          (int)getpid(), token, g_patches_applied);
        if (an > 0)
            write(2, ab, (size_t)an);
    }
    if (!g_patches_applied) {
        g_child_main_pthread = (void *)pthread_self();
        reapply_code_patches("app");
        hookcheck("app");
        g_patches_applied = 1;
        SAY("APPCHILD: code patches reapplied\n");
    }
    register_app_binder_natives(env);
    if (!is_system_server)
        call_static_void(env, "A11Bridge", "installApp", "()V");
    if (g_real_postforkchild && is_system_server) {
        void (*fn)(void *, void *, long long, int, int, int, void *) =
            (void (*)(void *, void *, long long, int, int, int, void *))
            g_real_postforkchild;
        fn(env, cls, token, flags, is_system_server, is_zygote, isa);
    } else if (g_real_postforkchild) {
        /* The QNX app child inherits a runtime whose thread pool was not
         * torn down like Linux's; the real postForkChild aborts with
         * "Check failed: thread_pool_ == nullptr".  Keep the inherited
         * runtime and let handleChildProc start the app. */
        SAY("APPCHILD: skipping real postForkChild\n");
    } else {
        SAY("APPCHILD: no real postForkChild\n");
    }
}

static void zyg_child_post_fork(void *env, int runtime_flags)
{
    void **t = *(void ***)env;
    void *(*fclass)(void *, const char *) =
        (void *(*)(void *, const char *))t[6];
    void *(*gsmid)(void *, void *, const char *, const char *) =
        (void *(*)(void *, void *, const char *, const char *))t[113];
    void (*csvm)(void *, void *, void *, ...) =
        (void (*)(void *, void *, void *, ...))t[141];
    void (*csvma)(void *, void *, void *, void *) =
        (void (*)(void *, void *, void *, void *))t[143];
    void *(*newstr)(void *, const char *) =
        (void *(*)(void *, const char *))t[167];
    void *(*excp)(void *) = (void *(*)(void *))t[15];
    void (*excdesc)(void *) = (void (*)(void *))t[16];
    void (*excclear)(void *) = (void (*)(void *))t[17];
    void *token;
    void *hc, *mid, *mid2, *isa;
    union { long long j; int i; unsigned char z; void *l; }
        jv[5] __attribute__((aligned(8)));
    g_child_main_pthread = (void *)pthread_self();
    token = *(void **)((char *)env + g_self_off);
    reapply_code_patches("child");
    hookcheck("child");
    g_patches_applied = 1;
    say_num("ZYGCHILD pid -> ", (int)getpid());
    say_num("ZYGCHILD: token ok -> ", token != 0);
    hc = fclass(env, "dalvik/system/ZygoteHooks");
    if (!hc || excp(env)) {
        SAY("ZYGCHILD: no ZygoteHooks\n");
        if (excp(env)) { excdesc(env); excclear(env); }
        return;
    }
    mid2 = gsmid(env, hc, "postForkSystemServer", "(I)V");
    if (mid2) {
        jv[0].i = runtime_flags;
        csvma(env, hc, mid2, jv);
        SAY("ZYGCHILD: postForkSystemServer\n");
        if (excp(env)) {
            SAY("ZYGCHILD: postForkSystemServer threw:\n");
            excdesc(env);
            excclear(env);
        }
    }
    mid = gsmid(env, hc, "nativePostForkChild",
                "(JIZZLjava/lang/String;)V");
    if (!mid) {
        SAY("ZYGCHILD: no nativePostForkChild\n");
        if (excp(env)) { excdesc(env); excclear(env); }
        return;
    }
    isa = newstr(env, "arm");
    jv[0].j = (long long)(unsigned long)token;
    jv[1].i = runtime_flags;
    jv[2].z = 1;
    jv[3].z = 0;
    jv[4].l = isa;
    csvma(env, hc, mid, jv);
    if (excp(env)) {
        SAY("ZYGCHILD: nativePostForkChild threw:\n");
        excdesc(env);
        excclear(env);
    } else {
        SAY("ZYGCHILD: runtime reinitialized\n");
    }
    /* Do not call ZygoteHooks.postForkCommon() here: Zygote.forkSystemServer()
     * calls it immediately after nativeForkSystemServer returns.  Calling it
     * twice makes Daemons throw "already running" and kills the zygote. */
    SAY("ZYGCHILD: postForkCommon left to Java\n");
    if (getenv("A11_REG_ASSETS")) {
        void *har = dlopen(A11_HOME_PATH("androidlibs/libandroid_runtime.so"),
                           RTLD_NOW | RTLD_GLOBAL);
        load_maps();
        if (!har) {
            SAY("CHILDREG: dlopen failed\n");
        } else {
            /* libsqlite.so is dlopen'd lazily by the SQLite JNI registration
             * (register_android_database_SQLiteGlobal calls into sqlite3),
             * i.e. after the earlier GOT pass.  Without interposing it, QNX
             * pthread_mutex_init writes a QNX-sized mutex over bionic's
             * 4-byte pthread_mutex_t, which sits on the SQLite stack frame
             * right below its canary.  Preload and interpose before the
             * registration loop. */
            dlopen(A11_HOME_PATH("androidlibs/libsqlite.so"),
                   RTLD_NOW | RTLD_GLOBAL);
            /* Load the real libhwui (as libhwui.so) *before* the GOT pass
             * so its dlsym() goes through a11_dlsym and can resolve the
             * AHardwareBuffer glue that QNX's RTLD_DEFAULT cannot see. */
            g_hwui_real = dlopen(
                A11_HOME_PATH("androidlibs/libhwui.so"), RTLD_NOW);
            {
                char hb[96];
                int hn = snprintf(hb, sizeof(hb), "HWUIREAL %p\n",
                                  g_hwui_real);
                if (hn > 0)
                    write(2, hb, (size_t)hn);
            }
            load_maps();
            interpose_pthreads();
            /* Fake the whole SurfaceControl/Transaction native surface; the
             * display-query subset is re-registered with real fakes below. */
            install_extra_jni(env);
            patch_surface_create(har);
            patch_sc_jni_all(har);
            SAY("CHILDREG: extra SurfaceControl JNI -> installed\n");
            static const char *syms[] = {
                "_ZN7android37register_android_content_AssetManagerEP7_JNIEnv",
                "_ZN7android38register_android_content_res_ApkAssetsEP7_JNIEnv",
                "_ZN7android42register_android_content_res_ConfigurationEP7_JNIEnv",
                "_ZN7android36register_android_content_StringBlockEP7_JNIEnv",
                "_ZN7android25register_android_util_LogEP7_JNIEnv",
                "_ZN7android30register_android_util_EventLogEP7_JNIEnv",
                "_Z26register_android_os_BinderP7_JNIEnv",
                "_ZN7android25register_android_os_DebugEP7_JNIEnv",
                "_ZN7android31register_android_os_SystemClockEP7_JNIEnv",
                "_ZN7android36register_android_net_LocalSocketImplEP7_JNIEnv",
                "_Z27register_android_os_ProcessP7_JNIEnv",
                "_ZN7android32register_android_os_MessageQueueEP7_JNIEnv",
                "_ZN7android25register_android_os_TraceEP7_JNIEnv",
                "_ZN7android26register_android_os_ParcelEP7_JNIEnv",
                "_ZN7android31register_android_os_HidlSupportEP7_JNIEnv",
                "_ZN7android28register_android_os_HwBinderEP7_JNIEnv",
                "_ZN7android26register_android_os_HwBlobEP7_JNIEnv",
                "_ZN7android28register_android_os_HwParcelEP7_JNIEnv",
                "_ZN7android34register_android_os_HwRemoteBinderEP7_JNIEnv",
                "_ZN7android30register_android_os_HidlMemoryEP7_JNIEnv",
                "_ZN7android33register_android_content_XmlBlockEP7_JNIEnv",
                "_ZN7android36register_android_view_SurfaceControlEP7_JNIEnv",
                "_ZN7android42register_android_view_DisplayEventReceiverEP7_JNIEnv",
                "_ZN7android50register_android_os_incremental_IncrementalManagerEP7_JNIEnv",
                "_ZN7android57register_com_android_internal_content_NativeLibraryHelperEP7_JNIEnv",
                "_ZN7android42register_android_database_SQLiteConnectionEP7_JNIEnv",
                "_ZN7android38register_android_database_SQLiteGlobalEP7_JNIEnv",
                "_ZN7android37register_android_database_SQLiteDebugEP7_JNIEnv",
                "_ZN7android38register_android_database_CursorWindowEP7_JNIEnv",
                "_ZN7android27register_android_os_SELinuxEP7_JNIEnv",
                "_Z34register_android_media_AudioSystemP7_JNIEnv",
                "_Z33register_android_media_AudioTrackP7_JNIEnv",
                "_Z34register_android_media_AudioRecordP7_JNIEnv",
                "_Z38register_android_media_AudioAttributesP7_JNIEnv",
                "_Z45register_android_media_AudioProductStrategiesP7_JNIEnv",
                "_Z40register_android_media_AudioVolumeGroupsP7_JNIEnv",
                "_Z44register_android_media_AudioDeviceAttributesP7_JNIEnv",
                "_Z37register_android_media_MicrophoneInfoP7_JNIEnv",
                "_ZN7android36register_android_util_MemoryIntArrayEP7_JNIEnv",
                "_ZN7android30register_android_os_MemoryFileEP7_JNIEnv",
                "_ZN7android32register_android_os_SharedMemoryEP7_JNIEnv",
                "_ZN7android32register_android_os_NativeHandleEP7_JNIEnv",
                "_ZN7android31register_android_os_VintfObjectEP7_JNIEnv",
                "_ZN7android34register_android_os_UEventObserverEP7_JNIEnv",
                "_ZN7android35register_android_app_ActivityThreadEP7_JNIEnv",
                "_ZN7android34register_android_view_InputChannelEP7_JNIEnv",
                "_ZN7android40register_android_view_InputEventReceiverEP7_JNIEnv",
                "_Z39register_android_hardware_SensorManagerP7_JNIEnv",
                "_Z54register_android_hardware_display_DisplayManagerGlobalP7_JNIEnv",
                "_ZN7android30register_android_view_KeyEventEP7_JNIEnv",
                "_ZN7android33register_android_view_MotionEventP7_JNIEnv",
                "_ZN7android33register_android_view_InputDeviceEP7_JNIEnv",
                "_ZN7android29register_android_view_SurfaceEP7_JNIEnv",
                "_ZN7android36register_android_view_SurfaceSessionEP7_JNIEnv",
                "register_android_graphics_classes",
                "register_android_graphics_GraphicsStatsService",
            };
            const int nsyms = (int)(sizeof(syms) / sizeof(syms[0]));
            int ri;
            void *asset_fn = 0;
            for (ri = 0; ri < nsyms; ri++) {
                int (*fn)(void *) = 0;
                if (ri != 20)
                    fn = (int (*)(void *))dlsym(har, syms[ri]);
                if (!fn)
                    fn = (int (*)(void *))dlsym(RTLD_DEFAULT, syms[ri]);
                if (g_hwui_real &&
                    strcmp(syms[ri], "register_android_graphics_classes") == 0)
                    fn = (int (*)(void *))dlsym(g_hwui_real, syms[ri]);
                if (ri == 0 && fn)
                    asset_fn = (void *)fn;
                if (ri == 20 && !fn && asset_fn)
                    fn = (int (*)(void *))((char *)asset_fn - 0x5713c);
                if (ri == 21 && !fn && asset_fn)
                    fn = (int (*)(void *))((char *)asset_fn - 0x1ad50);
                if (ri == 22 && !fn && asset_fn)
                    fn = (int (*)(void *))((char *)asset_fn - 0x238bc);
                if (ri == 23 && !fn && asset_fn)
                    fn = (int (*)(void *))((char *)asset_fn - 0x12a8);
                if (ri == 24 && !fn && asset_fn)
                    fn = (int (*)(void *))((char *)asset_fn - 0x52b9c);
                if (fn) {
                    int rrc = fn(env);
                    char rb2[96];
                    int rn2 = snprintf(rb2, sizeof(rb2),
                                       "CHILDREG[%d] rc=%d\n", ri, rrc);
                    if (rn2 > 0)
                        write(2, rb2, (size_t)rn2);
                    if (excp && excp(env)) {
                        SAY("CHILDREG: exception follows\n");
                        excdesc(env);
                        excclear(env);
                    }
                } else {
                    SAY("CHILDREG: missing symbol\n");
                }
            }
            register_lsocket_natives(env);
            {
                void **bt = *(void ***)env;
                void *(*bfc)(void *, const char *) =
                    (void *(*)(void *, const char *))bt[6];
                int (*brn)(void *, void *, const void *, int) =
                    (int (*)(void *, void *, const void *, int))bt[215];
                struct zyg_jni_native bn[2];
                void *bcls = bfc(env, "A11Bridge");
                bn[0].name = "nativeStartServer";
                bn[0].sig = "()I";
                bn[0].fn = (void *)a11bridge_start_server_native;
                bn[1].name = "nativeSendFrame";
                bn[1].sig = "([B)V";
                bn[1].fn = (void *)a11bridge_send_frame_native;
                if (bcls) {
                    SAY("CHILDREG: A11Bridge natives -> ");
                    say_num("", brn(env, bcls, bn, 2));
                    SAY("\n");
                } else {
                    SAY("CHILDREG: no A11Bridge class\n");
                }
            }
            call_static_void(env, "A11Bridge", "startServer", "()V");
            /* libandroid_runtime is loaded by now; its address is above the
             * old 4 MB maps-buffer cutoff, so the earlier interposition pass
             * never patched its GOT.  Without this its pthread_mutex_* calls
             * go straight to QNX and a QNX-sized mutex overwrites the 4-byte
             * android::Mutex inside JavaBBinderHolder (mBinder at +4). */
            interpose_pthreads();
            /* The IBJ diagnostic hook is logging-only (it replays the original
             * function via a trampoline), but it makes several JNI calls on
             * Parcel.writeStrongBinder's hot path and caused intermittent
             * wild-jump crashes during the PMS scan (SAFE pc outside every
             * module, lr = libandroid_runtime+0xba8c1).  Keep the pthread
             * interposition above; skip the probe. */
            /* install_ibinder_probe(); */
            {
                void **tt2 = *(void ***)env;
                void *(*fc2b)(void *, const char *) =
                    (void *(*)(void *, const char *))tt2[6];
                int (*rnb)(void *, void *, const void *, int) =
                    (int (*)(void *, void *, const void *, int))tt2[215];
                void *fcls = fc2b(env,
                    "android/os/FileObserver$ObserverThread");
                struct { const char *name; const char *sig; void *fn; } fj[4];
                fj[0].name = "init";
                fj[0].sig = "()I";
                fj[0].fn = (void *)zyg_minus_one;
                fj[1].name = "startWatching";
                fj[1].sig = "(I[Ljava/lang/String;I[I)V";
                fj[1].fn = (void *)zyg_noop;
                fj[2].name = "stopWatching";
                fj[2].sig = "(I[I)V";
                fj[2].fn = (void *)zyg_noop;
                fj[3].name = "observe";
                fj[3].sig = "(I)V";
                fj[3].fn = (void *)zyg_noop;
                if (fcls) {
                    SAY("CHILDREG: FileObserver stubs -> ");
                    say_num("", rnb(env, fcls, fj, 4));
                    SAY("\n");
                }
                {
                    void *scls = fc2b(env, "android/view/SurfaceControl");
                    struct { const char *name; const char *sig; void *fn; } sj;
                    sj.name = "nativeGetCompositionDataspaces";
                    sj.sig = "()[I";
                    sj.fn = (void *)zyg_int2_array;
                    if (scls) {
                        SAY("CHILDREG: SurfaceControl dataspaces -> ");
                        say_num("", rnb(env, scls, &sj, 1));
                        SAY("\n");
                    }
                }
            }
            {
                void **tt = *(void ***)env;
                void *(*fc2)(void *, const char *) =
                    (void *(*)(void *, const char *))tt[6];
                int (*rn)(void *, void *, const void *, int) =
                    (int (*)(void *, void *, const void *, int))tt[215];
                void *bic = fc2(env, "com/android/internal/os/BinderInternal");
                struct { const char *name; const char *sig; void *fn; } jn[2];
                jn[0].name = "joinThreadPool";
                jn[0].sig = "()V";
                jn[0].fn = (void *)zyg_noop;
                jn[1].name = "getContextObject";
                jn[1].sig = "()Landroid/os/IBinder;";
                jn[1].fn = (void *)a11_fake_ctx;
                if (bic) {
                    SAY("CHILDREG: BinderInternal overrides -> ");
                    say_num("", rn(env, bic, &jn, 2));
                    SAY("\n");
                }
                {
                    void *bcls = fc2(env, "android/os/Binder");
                    struct { const char *name; const char *sig; void *fn; } bj[3];
                    bj[0].name = "blockUntilThreadAvailable";
                    bj[0].sig = "()V";
                    bj[0].fn = (void *)zyg_noop;
                    bj[1].name = "clearCallingIdentity";
                    bj[1].sig = "()J";
                    bj[1].fn = (void *)zyg_zero_long;
                    bj[2].name = "restoreCallingIdentity";
                    bj[2].sig = "(J)V";
                    bj[2].fn = (void *)zyg_noop_long;
                    if (bcls) {
                        SAY("CHILDREG: Binder identity/thread noop -> ");
                        say_num("", rn(env, bcls, bj, 3));
                        SAY("\n");
                    }
                }
                {
                    void *pcls = fc2(env, "android/os/Process");
                    struct { const char *name; const char *sig; void *fn; } pj;
                    pj.name = "setArgV0";
                    pj.sig = "(Ljava/lang/String;)V";
                    pj.fn = (void *)zyg_noop;
                    if (pcls) {
                        SAY("CHILDREG: Process.setArgV0 noop -> ");
                        say_num("", rn(env, pcls, &pj, 1));
                        SAY("\n");
                    }
                    pj.name = "getPidsForCommands";
                    pj.sig = "([Ljava/lang/String;)[I";
                    pj.fn = (void *)zyg_null3;
                    if (pcls) {
                        SAY("CHILDREG: Process.getPidsForCommands null -> ");
                        say_num("", rn(env, pcls, &pj, 1));
                        SAY("\n");
                    }
                }
                {
                    void *hcls = fc2(env, "android/os/HwBinder");
                    struct { const char *name; const char *sig; void *fn; } hj;
                    hj.name = "getService";
                    hj.sig = "(Ljava/lang/String;Ljava/lang/String;Z)Landroid/os/IHwBinder;";
                    hj.fn = (void *)zyg_hwbinder_getservice;
                    if (hcls) {
                        SAY("CHILDREG: HwBinder.getService null -> ");
                        say_num("", rn(env, hcls, &hj, 1));
                        SAY("\n");
                    }
                }
                {
                    void *dcls = fc2(env, "android/view/DisplayEventReceiver");
                    struct { const char *name; const char *sig; void *fn; } dj[3];
                    dj[0].name = "nativeInit";
                    dj[0].sig = "(Ljava/lang/ref/WeakReference;Landroid/os/MessageQueue;II)J";
                    dj[0].fn = (void *)zyg_zero_long;
                    dj[1].name = "nativeScheduleVsync";
                    dj[1].sig = "(J)V";
                    dj[1].fn = (void *)zyg_noop;
                    dj[2].name = "nativeDispose";
                    dj[2].sig = "(J)V";
                    dj[2].fn = (void *)zyg_noop;
                    if (dcls) {
                        SAY("CHILDREG: DisplayEventReceiver stubs -> ");
                        say_num("", rn(env, dcls, dj, 3));
                        SAY("\n");
                    }
                }
                {
                    void *sscls = fc2(env, "android/view/SurfaceSession");
                    struct { const char *name; const char *sig; void *fn; } ssj[2];
                    ssj[0].name = "nativeCreate";
                    ssj[0].sig = "()J";
                    ssj[0].fn = (void *)zyg_zero_long;
                    ssj[1].name = "nativeDestroy";
                    ssj[1].sig = "(J)V";
                    ssj[1].fn = (void *)zyg_noop;
                    if (sscls) {
                        SAY("CHILDREG: SurfaceSession stubs -> ");
                        say_num("", rn(env, sscls, ssj, 2));
                        SAY("\n");
                    }
                }
                {
                    void *scls = fc2(env, "android/hardware/SystemSensorManager");
                    struct { const char *name; const char *sig; void *fn; } sj[9];
                    sj[0].name = "nativeClassInit";
                    sj[0].sig = "()V";
                    sj[0].fn = (void *)zyg_noop;
                    sj[1].name = "nativeConfigDirectChannel";
                    sj[1].sig = "(JIII)I";
                    sj[1].fn = (void *)zyg_neg1;
                    sj[2].name = "nativeCreate";
                    sj[2].sig = "(Ljava/lang/String;)J";
                    sj[2].fn = (void *)zyg_dummy_long;
                    sj[3].name = "nativeCreateDirectChannel";
                    sj[3].sig = "(JJIILandroid/hardware/HardwareBuffer;)I";
                    sj[3].fn = (void *)zyg_neg1;
                    sj[4].name = "nativeDestroyDirectChannel";
                    sj[4].sig = "(JI)V";
                    sj[4].fn = (void *)zyg_noop;
                    sj[5].name = "nativeGetDynamicSensors";
                    sj[5].sig = "(JLjava/util/List;)V";
                    sj[5].fn = (void *)zyg_noop;
                    sj[6].name = "nativeGetSensorAtIndex";
                    sj[6].sig = "(JLandroid/hardware/Sensor;I)Z";
                    sj[6].fn = (void *)zyg_false;
                    sj[7].name = "nativeIsDataInjectionEnabled";
                    sj[7].sig = "(J)Z";
                    sj[7].fn = (void *)zyg_false;
                    sj[8].name = "nativeSetOperationParameter";
                    sj[8].sig = "(JII[F[I)I";
                    sj[8].fn = (void *)zyg_neg1;
                    if (scls) {
                        SAY("CHILDREG: SystemSensorManager stubs -> ");
                        say_num("", rn(env, scls, sj, 9));
                        SAY("\n");
                    }
                }
                {
                    void *icls = fc2(env,
                        "android/os/incremental/IncrementalManager");
                    struct { const char *name; const char *sig; void *fn; } ij;
                    ij.name = "nativeUnsafeGetFileSignature";
                    ij.sig = "(Ljava/lang/String;)[B";
                    ij.fn = (void *)zyg_null3;
                    if (icls) {
                        SAY("CHILDREG: IncrementalManager sig null -> ");
                        say_num("", rn(env, icls, &ij, 1));
                        SAY("\n");
                    }
                }
                {
                    void *ccls = fc2(env, "android/graphics/ColorSpace$Rgb");
                    struct { const char *name; const char *sig; void *fn; } cj[2];
                    cj[0].name = "nativeCreate";
                    cj[0].sig = "(FFFFFFF[F)J";
                    cj[0].fn = (void *)zyg_color_dummy_long;
                    cj[1].name = "nativeGetNativeFinalizer";
                    cj[1].sig = "()J";
                    cj[1].fn = (void *)zyg_color_finalizer;
                    if (ccls) {
                        SAY("CHILDREG: ColorSpace natives 0 -> ");
                        say_num("", rn(env, ccls, cj, 2));
                        SAY("\n");
                    }
                }
                {
                    /* finishBooting()/PHASE_BOOT_COMPLETED calls
                     * Debug.isVmapStack(); the real native walks a fake/ref
                     * object here and SIGBUSes on an unaligned decStrong. */
                    void *dcls = fc2(env, "android/os/Debug");
                    struct { const char *name; const char *sig; void *fn; } dj[1];
                    dj[0].name = "isVmapStack";
                    dj[0].sig = "()Z";
                    dj[0].fn = (void *)zyg_false_any;
                    if (dcls) {
                        SAY("CHILDREG: Debug.isVmapStack -> ");
                        say_num("", rn(env, dcls, dj, 1));
                        SAY("\n");
                    }
                }
                {
                    void *scls = fc2(env, "android/view/SurfaceControl");
                    struct { const char *name; const char *sig; void *fn; } sm[18];
                    sm[0].name = "nativeGetPhysicalDisplayIds";
                    sm[0].sig = "()[J";
                    sm[0].fn = (void *)sc_ids;
                    sm[1].name = "nativeGetPhysicalDisplayToken";
                    sm[1].sig = "(J)Landroid/os/IBinder;";
                    sm[1].fn = (void *)sc_token;
                    sm[2].name = "nativeGetDisplayInfo";
                    sm[2].sig = "(Landroid/os/IBinder;)Landroid/view/SurfaceControl$DisplayInfo;";
                    sm[2].fn = (void *)sc_info;
                    sm[3].name = "nativeGetDisplayConfigs";
                    sm[3].sig = "(Landroid/os/IBinder;)[Landroid/view/SurfaceControl$DisplayConfig;";
                    sm[3].fn = (void *)sc_configs;
                    sm[4].name = "nativeGetActiveConfig";
                    sm[4].sig = "(Landroid/os/IBinder;)I";
                    sm[4].fn = (void *)sc_active;
                    sm[5].name = "nativeGetActiveColorMode";
                    sm[5].sig = "(Landroid/os/IBinder;)I";
                    sm[5].fn = (void *)sc_colormode;
                    sm[6].name = "nativeGetDesiredDisplayConfigSpecs";
                    sm[6].sig = "(Landroid/os/IBinder;)Landroid/view/SurfaceControl$DesiredDisplayConfigSpecs;";
                    sm[6].fn = (void *)sc_desired;
                    sm[7].name = "nativeGetDisplayColorModes";
                    sm[7].sig = "(Landroid/os/IBinder;)[I";
                    sm[7].fn = (void *)sc_colormodes;
                    sm[8].name = "nativeGetHdrCapabilities";
                    sm[8].sig = "(Landroid/os/IBinder;)Landroid/view/Display$HdrCapabilities;";
                    sm[8].fn = (void *)sc_hdr;
                    sm[9].name = "nativeGetDisplayBrightnessSupport";
                    sm[9].sig = "(Landroid/os/IBinder;)Z";
                    sm[9].fn = (void *)sc_false;
                    sm[10].name = "nativeSetDisplayBrightness";
                    sm[10].sig = "(Landroid/os/IBinder;F)Z";
                    sm[10].fn = (void *)sc_false_f;
                    sm[11].name = "nativeSetDisplayPowerMode";
                    sm[11].sig = "(Landroid/os/IBinder;I)V";
                    sm[11].fn = (void *)sc_noop_tok_int;
                    sm[12].name = "nativeSetAutoLowLatencyMode";
                    sm[12].sig = "(Landroid/os/IBinder;Z)V";
                    sm[12].fn = (void *)sc_noop_tok_bool;
                    sm[13].name = "nativeSetGameContentType";
                    sm[13].sig = "(Landroid/os/IBinder;Z)V";
                    sm[13].fn = (void *)sc_noop_tok_bool;
                    sm[14].name = "nativeGetAutoLowLatencyModeSupport";
                    sm[14].sig = "(Landroid/os/IBinder;)Z";
                    sm[14].fn = (void *)sc_false;
                    sm[15].name = "nativeGetGameContentTypeSupport";
                    sm[15].sig = "(Landroid/os/IBinder;)Z";
                    sm[15].fn = (void *)sc_false;
                    sm[16].name = "nativeSetDesiredDisplayConfigSpecs";
                    sm[16].sig = "(Landroid/os/IBinder;Landroid/view/SurfaceControl$DesiredDisplayConfigSpecs;)Z";
                    sm[16].fn = (void *)sc_false;
                    sm[17].name = "nativeSetActiveColorMode";
                    sm[17].sig = "(Landroid/os/IBinder;I)Z";
                    sm[17].fn = (void *)sc_false;
                    if (scls) {
                        SAY("CHILDREG: fake display -> ");
                        say_num("", rn(env, scls, sm, 18));
                        SAY("\n");
                    }
                }
            }
        }
        if (getenv("A11_GOTCHECK")) {
            void *reg = dlsym(har, "_ZN7android38register_android_content_res_ApkAssetsEP7_JNIEnv");
            Dl_info di;
            unsigned long hb = 0;
            if (reg && dladdr(reg, &di))
                hb = (unsigned long)di.dli_fbase;
            {
                void *nw = dlsym(har, "_Znwj");
                void *mc = dlsym(har, "memcpy");
                void *pl = dlsym(har, "_ZN7android23PooledInputEventFactoryD1Ev");
                char c[256];
                int cn = snprintf(c, sizeof(c),
                    "GOTCHECK base=%lx nw=%lx gotnw=%lx mc=%lx gotmc=%lx pooled=%lx gotp=%lx\n",
                    hb, (unsigned long)nw,
                    hb ? *(unsigned long *)(hb + 0x11b73c) : 0,
                    (unsigned long)mc,
                    hb ? *(unsigned long *)(hb + 0x11dae0) : 0,
                    (unsigned long)pl,
                    hb ? *(unsigned long *)(hb + 0x11c6e0) : 0);
                if (cn > 0)
                    write(2, c, (size_t)cn);
                if (hb) {
                    void *(*nwfn)(unsigned) = (void *(*)(unsigned))nw;
                    void *p1 = nwfn(48);
                    void *p2 = malloc(48);
                    unsigned long *t = (unsigned long *)(hb + 0xf1df0);
                    cn = snprintf(c, sizeof(c),
                        "ALLOCCHECK nw48=%lx m48=%lx b0=%lx b1=%lx\n",
                        (unsigned long)p1, (unsigned long)p2,
                        p1 ? *(unsigned long *)p1 : 0,
                        p2 ? *(unsigned long *)p2 : 0);
                    if (cn > 0)
                        write(2, c, (size_t)cn);
                    t = (unsigned long *)(hb + 0x1062f8);
                    cn = snprintf(c, sizeof(c),
                        "TEXTVEN %08lx %08lx %08lx %08lx | %08lx %08lx %08lx %08lx\n",
                        t[0], t[1], t[2], t[3], t[4], t[5], t[6], t[7]);
                    if (cn > 0)
                        write(2, c, (size_t)cn);
                }
            }
        }
        a11_interpose_loaded();
        a11_afw_init();
        load_maps();
    }
    if (getenv("A11_CHILD_THREADTEST")) {
        void *rcls = fclass(env, "RestTest");
        void *rmid = rcls ? gsmid(env, rcls, "threadTest", "()V") : 0;
        if (rmid) {
            SAY("CHILDTHREAD: calling\n");
            csvm(env, rcls, rmid);
            if (excp(env)) {
                SAY("CHILDTHREAD: threw\n");
                excdesc(env);
                excclear(env);
            }
        } else {
            SAY("CHILDTHREAD: missing\n");
        }
    }
    if (getenv("A11_SLOTWATCH")) {
        char v = getenv("A11_SLOTWATCH")[0];
        if (v == '1') {
            unsigned wt = 0;
            a11_pthread_create(&wt, 0, slot_watch_thread, 0);
        } else if (v == '2') {
            patch_ws1_stub();
        }
    }
    if (getenv("A11_ASSETTEST")) {
        void *tc = fclass(env, "AssetTest");
        SAY("ASSETTEST: class=");
        say_num("", tc != 0);
        if (tc) {
            void *tm = gsmid(env, tc, getenv("A11_ASSETTEST_ASYNC") ? "checkWhenReady" : "check", "(Ljava/lang/String;)V");
            void *ta = newstr(env, getenv("A11_ASSETTEST"));
            say_num("ASSETTEST: method=", tm != 0);
            if (tm && ta) {
                csvm(env, tc, tm, ta);
                if (excp(env)) {
                    SAY("ASSETTEST: threw\n");
                    excdesc(env);
                    excclear(env);
                }
            } else if (excp(env)) {
                excdesc(env);
                excclear(env);
            }
        } else if (excp(env)) {
            excdesc(env);
            excclear(env);
        }
    }
    if (getenv("A11_CHILD_PAUSE")) {
        unsigned long lb = 0;
        int gi;
        for (gi = 0; gi < g_nmaps; gi++) {
            if (strstr(g_maps[gi].name, "libc.so.3") ||
                strstr(g_maps[gi].name, "ldqnx")) {
                lb = g_maps[gi].base;
                break;
            }
        }
        {
            char pb[96];
            int pn = snprintf(pb, sizeof(pb), "CHILDPAUSE libcbase=%lx\n", lb);
            if (pn > 0)
                write(2, pb, (size_t)pn);
        }
        sleep(180);
        SAY("CHILDPAUSE done\n");
    }
    if (getenv("A11_CHILD_DUMP")) {
        unsigned dt = 0;
        a11_pthread_create(&dt, 0, child_dump_thread, 0);
    }
    if (getenv("A11_FAKE_INSTALLD")) {
        pthread_t it;
        if (pthread_create(&it, 0, installd_server_thread, 0) == 0)
            SAY("INSTALLDSRV: thread started\n");
        else
            SAY("INSTALLDSRV: thread create failed\n");
    }
    force_typeface_init(env);
    start_boot_watcher(env);
}
/* Fork the system server.  The Java layer calls ZygoteHooks.preFork()
 * before and postForkCommon() afterwards, in both parent and child. */
static int zyg_fork_system_server(void *env, void *cls, int uid, int gid,
                                  void *gids, int runtime_flags, void *rlimits,
                                  long long permitted, long long effective)
{
    static int (*qfork)(void);
    int pid;
    (void)env;
    (void)cls;
    (void)uid;
    (void)gid;
    (void)gids;
    (void)runtime_flags;
    (void)rlimits;
    (void)permitted;
    (void)effective;
    if (!qfork) {
        void *hl = dlopen("/proc/boot/libc.so.3", RTLD_NOW);
        qfork = hl ? (int (*)(void))dlsym(hl, "fork") : 0;
        if (!qfork) {
            hl = dlopen("/proc/boot/libsocket.so.3", RTLD_NOW);
            qfork = hl ? (int (*)(void))dlsym(hl, "fork") : 0;
        }
        if (!qfork) {
            SAY("ZYGFORK: no fork\n");
            return -1;
        }
    }
    zyg_selfoff_init();
    pid = qfork();
    {
        char b[64];
        int n = snprintf(b, sizeof(b), "ZYGFORK pid=%d\n", pid);
        if (n > 0)
            write(2, b, (size_t)n);
    }
    if (pid == 0) {
        /* Do not dlopen in the QNX fork child: the loader mutex may have
         * belonged to a thread that does not exist in the child.  The symbol
         * is already linked into this process. */
        extern void a11_after_fork(void);
        a11_after_fork();
        SAY("ZYGFORK: after_fork\n");
        zyg_child_post_fork(env, runtime_flags);
    }
    return pid;
}

/* The real nativeForkAndSpecialize is the last piece of Zygote that assumes a
 * Linux process environment; on QNX it trips a stack canary in
 * libandroid_runtime after the spawn command arrives.  Use a plain fork and
 * let the Java child path (and our nativePostForkChild hook) do the rest. */
static int zyg_fork_and_specialize(void *env, void *cls,
                                   int uid, int gid, void *gids,
                                   int runtime_flags, void *rlimits,
                                   int mount_external, void *se_info,
                                   void *nice_name, void *fds_to_close,
                                   void *fds_to_ignore, int start_child_zygote,
                                   void *instruction_set, void *app_data_dir,
                                   int is_top_app, void *pkg_data,
                                   void *whitelisted_data, int bind_app_data,
                                   int bind_app_storage)
{
    static int (*qfork)(void);
    int pid;
    (void)cls;
    (void)uid;
    (void)gid;
    (void)gids;
    (void)rlimits;
    (void)mount_external;
    (void)se_info;
    (void)nice_name;
    (void)fds_to_close;
    (void)fds_to_ignore;
    (void)start_child_zygote;
    (void)app_data_dir;
    (void)is_top_app;
    (void)pkg_data;
    (void)whitelisted_data;
    (void)bind_app_data;
    (void)bind_app_storage;
    if (!qfork) {
        void *hl = dlopen("/proc/boot/libc.so.3", RTLD_NOW);
        qfork = hl ? (int (*)(void))dlsym(hl, "fork") : 0;
        if (!qfork) {
            hl = dlopen("/proc/boot/libsocket.so.3", RTLD_NOW);
            qfork = hl ? (int (*)(void))dlsym(hl, "fork") : 0;
        }
        if (!qfork) {
            SAY("ZYGFORKAS: no fork\n");
            return -1;
        }
    }
    zyg_selfoff_init();
    pid = qfork();
    {
        char b[64];
        int n = snprintf(b, sizeof(b), "ZYGFORKAS pid=%d\n", pid);
        if (n > 0)
            write(2, b, (size_t)n);
    }
    if (pid == 0) {
        void *hc = dlopen("liba11compat.so", RTLD_NOW);
        void (*af)(void) = hc ? (void (*)(void))dlsym(hc, "a11_after_fork") : 0;
        if (af) {
            af();
            SAY("ZYGFORKAS: after_fork\n");
        }
        g_patches_applied = 0;
        g_child_main_pthread = (void *)pthread_self();
        SAY("APPCHILD: direct startup begin\n");
        start_memlog();
        g_quiet_got = 1;
        g_got_verbose = 0;
        reapply_code_patches("app");
        g_quiet_got = 0;
        hookcheck("app");
        g_patches_applied = 1;
        SAY("APPCHILD: direct patches reapplied\n");
        register_app_binder_natives(env);
        call_static_void(env, "A11Bridge", "setUpApp", "()V");
        call_static_void(env, "A11Bridge", "installApp", "()V");
        {
            void **t = *(void ***)env;
            void *(*fclass)(void *, const char *) =
                (void *(*)(void *, const char *))t[6];
            void *(*gsmid)(void *, void *, const char *, const char *) =
                (void *(*)(void *, void *, const char *, const char *))t[113];
            void *(*newobjarr)(void *, int, void *, void *) =
                (void *(*)(void *, int, void *, void *))t[172];
            void (*csvm)(void *, void *, void *, ...) =
                (void (*)(void *, void *, void *, ...))t[141];
            void *(*excp)(void *) = (void *(*)(void *))t[15];
            void (*excdesc)(void *) = (void (*)(void *))t[16];
            void (*excclear)(void *) = (void (*)(void *))t[17];
            void *bcls = fclass(env, "A11Bridge");
            void *bmid = bcls ? gsmid(env, bcls, "runMain", "()V") : 0;
            (void)newobjarr;
            if (bcls && bmid) {
                start_app_watchdog();
                SAY("APPCHILD: calling A11Bridge.runMain\n");
                csvm(env, bcls, bmid);
                SAY("APPCHILD: A11Bridge.runMain returned\n");
            } else {
                SAY("APPCHILD: no A11Bridge.runMain\n");
            }
            if (excp(env)) {
                SAY("APPCHILD: A11Bridge.runMain threw:\n");
                a11_exc_dump(env);
            }
        }
        _exit(0);
    }
    return pid;
}

static void setup_zygote_socket(void)
{
    int fd;
    struct sockaddr_un sa;
    const char *path = A11_RUN_PATH("zygote.sock");
    char b[128];
    int n;
    void *hl;
    int (*qsock)(int, int, int);
    int (*qbind)(int, const struct sockaddr *, socklen_t);
    int (*qlisten)(int, int);
    int (*qunlink)(const char *);
    hl = dlopen("/proc/boot/libsocket.so.3", RTLD_NOW);
    if (hl)
        SAY("ZYGSOCK api=libsocket\n");
    if (!hl) {
        hl = dlopen("/proc/boot/libc.so.3", RTLD_NOW);
        if (hl)
            SAY("ZYGSOCK api=libc\n");
    }
    qsock = hl ? (int (*)(int, int, int))dlsym(hl, "socket") : 0;
    qbind = hl ? (int (*)(int, const struct sockaddr *, socklen_t))
                     dlsym(hl, "bind") : 0;
    qlisten = hl ? (int (*)(int, int))dlsym(hl, "listen") : 0;
    qunlink = hl ? (int (*)(const char *))dlsym(hl, "unlink") : 0;
    if (!qsock || !qbind || !qlisten) {
        SAY("ZYGSOCK no socket api\n");
        return;
    }
    fd = qsock(AF_UNIX, SOCK_STREAM, 0);
    if (fd < 0) {
        SAY("ZYGSOCK socket failed\n");
        if (n > 0) write(2, b, (size_t)n);
        return;
    }
    if (qunlink) qunlink(path);
    memset(&sa, 0, sizeof(sa));
    sa.sun_family = AF_UNIX;
    strncpy(sa.sun_path, path, sizeof(sa.sun_path) - 1);
    sa.sun_len = (unsigned char)(sizeof(sa) - sizeof(sa.sun_path) +
                                 strlen(sa.sun_path) + 1);
    if (qbind(fd, (struct sockaddr *)&sa, sizeof(sa)) != 0) {
        SAY("ZYGSOCK bind failed\n");
        if (n > 0) write(2, b, (size_t)n);
        close(fd);
        return;
    }
    if (qlisten(fd, 4) != 0) {
        SAY("ZYGSOCK listen failed\n");
        if (n > 0) write(2, b, (size_t)n);
    }
    n = snprintf(b, sizeof(b), "%d", fd);
    if (n > 0)
        setenv("ANDROID_SOCKET_zygote", b, 1);
    n = snprintf(b, sizeof(b), "ZYGSOCK fd=%d path=%s\n", fd, path);
    if (n > 0) write(2, b, (size_t)n);
    {
        int fd2;
        struct sockaddr_un sa2;
        const char *path2 = A11_RUN_PATH("usap_pool.sock");
        fd2 = qsock(AF_UNIX, SOCK_STREAM, 0);
        if (fd2 >= 0) {
            if (qunlink) qunlink(path2);
            memset(&sa2, 0, sizeof(sa2));
            sa2.sun_family = AF_UNIX;
            strncpy(sa2.sun_path, path2, sizeof(sa2.sun_path) - 1);
            sa2.sun_len = (unsigned char)(sizeof(sa2) - sizeof(sa2.sun_path) +
                                          strlen(sa2.sun_path) + 1);
            if (qbind(fd2, (struct sockaddr *)&sa2, sizeof(sa2)) == 0 &&
                qlisten(fd2, 4) == 0) {
                n = snprintf(b, sizeof(b), "%d", fd2);
                if (n > 0)
                    setenv("ANDROID_SOCKET_usap_pool_primary", b, 1);
                n = snprintf(b, sizeof(b), "ZYGSOCK usap fd=%d\n", fd2);
                if (n > 0) write(2, b, (size_t)n);
            } else {
                SAY("ZYGSOCK usap bind/listen failed\n");
            }
        }
    }
}

static void dlopen_env_list(const char *envname)
{
    const char *dl = getenv(envname);
    while (dl && *dl) {
        char name[256];
        size_t len;
        const char *colon = strchr(dl, ':');
        len = colon ? (size_t)(colon - dl) : strlen(dl);
        if (len >= sizeof(name))
            len = sizeof(name) - 1;
        memcpy(name, dl, len);
        name[len] = 0;
        if (len) {
            void *h = dlopen(name, RTLD_NOW | RTLD_GLOBAL);
            char line[512];
            const char *e = h ? 0 : dlerror();
            int n = snprintf(line, sizeof(line), "DLOPEN %s %s%s%s\n",
                             h ? "ok" : "fail", name,
                             e ? ": " : "", e ? e : "");
            if (n > 0)
                write(2, line,
                      (size_t)(n < (int)sizeof(line) ? n
                                                     : (int)sizeof(line) - 1));
        }
        if (!colon)
            break;
        dl = colon + 1;
    }
}

/* Belt-and-braces: the real SurfaceControl.nativeCreate implementation is
 * at libandroid_runtime+0xa5e10 in this build.  RegisterNatives on
 * android/view/SurfaceControl reports success for all 88 methods, yet WMS
 * still enters the C implementation, so force its entry to return a fake
 * handle (0x1000) directly.  Prologue-checked before patching. */
static void patch_surface_create(void *rt_handle)
{
    static const unsigned char stub[8] = {
        0x41, 0xf2, 0x00, 0x00, 0x00, 0x21, 0x70, 0x47
    };
    void *anchor = dlsym(rt_handle,
        "_ZN7android27register_android_os_SELinuxEP7_JNIEnv");
    Dl_info di;
    unsigned long base;
    unsigned char *p;
    char b[128];
    int n;
    if (!anchor || !dladdr(anchor, &di) || !di.dli_fbase)
        return;
    base = (unsigned long)di.dli_fbase;
    p = (unsigned char *)(base + 0xa5e10);
    if (p[0] != 0x2d || p[1] != 0xe9 || p[2] != 0xf0 || p[3] != 0x4f) {
        n = snprintf(b, sizeof(b), "SCCREATE unexpected %02x%02x%02x%02x\n",
                     p[0], p[1], p[2], p[3]);
        if (n > 0)
            write(2, b, (size_t)n);
        return;
    }
    {
        void *pg = (void *)((unsigned long)p & ~0xfffUL);
        if (mprotect(pg, 0x1000, PROT_READ | PROT_WRITE | PROT_EXEC) != 0) {
            SAY("SCCREATE mprotect failed\n");
            return;
        }
        memcpy(p, stub, sizeof(stub));
        __builtin___clear_cache((char *)p, (char *)p + sizeof(stub));
        mprotect(pg, 0x1000, PROT_READ | PROT_EXEC);
    }
    n = snprintf(b, sizeof(b), "SCCREATE patched at %lx\n",
                 (unsigned long)p);
    if (n > 0)
        write(2, b, (size_t)n);
}

static void *tlimit_idle(void *a)
{
    (void)a;
    sleep(60);
    return 0;
}

static pthread_t g_main_pthread;

/* ---- QNX libc hybrid pthread hooks -----------------------------------
 * Android libs resolve pthread_* to QNX libc directly (their @LIBC refs
 * match the system libc), so exporting the same names from the executable
 * is not enough.  Patch the QNX function entries with a short jump to a
 * dispatcher: app-library callers get the Bionic emulation, QNX callers
 * get a trampoline that runs the saved original prologue and continues at
 * entry+8.  The APK and its libraries are not modified. */
static void *g_tr_mutex_lock, *g_tr_mutex_unlock, *g_tr_mutex_trylock,
            *g_tr_mutex_init, *g_tr_mutex_destroy, *g_tr_once,
            *g_tr_pthread_create;

static int hyb_pthread_create(unsigned *thread, const void *attr,
                              void *(*start)(void *), void *arg)
{
    /* Android threads need the Bionic TLS block and stack policy; QNX
     * threads use the untouched implementation. */
    unsigned long ra = (unsigned long)__builtin_return_address(0);
    if (ra >= 0x40000000UL)
        return a11_pthread_create(thread, attr, start, arg);
    return ((int (*)(unsigned *, const void *, void *(*)(void *), void *))
            g_tr_pthread_create)(thread, attr, start, arg);
}

static int hyb_once(void *once, void (*init)(void))
{
    /* BB10/QNX libraries are mapped low (~0x01xxxxxx); Android PIE
     * libraries (and the shim) are mapped high.  Avoid dladdr here: a
     * QNX-internal once call during startup can recurse into the loader. */
    unsigned long ra = (unsigned long)__builtin_return_address(0);
    if (ra >= 0x40000000UL)
        return a11_pthread_once((volatile int *)once, init);
    return ((int (*)(void *, void (*)(void)))g_tr_once)(once, init);
}

static int hyb_mutex_lock(void *m)
{
    if (a11_classify_ra((unsigned long)__builtin_return_address(0)))
        return a11_pthread_mutex_lock(m);
    return ((int (*)(void *))g_tr_mutex_lock)(m);
}

static int hyb_mutex_unlock(void *m)
{
    if (a11_classify_ra((unsigned long)__builtin_return_address(0)))
        return a11_pthread_mutex_unlock(m);
    return ((int (*)(void *))g_tr_mutex_unlock)(m);
}

static int hyb_mutex_trylock(void *m)
{
    if (a11_classify_ra((unsigned long)__builtin_return_address(0)))
        return a11_pthread_mutex_trylock(m);
    return ((int (*)(void *))g_tr_mutex_trylock)(m);
}

static int hyb_mutex_init(void *m, const void *a)
{
    if (a11_classify_ra((unsigned long)__builtin_return_address(0)))
        return a11_pthread_mutex_init(m, a);
    return ((int (*)(void *, const void *))g_tr_mutex_init)(m, a);
}

static int hyb_mutex_destroy(void *m)
{
    if (a11_classify_ra((unsigned long)__builtin_return_address(0)))
        return a11_pthread_mutex_destroy(m);
    return ((int (*)(void *))g_tr_mutex_destroy)(m);
}

/* Relocate one of the first two instructions into a trampoline.  PC-relative
 * LDR immediates are rewritten to point at a copied literal; B/BL is refused.
 * Returns 0 if the instruction cannot be moved safely. */
static int a11_reloc_insn(unsigned ins, unsigned long orig,
                          unsigned long new_addr, unsigned *out,
                          unsigned long *pool, int pool_n)
{
    if ((ins & 0x0c000000) == 0x04000000 &&
        ((ins >> 16) & 0xf) == 15) {          /* LDR/STR rd,[pc,...] */
        unsigned imm = ins & 0xfff;
        int add = (ins >> 23) & 1;
        unsigned long lit = orig + 8 + (add ? imm : -(long)imm);
        unsigned long val;
        unsigned long lit_new;
        long d;
        unsigned ni;
        val = *(volatile unsigned long *)lit;
        lit_new = (unsigned long)&pool[pool_n];
        pool[pool_n] = val;
        d = (long)lit_new - (long)(new_addr + 8);
        if (d >= 0) {
            ni = (ins | 0x00800000) & ~0xfffU;
            ni |= ((unsigned)d & 0xfffU);
        } else {
            ni = ins & ~0x00800000U & ~0xfffU;
            ni |= ((unsigned)(-d) & 0xfffU);
        }
        *out = ni;
        return 1;
    }
    if ((ins & 0x0e000000) == 0x0a000000)      /* B / BL */
        return 0;
    *out = ins;
    return 1;
}

static void *a11_patch_qnx_entry(const char *name, void *target)
{
    unsigned long entry = (unsigned long)a11_qnx_real(name);
    unsigned long page;
    unsigned *ins;
    unsigned char *tr;
    unsigned *tp;
    unsigned long *pool;
    unsigned i0, i1;
    int pool_n = 0;
    char b[192];
    int n;
    if (!entry || (entry & 1)) {
        n = snprintf(b, sizeof(b), "QNXHOOK skip %s entry=%lx\n", name,
                     entry);
        if (n > 0)
            write(2, b, (size_t)n);
        return 0;
    }
    ins = (unsigned *)entry;
    tr = (unsigned char *)mmap(0, 0x1000,
                               PROT_READ | PROT_WRITE | PROT_EXEC,
                               MAP_ANON | MAP_PRIVATE, -1, 0);
    if (tr == MAP_FAILED) {
        SAY("QNXHOOK mmap failed\n");
        return 0;
    }
    tp = (unsigned *)tr;
    pool = (unsigned long *)(tr + 16);
    if (!a11_reloc_insn(ins[0], entry, (unsigned long)(tr + 0), &i0,
                        pool, pool_n++)) {
        n = snprintf(b, sizeof(b), "QNXHOOK unreloc %s %08x\n", name,
                     ins[0]);
        if (n > 0)
            write(2, b, (size_t)n);
        return 0;
    }
    if (!a11_reloc_insn(ins[1], entry + 4, (unsigned long)(tr + 4), &i1,
                        pool, pool_n++)) {
        n = snprintf(b, sizeof(b), "QNXHOOK unreloc %s %08x\n", name,
                     ins[1]);
        if (n > 0)
            write(2, b, (size_t)n);
        return 0;
    }
    tp[0] = i0;
    tp[1] = i1;
    tp[2] = 0xE51FF004;               /* ldr pc, [pc, #-4] */
    tp[3] = (unsigned)(entry + 8);
    __builtin___clear_cache((char *)tr, (char *)tr + 32);
    page = entry & ~0xfffUL;
    if (mprotect((void *)page, 0x1000,
                 PROT_READ | PROT_WRITE | PROT_EXEC) != 0) {
        SAY("QNXHOOK mprotect failed\n");
        return 0;
    }
    ins[0] = 0xE51FF004;
    ins[1] = (unsigned)(unsigned long)target;
    __builtin___clear_cache((char *)entry, (char *)entry + 8);
    mprotect((void *)page, 0x1000, PROT_READ | PROT_EXEC);
    n = snprintf(b, sizeof(b),
                 "QNXHOOK %s entry=%lx tramp=%p i0=%08x i1=%08x\n",
                 name, entry, (void *)tr, i0, i1);
    if (n > 0)
        write(2, b, (size_t)n);
    return tr;
}

extern int a11_open(const char *path, int flags, int mode);
extern int a11_open64(const char *path, int flags, int mode);
extern long a11_read(int fd, void *buf, unsigned long n);
extern int a11_close(int fd);

static void *g_tr_open, *g_tr_open64, *g_tr_read, *g_tr_close;

static unsigned char g_rand_fdmap[65536];

static void a11_rand_add(int fd)
{
    if (fd >= 0 && fd < (int)sizeof(g_rand_fdmap))
        g_rand_fdmap[fd] = 1;
}

static int a11_rand_has(int fd)
{
    return fd >= 0 && fd < (int)sizeof(g_rand_fdmap) && g_rand_fdmap[fd];
}

static void a11_rand_del(int fd)
{
    if (fd >= 0 && fd < (int)sizeof(g_rand_fdmap))
        g_rand_fdmap[fd] = 0;
}

extern long a11_getrandom(void *buf, unsigned long len, unsigned flags);

static long hyb_read(int fd, void *buf, unsigned long n)
{
    long r;
    if (a11_rand_has(fd)) {
        char b[128];
        int k;
        r = a11_getrandom(buf, n, 0);
        k = snprintf(b, sizeof(b), "READRAND fd=%d n=%lu -> %ld\n",
                     fd, n, r);
        if (k > 0)
            write(2, b, (size_t)k);
        if (r == (long)n)
            return r;
        return ((long (*)(int, void *, unsigned long))g_tr_read)(fd, buf, n);
    }
    r = ((long (*)(int, void *, unsigned long))g_tr_read)(fd, buf, n);
    if (r < 0) {
        char b[128];
        int k = snprintf(b, sizeof(b), "QNXREADFAIL fd=%d n=%lu r=%ld\n",
                         fd, n, r);
        if (k > 0)
            write(2, b, (size_t)k);
    }
    return r;
}

static int hyb_close(int fd)
{
    if (a11_rand_has(fd)) {
        char b[96];
        int k = snprintf(b, sizeof(b), "CLOSERAND fd=%d\n", fd);
        if (k > 0)
            write(2, b, (size_t)k);
        a11_rand_del(fd);
    }
    return ((int (*)(int))g_tr_close)(fd);
}

/* Only the random devices need redirection; all other opens go straight to
 * QNX.  This avoids dladdr classification in the hot I/O path (which made
 * ART startup crawl). */
static int a11_str_eq(const char *a, const char *b)
{
    while (*a && *a == *b) {
        a++;
        b++;
    }
    return *a == *b;
}

static int a11_is_random_path(const char *path)
{
    if (!path)
        return 0;
    return a11_str_eq(path, "/dev/urandom") ||
           a11_str_eq(path, "/dev/random");
}

static void a11_log_open(const char *which, const char *path, int flags)
{
    static int n;
    char b[128];
    int k;
    if (n >= 30)
        return;
    n++;
    k = snprintf(b, sizeof(b), "%s path=%p flags=%x\n", which,
                 (const void *)path, (unsigned)flags);
    if (k > 0)
        write(2, b, (size_t)k);
}

static __thread int g_rand_open_guard;
extern long a11_getrandom(void *buf, unsigned long len, unsigned flags);

/* BoringSSL opens /dev/urandom per sample and may leak/close descriptors in
 * ways that exhaust the process fd table.  Return a real /dev/random fd
 * duplicated into a dedicated high range (900..999); reads on those fds are
 * answered with full-length real entropy by hyb_read. */
#define A11_RAND_FD_BASE 900
#define A11_RAND_FD_TOP  1000

int a11_qnx_open_raw(const char *path, int flags, int mode)
{
    if (!g_tr_open)
        return -1;
    return ((int (*)(const char *, int, int))g_tr_open)(path, flags, mode);
}

int a11_rand_fd_owned(int fd)
{
    return a11_rand_has(fd);
}

void a11_rand_fd_forget(int fd)
{
    a11_rand_del(fd);
}

/* Return a real /dev/random fd and remember it, so reads on it can be
 * answered with full-length entropy and closes can clear the record. */
int a11_open_random_fd(int flags, int mode)
{
    int fd = a11_qnx_open_raw("/dev/random", flags, mode);
    if (fd < 0)
        return -1;
    a11_rand_add(fd);
    {
        char b[96];
        int k = snprintf(b, sizeof(b), "OPENRAND fd=%d\n", fd);
        if (k > 0)
            write(2, b, (size_t)k);
    }
    return fd;
}

static int hyb_open(const char *path, int flags, int mode)
{
    a11_log_open("HYBOPEN", path, flags);
    if (a11_is_random_path(path)) {
        int r;
        if (g_rand_open_guard)
            return ((int (*)(const char *, int, int))g_tr_open)(
                path, flags, mode);
        g_rand_open_guard = 1;
        r = a11_open_random_fd(flags, mode);
        g_rand_open_guard = 0;
        return r;
    }
    return ((int (*)(const char *, int, int))g_tr_open)(path, flags, mode);
}

static int hyb_open64(const char *path, int flags, int mode)
{
    a11_log_open("HYBOPEN64", path, flags);
    if (a11_is_random_path(path)) {
        int r;
        if (g_rand_open_guard)
            return ((int (*)(const char *, int, int))g_tr_open64)(
                path, flags, mode);
        g_rand_open_guard = 1;
        r = a11_open_random_fd(flags, mode);
        g_rand_open_guard = 0;
        return r;
    }
    return ((int (*)(const char *, int, int))g_tr_open64)(path, flags, mode);
}

static void install_qnx_io_hooks(void)
{
    g_tr_open = a11_patch_qnx_entry("open", (void *)hyb_open);
    g_tr_open64 = a11_patch_qnx_entry("open64", (void *)hyb_open64);
    g_tr_read = a11_patch_qnx_entry("read", (void *)hyb_read);
    g_tr_close = a11_patch_qnx_entry("close", (void *)hyb_close);
}

/* ---- JNI method probe --------------------------------------------------
 * artQuickGenericJniTrampoline is Thumb-2 and receives args[0] = ArtMethod*.
 * For each first-seen method, print its name via ArtMethod::PrettyMethod so
 * a null JNI implementation can be identified.  Enabled by A11_JNIPROBE. */
static void *g_generic_jni_orig;
static void *(*g_pretty_method)(void *, void *, int);

#define A11_JNI_SEEN 1024
static void *g_jni_seen[A11_JNI_SEEN];
static char *g_jni_names[A11_JNI_SEEN];
static unsigned char g_jni_interest[A11_JNI_SEEN];
static volatile int g_jni_seen_n;
static volatile int g_jni_verbose;

static int a11_note_jni_method(void *method)
{
    int i, n;
    char b[320];
    int k;
    unsigned char sbuf[24] __attribute__((aligned(8)));
    unsigned cap;
    const char *name;
    n = g_jni_seen_n;
    for (i = 0; i < n && i < A11_JNI_SEEN; i++) {
        if (g_jni_seen[i] == method)
            return i;
    }
    if (n >= A11_JNI_SEEN)
        return -1;
    i = n;
    g_jni_seen[i] = method;
    g_jni_interest[i] = 0;
    g_jni_seen_n = n + 1;
    if (!g_pretty_method) {
        k = snprintf(b, sizeof(b), "JNIMETHOD %p (no PrettyMethod)\n",
                     method);
        if (k > 0)
            write(2, b, (size_t)k);
        return i;
    }
    memset(sbuf, 0, sizeof(sbuf));
    ((void (*)(void *, void *, int))g_pretty_method)(sbuf, method, 1);
    if (sbuf[0] & 1u) {              /* libc++ long: cap|1, size, data */
        name = *(const char **)(sbuf + 8);
        cap = *(unsigned *)(sbuf + 4);
    } else {                         /* short: size<<1, data at +1 */
        name = (const char *)(sbuf + 1);
        cap = sbuf[0] >> 1;
    }
    if (!name || cap == 0) {
        k = snprintf(b, sizeof(b),
                     "JNIMETHOD %p raw=%08x %08x %08x\n", method,
                     ((unsigned *)sbuf)[0], ((unsigned *)sbuf)[1],
                     ((unsigned *)sbuf)[2]);
        if (k > 0)
            write(2, b, (size_t)k);
        return i;
    }
    if (cap > 200)
        cap = 200;
    if (strstr(name, "VectorDrawable") ||
        strstr(name, "VirtualRefBasePtr") ||
        strstr(name, "Bitmap") || strstr(name, "Canvas"))
        g_jni_interest[i] = 1;
    if (strstr(name, "VectorDrawable"))
        g_jni_verbose = 1;
    {
        char *copy = (char *)malloc(cap + 1);
        if (copy) {
            memcpy(copy, name, cap);
            copy[cap] = 0;
            g_jni_names[i] = copy;
        }
    }
    k = snprintf(b, sizeof(b), "JNIMETHOD %.*s [%p]\n", (int)cap, name,
                 method);
    if (k > 0)
        write(2, b, (size_t)k);
    return i;
}

/* Return a 64-bit integer so r0:r1 (both integer and softfp float/double JNI
 * return registers) survive the wrapper.  Everything else happens before the
 * call, so the compiler has no reason to touch the result registers after. */
static void *g_jni_create_group_fn;
static void *g_jni_create_tree_fn;
static void *g_jni_decstrong_fn;

static unsigned long long jni_wrap_create_group(void *env, void *cls)
{
    unsigned long long r =
        ((unsigned long long (*)(void *, void *))g_jni_create_group_fn)(
            env, cls);
    char b[128];
    int k = snprintf(b, sizeof(b), "VDGROUP ret=%08x%08x\n",
                     (unsigned)(r >> 32), (unsigned)r);
    if (k > 0)
        write(2, b, (size_t)k);
    return r;
}

static unsigned long long jni_wrap_create_tree(void *env, void *cls,
                                               unsigned lo, unsigned hi)
{
    unsigned long long r =
        ((unsigned long long (*)(void *, void *, unsigned, unsigned))
         g_jni_create_tree_fn)(env, cls, lo, hi);
    char b[160];
    int k = snprintf(b, sizeof(b),
                     "VDTREE arg=%08x%08x ret=%08x%08x\n", hi, lo,
                     (unsigned)(r >> 32), (unsigned)r);
    if (k > 0)
        write(2, b, (size_t)k);
    return r;
}

static void jni_wrap_decstrong(void *env, void *cls, unsigned lo,
                               unsigned hi)
{
    char b[128];
    int k = snprintf(b, sizeof(b), "VDDEC skip arg=%08x%08x\n", hi, lo);
    (void)env;
    (void)cls;
    if (k > 0)
        write(2, b, (size_t)k);
    /* The hwui VectorDrawable objects created through this shim do not match
     * the VirtualRefBase layout in the paired libandroid_runtime: its
     * decStrong virtual dispatch lands on a null vtable slot and faults at
     * pc=0.  Leaking one small drawable object per release is preferable to
     * killing the app; revisit when the matching hwui/runtime pair is used. */
}

static void *g_readstrong_fn;

static void *jni_wrap_readstrong(void *env, void *method,
                                 unsigned long long ptr)
{
    void *obj = ((void *(*)(void *, void *, unsigned long long))
                 g_readstrong_fn)(env, method, ptr);
    char b[128];
    int k = snprintf(b, sizeof(b), "READSTRONG ptr=%llx obj=%p\n",
                     ptr, obj);
    if (k > 0)
        write(2, b, (size_t)k);
    return obj;
}

static unsigned long long hyb_generic_jni(void *thread, void *args, void *sp)
{
    void *method = args ? *(void **)args : 0;
    int idx = -1;
    const char *nm = 0;
    int watch = 0;
    unsigned long long r;
    if (method)
        idx = a11_note_jni_method(method);
    if (idx >= 0)
        nm = g_jni_names[idx];
    if (g_jni_verbose && nm &&
        (strstr(nm, "VectorDrawable") || strstr(nm, "VirtualRefBasePtr"))) {
        char b[288];
        int k;
        watch = 1;
        k = snprintf(b, sizeof(b),
                     "JNIARG %s a1=%08x a2=%08x a3=%08x\n", nm,
                     ((unsigned *)args)[1], ((unsigned *)args)[2],
                     ((unsigned *)args)[3]);
        if (k > 0)
            write(2, b, (size_t)k);
    }
    if (g_jni_verbose && nm && !watch) {
        char b[288];
        int k = snprintf(b, sizeof(b), "JNICALL %s [%p]\n", nm, method);
        if (k > 0)
            write(2, b, (size_t)k);
    }
    r = ((unsigned long long (*)(void *, void *, void *))
         g_generic_jni_orig)(thread, args, sp);
    if (nm) {
        if (strstr(nm, "VectorDrawable.nCreateGroup") ||
            strstr(nm, "VectorDrawable.nCreateTree(") ||
            strstr(nm, "VirtualRefBasePtr.nDecStrong")) {
            char b[192];
            int k = snprintf(b, sizeof(b), "VDHOOK %s fn=%08x\n", nm,
                             (unsigned)r);
            if (k > 0)
                write(2, b, (size_t)k);
        }
        if ((unsigned long)r == 0) {
            if (strstr(nm, "VirtualRefBasePtr.nDecStrong") ||
                strstr(nm, "VectorDrawable.nCreateGroup") ||
                strstr(nm, "VectorDrawable.nCreateTree("))
                write(2, "VDHOOK unresolved; returning 0\n", 31);
            return 0;
        }
        if (strstr(nm, "VectorDrawable.nCreateGroup")) {
            g_jni_create_group_fn = (void *)(unsigned long)r;
            return (unsigned long long)(unsigned long)
                &jni_wrap_create_group;
        }
        if (strstr(nm, "VectorDrawable.nCreateTree(")) {
            g_jni_create_tree_fn = (void *)(unsigned long)r;
            return (unsigned long long)(unsigned long)
                &jni_wrap_create_tree;
        }
        if (strstr(nm, "VirtualRefBasePtr.nDecStrong")) {
            g_jni_decstrong_fn = (void *)(unsigned long)r;
            return (unsigned long long)(unsigned long)
                &jni_wrap_decstrong;
        }
        if (strstr(nm, "nativeReadStrongBinder") &&
            getenv("A11_READSTRONG_WRAP")) {
            g_readstrong_fn = (void *)(unsigned long)r;
            return (unsigned long long)(unsigned long)
                &jni_wrap_readstrong;
        }
    }
    if (watch) {
        char b[288];
        int k = snprintf(b, sizeof(b), "JNIFN %s = %08x%08x\n", nm,
                         (unsigned)(r >> 32), (unsigned)r);
        if (k > 0)
            write(2, b, (size_t)k);
    }
    return r;
}

/* Patch a Thumb-2 function entry with a jump to a Thumb C function.  The
 * first 8 bytes are copied to a trampoline (the target prologue here is
 * push/sub/mov, no PC-relative instructions) followed by a jump to entry+8. */
static void *a11_patch_thumb_entry(unsigned long entry, void *target)
{
    unsigned char *tr;
    unsigned long page;
    unsigned word;
    if (!entry || (entry & 1) || (entry & 3))
        return 0;
    tr = (unsigned char *)mmap(0, 0x1000,
                               PROT_READ | PROT_WRITE | PROT_EXEC,
                               MAP_ANON | MAP_PRIVATE, -1, 0);
    if (tr == MAP_FAILED)
        return 0;
    memcpy(tr, (const void *)entry, 8);
    tr[8] = 0xdf; tr[9] = 0xf8; tr[10] = 0x00; tr[11] = 0xf0;
    word = (unsigned)(entry + 8) | 1u;
    memcpy(tr + 12, &word, 4);
    __builtin___clear_cache((char *)tr, (char *)tr + 16);
    page = entry & ~0xfffUL;
    if (mprotect((void *)page, 0x1000,
                 PROT_READ | PROT_WRITE | PROT_EXEC) != 0)
        return 0;
    ((unsigned char *)entry)[0] = 0xdf;
    ((unsigned char *)entry)[1] = 0xf8;
    ((unsigned char *)entry)[2] = 0x00;
    ((unsigned char *)entry)[3] = 0xf0;
    word = (unsigned)(unsigned long)target;   /* Thumb bit set by C */
    memcpy((void *)(entry + 4), &word, 4);
    __builtin___clear_cache((char *)entry, (char *)entry + 8);
    mprotect((void *)page, 0x1000, PROT_READ | PROT_EXEC);
    return tr;
}

static void install_generic_jni_probe(void)
{
    void *h = g_art_handle;
    void *gen, *pretty;
    unsigned long entry;
    void *tr;
    char b[160];
    int k;
    if (!getenv("A11_JNIPROBE"))
        return;
    if (!h)
        h = dlopen("libart.so", RTLD_NOW);
    if (!h)
        return;
    gen = dlsym(h, "artQuickGenericJniTrampoline");
    pretty = dlsym(h, "_ZN3art9ArtMethod12PrettyMethodEPS0_b");
    if (!gen) {
        SAY("JNIPROBE: no trampoline symbol\n");
        return;
    }
    g_pretty_method = (void *(*)(void *, void *, int))pretty;
    entry = (unsigned long)gen & ~1UL;
    tr = a11_patch_thumb_entry(entry, (void *)hyb_generic_jni);
    if (!tr) {
        SAY("JNIPROBE: patch failed\n");
        return;
    }
    g_generic_jni_orig = (void *)((unsigned long)tr | 1UL);
    k = snprintf(b, sizeof(b),
                 "JNIPROBE: entry=%lx tramp=%p pretty=%p\n",
                 entry, tr, pretty);
    if (k > 0)
        write(2, b, (size_t)k);
}

static void install_qnx_mutex_hooks(void)
{
    g_tr_mutex_lock = a11_patch_qnx_entry("pthread_mutex_lock",
                                          (void *)hyb_mutex_lock);
    g_tr_mutex_unlock = a11_patch_qnx_entry("pthread_mutex_unlock",
                                            (void *)hyb_mutex_unlock);
    g_tr_mutex_trylock = a11_patch_qnx_entry("pthread_mutex_trylock",
                                             (void *)hyb_mutex_trylock);
    g_tr_mutex_init = a11_patch_qnx_entry("pthread_mutex_init",
                                          (void *)hyb_mutex_init);
    g_tr_mutex_destroy = a11_patch_qnx_entry("pthread_mutex_destroy",
                                             (void *)hyb_mutex_destroy);
    g_tr_once = a11_patch_qnx_entry("pthread_once", (void *)hyb_once);
    g_tr_pthread_create = a11_patch_qnx_entry("pthread_create",
                                              (void *)hyb_pthread_create);
    if (g_tr_pthread_create)
        a11_set_raw_pthread_create(g_tr_pthread_create);
}

static void *stackdump_watch(void *a)
{
    int rc;
    char b[128];
    (void)a;
    snprintf(b, sizeof(b), "STACKDUMP armed thr=%p\n",
             (void *)g_main_pthread);
    write(2, b, strlen(b));
    sleep(40);
    SAY("STACKDUMP sending SIGALRM to main thread\n");
    rc = pthread_kill(g_main_pthread, SIGALRM);
    snprintf(b, sizeof(b), "STACKDUMP ALRM rc=%d\n", rc);
    write(2, b, strlen(b));
    sleep(3);
    SAY("STACKDUMP sending SIGABRT to main thread\n");
    rc = pthread_kill(g_main_pthread, SIGABRT);
    snprintf(b, sizeof(b), "STACKDUMP ABRT rc=%d\n", rc);
    write(2, b, strlen(b));
    return 0;
}

static int a11_main_body(int argc, char **argv);

int main(int argc, char **argv)
{
    return a11_main_body(argc, argv);
}

static int a11_main_body(int argc, char **argv)
{
    g_main_pthread = pthread_self();
    g_interpose_ready = 1;
    if (argc >= 5 && strcmp(argv[1], "alrm") == 0) {
        void *h = dlopen("libc.so.3", RTLD_NOW | RTLD_GLOBAL);
        int (*sk)(unsigned, int, int, int, int, int) = h
            ? (int (*)(unsigned, int, int, int, int, int))
                dlsym(h, "SignalKill") : 0;
        if (!sk) {
            SAY("ALRM no SignalKill\n");
            return 2;
        }
        return sk(0, atoi(argv[2]), atoi(argv[3]), atoi(argv[4]), 0, 0);
    }
    install_qnx_mutex_hooks();
    install_qnx_io_hooks();
    if (getenv("A11_SLOTSCAN")) {
        unsigned st;
        if (a11_pthread_create(&st, 0, ws1_slot_scan_thread, 0) != 0)
            SAY("SLOTSCAN: thread failed\n");
        else
            SAY("SLOTSCAN: started\n");
    }
    /* Keep the A11 runtime in its own process group.  The compat shim only
     * permits kill()/killpg() inside A11_GUARD_PGID; pid <= 0 is denied. */
    if (setpgid(0, 0) != 0 && getpgrp() != getpid()) {
        SAY("A11GUARD: setpgid failed\n");
        return 1;
    }
    {
        char gb[32];
        int gn = snprintf(gb, sizeof(gb), "%d", (int)getpgrp());
        if (gn > 0)
            setenv("A11_GUARD_PGID", gb, 1);
        SAY("A11GUARD: pgid isolated\n");
    }
    const char *lib = argc > 2 ? argv[2] : A11_HOME_PATH("libart.so");
    raise_process_limits();
    setup_zygote_socket();
    const char *mode = argc > 1 ? argv[1] : "getdef";

    if (strcmp(mode, "tlimit") == 0) {
        struct rlimit rl;
        char b[192];
        int r, i, rc, n;
        for (r = 0; r <= 12; r++) {
            memset(&rl, 0, sizeof(rl));
            if (getrlimit(r, &rl) == 0) {
                n = snprintf(b, sizeof(b), "TLIMIT r=%d cur=%lu max=%lu\n",
                             r, (unsigned long)rl.rlim_cur,
                             (unsigned long)rl.rlim_max);
                if (n > 0)
                    write(2, b, (size_t)n);
            } else {
                n = snprintf(b, sizeof(b), "TLIMIT r=%d getrlimit failed\n", r);
                if (n > 0)
                    write(2, b, (size_t)n);
            }
        }
        for (i = 0; i < 400; i++) {
            unsigned t = 0;
            rc = a11_pthread_create(&t, 0, tlimit_idle, 0);
            if (rc != 0) {
                n = snprintf(b, sizeof(b), "TLIMIT fail i=%d rc=%d\n", i, rc);
                if (n > 0)
                    write(2, b, (size_t)n);
                break;
            }
        }
        n = snprintf(b, sizeof(b), "TLIMIT created=%d\n", i);
        if (n > 0)
            write(2, b, (size_t)n);
        sleep(5);
        return 0;
    }

    if (strcmp(mode, "socktest") == 0) {
        void *hs = dlopen("libsocket.so.3", RTLD_NOW);
        int (*sp)(int, int, int, int *) =
            hs ? (int (*)(int, int, int, int *))dlsym(hs, "socketpair") : 0;
        int sv[2];
        int r5 = sp ? sp(1, 5, 0, sv) : -99;
        int r1 = sp ? sp(1, 1, 0, sv) : -99;
        char b[128];
        int n = snprintf(b, sizeof(b), "SOCKTEST sp=%p seqpacket=%d stream=%d\n",
                         (void *)sp, r5, r1);
        if (n > 0)
            write(2, b, (size_t)n);
        return 0;
    }

    if (strcmp(mode, "slots") == 0) {
        report_missing_slots();
        done(0);
    }
    if (strcmp(mode, "dltest") == 0) {
        void *h0 = dlopen(NULL, RTLD_NOW);
        void *p1 = dlsym((void *)0, "SetSpecialSignalHandlerFn");
        void *p2 = h0 ? dlsym(h0, "SetSpecialSignalHandlerFn") : 0;
        void *p3 = dlsym((void *)-2, "SetSpecialSignalHandlerFn");
        say_num("DL p1 -> ", p1 != 0);
        say_num("DL p2 -> ", p2 != 0);
        say_num("DL p3 -> ", p3 != 0);
        done(0);
    }
    if (strcmp(mode, "tlsrw") == 0) {
        static unsigned int blk[32];
        unsigned rv = 0;
        void *p;
        memset(blk, 0, sizeof(blk));
        blk[0] = (unsigned)(unsigned long)blk;
        __asm__ __volatile__("mcr p15, 0, %0, c13, c0, 2" :: "r"(blk));
        __asm__ __volatile__("mrc p15, 0, %0, c13, c0, 2" : "=r"(rv));
        say_num("TLSRW readback -> ", rv == (unsigned)(unsigned long)blk);
        sleep(1);
        __asm__ __volatile__("mrc p15, 0, %0, c13, c0, 2" : "=r"(rv));
        say_num("TLSRW after sleep -> ", rv == (unsigned)(unsigned long)blk);
        {
            void *hl = dlopen("libc.so.3", RTLD_NOW);
            void *(*qtls)(void) = hl ? (void *(*)(void))dlsym(hl, "__tls") : 0;
            unsigned (*pself)(void) = hl ? (unsigned (*)(void))dlsym(hl, "pthread_self") : 0;
            unsigned tro = 0, trw = 0;
            __asm__ __volatile__("mrc p15, 0, %0, c13, c0, 3" : "=r"(tro));
            __asm__ __volatile__("mrc p15, 0, %0, c13, c0, 2" : "=r"(trw));
            say_num("TLSRW __tls==blk -> ", qtls && qtls() == (void *)blk);
            say_num("TLSRW pself -> ", pself ? (int)pself() : -1);
            say_num("TLSRW tpidruro -> ", (int)tro);
            say_num("TLSRW tpidruro==tls -> ", qtls && (void *)tro == qtls());
            say_num("TLSRW tpidruro+1c -> ", tro ? *(int *)(tro + 0x1c) : -1);
            say_num("TLSRW tpidrurw -> ", (int)trw);
            {
                int mr = mprotect((void *)0, 0x1000, PROT_NONE);
                say_num("TLSRW mprotect0 -> ", mr);
            }
        }
        p = malloc(64);
        say_num("TLSRW malloc -> ", p != 0);
        free(p);
        say_num("TLSRW getpid -> ", (int)getpid());
        done(0);
    }
    if (strcmp(mode, "nh") == 0) {
        void *hc = dlopen("libc++.so", RTLD_NOW);
        unsigned *ph = hc ? (unsigned *)dlsym(hc, "__cxa_new_handler") : 0;
        void *(*gnh)(void) = hc ? (void *(*)(void))dlsym(hc, "_ZSt15get_new_handlerv") : 0;
        void *gv = 0;
        char b[192];
        int n;
        Dl_info di;
        if (gnh)
            gv = gnh();
        n = snprintf(b, sizeof(b),
                     "NH hc=%p global=%p val=%x gnh=%p gnh_ret=%p\n",
                     hc, (void *)ph, ph ? *ph : 0, (void *)gnh, gv);
        if (n > 0)
            write(2, b, (size_t)n);
        if (gnh && dladdr((void *)gnh, &di) && di.dli_fname) {
            n = snprintf(b, sizeof(b), "NH gnh mod=%s off=%lx\n",
                         di.dli_fname,
                         (unsigned long)gnh - (unsigned long)di.dli_fbase);
            if (n > 0)
                write(2, b, (size_t)n);
        }
        if (ph && dladdr((void *)ph, &di) && di.dli_fname) {
            n = snprintf(b, sizeof(b), "NH global mod=%s off=%lx\n",
                         di.dli_fname,
                         (unsigned long)ph - (unsigned long)di.dli_fbase);
            if (n > 0)
                write(2, b, (size_t)n);
        }
        done(0);
    }
    if (strcmp(mode, "pmdiag") == 0) {
        void *hl = dlopen("libc.so.3", RTLD_NOW);
        const char *names[4] = {"posix_memalign", "memalign", "aligned_alloc", "malloc"};
        int i;
        for (i = 0; i < 4; i++) {
            void *p = hl ? dlsym(hl, names[i]) : 0;
            Dl_info di;
            SAY("PMDIAG ");
            write(1, names[i], strlen(names[i]));
            if (p && dladdr(p, &di) && di.dli_fname) {
                say_num(" mod_off=", (int)((unsigned long)p - (unsigned long)di.dli_fbase));
                SAY(" mod=");
                write(1, di.dli_fname, strlen(di.dli_fname));
                SAY("\n");
            } else {
                say_num(" missing=", p == 0);
            }
        }
        {
            void *p = hl ? dlsym(hl, "memalign") : 0;
            int (*mf)(size_t, size_t) = (int (*)(size_t, size_t))p;
            if (mf) {
                void *r = (void *)mf(16, 3520);
                say_num("memalign(16,3520) -> ", r != 0);
            }
        }
        done(0);
    }
    if (strcmp(mode, "teststat") == 0) {
        void *hc = dlopen("liba11compat.so", RTLD_NOW | RTLD_GLOBAL);
        int (*st)(const char *, void *) =
            hc ? (int (*)(const char *, void *))dlsym(hc, "a11_stat") : 0;
        unsigned char b[104];
        int r;
        memset(b, 0, sizeof(b));
        r = st ? st(A11_HOME_PATH("root"), b) : -2;
        say_num("STAT rc -> ", r);
        say_num("STAT mode -> ", (int)(*(unsigned int *)(b + 16)));
        done(0);
    }
    if (strcmp(mode, "dl") == 0) {
        const char *path = argc > 2 ? argv[2] : "libartpalette-system.so";
        void *h = dlopen(path, 0x1002);
        if (!h) {
            const char *e = dlerror();
            SAY("DL FAIL: ");
            if (e)
                write(1, e, strlen(e));
            SAY("\n");
            done(1);
        }
        SAY("DL OK\n");
        done(0);
    }

    SAY("ART-PROBE: start\n");
    dump_maps();
    void *h = dlopen(lib, RTLD_NOW | RTLD_GLOBAL);
    g_art_handle = h;
    set_art_self_key(h);
    if (!h) {
        const char *e = dlerror();
        SAY("ART-PROBE: dlopen failed: ");
        if (e)
            write(1, e, strlen(e));
        SAY("\n");
        done(1);
    }
    SAY("ART-PROBE: libart loaded\n");

    GetDefFn getdef = (GetDefFn)dlsym(h, "JNI_GetDefaultJavaVMInitArgs");
    CreateFn create = (CreateFn)dlsym(h, "JNI_CreateJavaVM");
    if (!getdef || !create) {
        SAY("ART-PROBE: missing JNI symbols\n");
        done(2);
    }
    SAY("ART-PROBE: JNI symbols resolved\n");

    JavaVMInitArgs args;
    memset(&args, 0, sizeof(args));
    args.version = JNI_VERSION_1_6;
    args.nOptions = 0;
    args.options = 0;
    args.ignoreUnrecognized = 1;

    int rc = getdef(&args);
    say_num("ART-PROBE: GetDefaultJavaVMInitArgs -> ", rc);
    if (rc != JNI_OK && strcmp(mode, "create") != 0 &&
        strcmp(mode, "creates") != 0 &&
        strcmp(mode, "zygote") != 0 &&
        strcmp(mode, "systemserver") != 0 &&
        strcmp(mode, "player") != 0 &&
        strcmp(mode, "zygsteps") != 0 &&
        strcmp(mode, "tlimitjni") != 0 &&
        strcmp(mode, "ldtest") != 0)
        done(3);

    if (strcmp(mode, "create") == 0 || strcmp(mode, "creates") == 0 ||
        strcmp(mode, "zygote") == 0 ||
        strcmp(mode, "systemserver") == 0 ||
        strcmp(mode, "player") == 0 ||
        strcmp(mode, "zygsteps") == 0 ||
        strcmp(mode, "tlimitjni") == 0 ||
        strcmp(mode, "ldtest") == 0) {
        JavaVM *vm = 0;
        void *env = 0;
        JavaVMOption opts[8];
        char optbuf[2048], imgbuf[512];
        char extra1[256], extra2[256], extra3[256];
        char extra4[256], extra5[256], extra6[256];
        const char *bc = getenv("A11_BOOTCLASSPATH");
        const char *img = getenv("A11_IMAGE");
        const char *extra = getenv("A11_EXTRA");
        memset(opts, 0, sizeof(opts));
        args.nOptions = 0;
        if (bc && *bc) {
            snprintf(optbuf, sizeof(optbuf), "-Xbootclasspath:%s", bc);
            opts[args.nOptions].optionString = optbuf;
            args.nOptions++;
        }
        if (img && *img) {
            snprintf(imgbuf, sizeof(imgbuf), "-Ximage:%s", img);
            opts[args.nOptions].optionString = imgbuf;
            args.nOptions++;
        }
        if (extra && *extra) {
            char *dst[6];
            int k;
            dst[0] = extra1; dst[1] = extra2; dst[2] = extra3;
            dst[3] = extra4; dst[4] = extra5; dst[5] = extra6;
            for (k = 0; k < 6; k++) {
                char *semi = strchr(extra, ';');
                size_t len = semi ? (size_t)(semi - extra) : strlen(extra);
                if (len > 255) len = 255;
                memcpy(dst[k], extra, len);
                dst[k][len] = 0;
                if (len) {
                    opts[args.nOptions].optionString = dst[k];
                    args.nOptions++;
                }
                if (!semi)
                    break;
                extra = semi + 1;
            }
        }
        args.options = args.nOptions ? opts : 0;
        say_num("ART-PROBE: options -> ", args.nOptions);
        if (img && *img) {
            SAY("ART-PROBE: image -> ");
            write(1, img, strlen(img));
            SAY("\n");
        }
        load_maps();
        patch_unwind_exidx();
        patch_prefork_check(h);
        a11_install_tls();
        /* install_defineclass_lock(h); */
        install_setupclass_probe(h);
        install_artbase_zero_hooks();
        /* patch_art_tls(h); reverted: blind mrc scan hits literal pools */
        /* install_docall_hook(h, g_code_page); disabled */
        /* patch_skip_readbarrier(h); disabled */
        /* patch_nop_string_shift(h); disabled */
        /* Preload the JNI libraries ART will load during JNI_CreateJavaVM so
         * that their dependencies are present when the GOT interposer runs. */
        {
            static const char *pre[] = {
                "libicu_jni.so", "libjavacore.so", "libnativehelper.so",
                "libopenjdk.so",
            };
            int pi;
            for (pi = 0; pi < 4; pi++) {
                void *ph = dlopen(pre[pi], RTLD_NOW | RTLD_GLOBAL);
                if (ph) {
                    SAY("PRELOAD ok ");
                    write(1, pre[pi], strlen(pre[pi]));
                    SAY("\n");
                } else {
                    SAY("PRELOAD fail ");
                    write(1, pre[pi], strlen(pre[pi]));
                    SAY(": ");
                    {
                        const char *e = dlerror();
                        if (e)
                            write(1, e, strlen(e));
                    }
                    SAY("\n");
                }
            }
        }
        load_maps();
        clear_new_handler();
        /* install_new_hook(); -- diagnostic only */
        patch_skip_canary(h);
        patch_skip_jni_canary(h);
        /* install_findclass_log(h, 0); */
        interpose_pthreads();
        patch_ws1_slots();
        install_fault_handlers();
        patch_stackchk();
        patch_ws1_unimpl();
        patch_ws1_glue();
        install_ws1_resolve_hook();
    clear_ws1_stub_slots();
        patch_runtime_abort(h);
        patch_fault_manager(h);
        patch_sentinel_check(h);
        if (!getenv("A11_IMAGE"))
            patch_skip_init_from_image(h);
        else {
            patch_force_boot_image(h);
            patch_return_false(h,
                "_ZN3art11ClassLinker16InitWithoutImageENSt3__16vectorINS1_10unique_ptrIKNS_7DexFileENS1_14default_deleteIS5_EEEENS1_9allocatorIS8_EEEEPNS1_12basic_stringIcNS1_11char_traitsIcEENS9_IcEEEE",
                "NOIMGPATCH");
        }
        patch_skip_root_clinits(h);
        patch_noop_symbol(h,
            "_ZN3art7Runtime14RunRootClinitsEPNS_6ThreadE",
            "RCLINITPATCH");
        /* class-init bypasses disabled for now */
        patch_noop_symbol(h,
            "_ZN3art23ScopedThreadStateChange33ScopedThreadChangeDestructorCheckEv",
            "CHECKPATCH");
        patch_qnx_slots();
        if (getenv("A11_WATCH")) {
            unsigned mt = 0;
            a11_pthread_create(&mt, 0, img_monitor, 0);
        }
        {
            void *hcrypto = dlopen("libcrypto.so", RTLD_NOW);
            if (hcrypto)
                patch_return_true(hcrypto, "BORINGSSL_self_test", "FIPSPATCH");
            else
                SAY("FIPSPATCH: no libcrypto\n");
        }
        set_log_stderr();
        if (getenv("A11_SLOTWATCH") &&
            getenv("A11_SLOTWATCH")[0] == '2')
            patch_ws1_stub();
        {
            const char *rc = getenv("A11_RELRCHECK");
            if (rc && *rc) {
                char lib[128], sym[128];
                unsigned long off = 0;
                const char *c1 = strchr(rc, ':');
                const char *c2 = c1 ? strchr(c1 + 1, ':'): 0;
                int n1 = c1 ? (int)(c1 - rc) : 0;
                int n2 = (c1 && c2) ? (int)(c2 - c1 - 1) : 0;
                if (n1 > 0 && n1 < 127)
                    memcpy(lib, rc, (size_t)n1), lib[n1] = 0;
                if (n2 > 0 && n2 < 127)
                    memcpy(sym, c1 + 1, (size_t)n2), sym[n2] = 0;
                if (c2)
                    off = strtoul(c2 + 1, 0, 16);
                if (n1 > 0 && n2 > 0) {
                    void *h = dlopen(lib, RTLD_NOW | RTLD_GLOBAL);
                    void *fn = h ? dlsym(h, sym) : 0;
                    Dl_info di;
                    if (fn && dladdr(fn, &di) && di.dli_fbase) {
                        unsigned *word = (unsigned *)((char *)di.dli_fbase + off);
                        char b[192];
                        int n = snprintf(b, sizeof(b),
                                         "RELRCHECK %s base=%p off=%lx val=%08x\n",
                                         lib, di.dli_fbase, off, *word);
                        if (n > 0) write(2, b, (size_t)n);
                    } else {
                        SAY("RELRCHECK: no base\n");
                    }
                }
            }
        }
        dlopen_env_list("A11_DLOPEN");
        a11_interpose_loaded();
        if (getenv("A11_FINDCHECK")) {
            void *h0 = dlopen(0, RTLD_NOW);
            void *fe = h0 ? dlsym(h0,
                "_Z9FindEntryP10ZipArchiveNSt3__117basic_string_viewIcNS1_11char_traitsIcEEEEP8ZipEntry") : 0;
            Dl_info di;
            char fc[256];
            int fn = 0;
            if (fe && dladdr(fe, &di)) {
                fn = snprintf(fc, sizeof(fc), "FINDCHECK %s+%lx base=%lx\n",
                              di.dli_fname ? di.dli_fname : "?",
                              (unsigned long)((char *)fe - (char *)di.dli_fbase),
                              (unsigned long)di.dli_fbase);
            } else {
                fn = snprintf(fc, sizeof(fc), "FINDCHECK: unresolved %lx\n",
                              (unsigned long)fe);
            }
            if (fn > 0)
                write(2, fc, (size_t)fn);
        }
        if (getenv("A11_SYSCONFTEST")) {
            void *h0 = dlopen(0, RTLD_NOW);
            long (*sc)(int) = h0 ? (long (*)(int))dlsym(h0, "sysconf") : 0;
            int (*gp)(void) = h0 ? (int (*)(void))dlsym(h0, "getpagesize") : 0;
            long (*ac)(int) = (long (*)(int))dlsym(
                dlopen("liba11compat.so", RTLD_NOW), "a11_sysconf");
            int afd = open(A11_HOME_PATH("a11res.apk"), O_RDONLY);
            void *m1 = afd >= 0 ? mmap(0, 35053732, 1, 1, afd, 0x53d000) : 0;
            void *m2 = afd >= 0 ? mmap(0, 35146304, 1, 1, afd, 5403024) : 0;
            char yc[256];
            int yn = snprintf(yc, sizeof(yc),
                "SYSCONFTEST sc39=%ld sc40=%ld gp=%d a11_39=%ld a11_40=%ld mmap_aligned=%lx mmap_unaligned=%lx\n",
                sc ? sc(39) : -1, sc ? sc(40) : -1, gp ? gp() : -1,
                ac ? ac(39) : -1, ac ? ac(40) : -1,
                (unsigned long)m1, (unsigned long)m2);
            if (yn > 0)
                write(2, yc, (size_t)yn);
        }
        if (getenv("A11_LIBSYMS")) {
            static const char *lnames[] = {
                "abort", "raise", "__assert_fail", "__assert2",
                "__stack_chk_fail", "__fortify_fatal", "__cxa_throw",
                "__cxa_pure_virtual", "pthread_exit", "exit",
            };
            void *h0 = dlopen(0, RTLD_NOW);
            unsigned long lb = 0;
            int li;
            load_maps();
            for (li = 0; li < g_nmaps; li++) {
                if (strstr(g_maps[li].name, "ldqnx") ||
                    strstr(g_maps[li].name, "libc.so.3")) {
                    lb = g_maps[li].base;
                    break;
                }
            }
            for (li = 0; li < (int)(sizeof(lnames) / sizeof(lnames[0])); li++) {
                void *s = h0 ? dlsym(h0, lnames[li]) : 0;
                char sb[128];
                int sn = snprintf(sb, sizeof(sb), "LIBSYM %s = %lx off=%lx\n",
                                  lnames[li], (unsigned long)s,
                                  s && lb ? (unsigned long)s - lb : 0);
                if (sn > 0)
                    write(2, sb, (size_t)sn);
            }
        }
        if (getenv("A11_ZIPTEST")) {
            struct zsv { const char *p; unsigned n; };
            const char *zl = getenv("A11_ZIPLIB");
            void *hz = dlopen(zl ? zl : A11_HOME_PATH("libs/libziparchive.so"), RTLD_NOW);
            if (!hz) {
                const char *e = dlerror();
                SAY("ZIPTEST: dlopen failed: ");
                if (e)
                    write(2, e, strlen(e));
                SAY("\n");
            }
            int (*oa)(const char *, void **) =
                hz ? (int (*)(const char *, void **))dlsym(hz, "_Z11OpenArchivePKcPP10ZipArchive") : 0;
            int (*fe)(void *, struct zsv, void *) =
                hz ? (int (*)(void *, struct zsv, void *))dlsym(hz, "_Z9FindEntryP10ZipArchiveNSt3__117basic_string_viewIcNS1_11char_traitsIcEEEEP8ZipEntry") : 0;
            void *arch = 0;
            unsigned char ze[96];
            int rc = oa ? oa(A11_HOME_PATH("a11res.apk"), &arch) : -1;
            int fr = -1;
            char zc[320];
            int zn;
            zn = snprintf(zc, sizeof(zc),
                 "ZIPTEST0 hz=%lx oa=%lx fe=%lx\n",
                 (unsigned long)hz, (unsigned long)oa, (unsigned long)fe);
            if (zn > 0)
                write(2, zc, (size_t)zn);
            int zfd = open(A11_HOME_PATH("a11res.apk"), O_RDONLY);
            int zerr = 0;
            {
                int (*oaf)(int, const char *, void **, int) =
                    hz ? (int (*)(int, const char *, void **, int))dlsym(hz, "_Z13OpenArchiveFdiPKcPP10ZipArchiveb") : 0;
                int rc2 = (oaf && zfd >= 0) ? oaf(zfd, "x", &arch, 0) : -99;
                zn = snprintf(zc, sizeof(zc),
                     "ZIPTEST2 fd=%d errno=%d openfd_rc=%d arch=%lx\n",
                     zfd, zerr, rc2, (unsigned long)arch);
                if (zn > 0)
                    write(2, zc, (size_t)zn);
            }
            memset(ze, 0, sizeof(ze));
            if (rc == 0 && fe) {
                struct zsv sv;
                sv.p = "resources.arsc";
                sv.n = 14;
                fr = fe(arch, sv, ze);
            }
            zn = snprintf(zc, sizeof(zc),
                 "ZIPTEST open=%d arch=%lx find=%d method=%u csize=%u usize=%u offlo=%08x offhi=%08x\n",
                 rc, (unsigned long)arch, fr,
                 (unsigned)*(unsigned short *)(ze + 0),
                 *(unsigned *)(ze + 20), *(unsigned *)(ze + 24),
                 *(unsigned *)(ze + 32), *(unsigned *)(ze + 36));
            if (zn > 0)
                write(2, zc, (size_t)zn);
            {
                int k;
                char zd[200];
                char *q = zd;
                q += snprintf(q, 20, "ZIPDUMP ");
                for (k = 0; k < 24; k++) {
                    q += snprintf(q, 12, "%08x ", *(unsigned *)(ze + 4 * k));
                }
                *q++ = '\n';
                write(2, zd, (size_t)(q - zd));
            }
        }
        if (getenv("A11_CALLTEST")) {
            void *hct = dlopen("libandroid_runtime.so", RTLD_NOW | RTLD_GLOBAL);
            void *reg = hct ? dlsym(hct,
                "_ZN7android38register_android_content_res_ApkAssetsEP7_JNIEnv") : 0;
            Dl_info di;
            if (reg && dladdr(reg, &di) && di.dli_fbase) {
                char tb[64];
                unsigned char *bp = (unsigned char *)di.dli_fbase;
                void (*fn)(void *, const char *, unsigned) =
                    (void (*)(void *, const char *, unsigned))(bp + 0x106300);
                int k;
                for (k = 0; k < 64; k++)
                    tb[k] = 0;
                SAY("CALLTEST: invoking rt+106300\n");
                fn(tb, "HELLO", 6);
                SAY("CALLTEST: result=");
                write(2, tb, 8);
                SAY(" done\n");
            } else {
                SAY("CALLTEST: no base\n");
            }
        }
        if (strcmp(mode, "ldtest") == 0)
            done(0);
        SAY("ART-PROBE: calling JNI_CreateJavaVM\n");
        if (strcmp(mode, "creates") == 0)
            start_spin_sampler();
        rc = create(&vm, &env, &args);
        say_num("ART-PROBE: JNI_CreateJavaVM -> ", rc);
        if (rc == JNI_OK) {
            g_player_vm = vm;
            a11_set_java_vm(vm);
        }
        say_num("ART-PROBE: vm ptr -> ", vm != 0);
        if (rc != JNI_OK)
            done(4);
        set_androidruntime_javavm(vm);
        set_cursor_window_size(env, 128 * 1024);
        patch_thread_started(h);
        say_num("ART-PROBE: thread-started set -> ", 1);
        if (strcmp(mode, "tlimitjni") == 0) {
            int i, trc;
            char tb[128];
            for (i = 0; i < 300; i++) {
                unsigned t = 0;
                trc = a11_pthread_create(&t, 0, tlimit_idle, 0);
                if (trc != 0) {
                    int tn = snprintf(tb, sizeof(tb),
                                      "TLIMITJNI fail i=%d rc=%d\n", i, trc);
                    if (tn > 0)
                        write(2, tb, (size_t)tn);
                    break;
                }
            }
            {
                int tn = snprintf(tb, sizeof(tb), "TLIMITJNI created=%d\n", i);
                if (tn > 0)
                    write(2, tb, (size_t)tn);
            }
            sleep(3);
            done(0);
        }
        if ((getenv("A11_REGRUNTIME") || getenv("A11_REG_ASSETS")) &&
            strcmp(mode, "zygote") != 0) {
            void *har = dlopen("libandroid_runtime.so",
                               RTLD_NOW | RTLD_GLOBAL);
            if (!har) {
                const char *e = dlerror();
                SAY("REGRUNTIME: dlopen failed: ");
                if (e)
                    write(2, e, strlen(e));
                SAY("\n");
            } else if (getenv("A11_REG_ASSETS")) {
                struct { const char *sym; const char *tag; } regs[16];
                int ri;
                regs[0].sym =
                    "_ZN7android37register_android_content_AssetManagerEP7_JNIEnv";
                regs[0].tag = "AssetManager";
                regs[1].sym =
                    "_ZN7android38register_android_content_res_ApkAssetsEP7_JNIEnv";
                regs[1].tag = "ApkAssets";
                regs[2].sym =
                    "_ZN7android42register_android_content_res_ConfigurationEP7_JNIEnv";
                regs[2].tag = "Configuration";
                regs[3].sym =
                    "_ZN7android36register_android_content_StringBlockEP7_JNIEnv";
                regs[3].tag = "StringBlock";
                regs[4].sym = "_ZN7android25register_android_util_LogEP7_JNIEnv";
                regs[4].tag = "Log";
                regs[5].sym = "_ZN7android30register_android_util_EventLogEP7_JNIEnv";
                regs[5].tag = "EventLog";
                regs[6].sym = "_Z26register_android_os_BinderP7_JNIEnv";
                regs[6].tag = "Binder";
                regs[7].sym = "_ZN7android25register_android_os_DebugEP7_JNIEnv";
                regs[7].tag = "Debug";
                regs[8].sym =
                    "_ZN7android31register_android_os_SystemClockEP7_JNIEnv";
                regs[8].tag = "SystemClock";
                regs[9].sym =
                    "_ZN7android36register_android_net_LocalSocketImplEP7_JNIEnv";
                regs[9].tag = "LocalSocketImpl";
                regs[10].sym = "_Z27register_android_os_ProcessP7_JNIEnv";
                regs[10].tag = "Process";
                regs[11].sym =
                    "_ZN7android32register_android_os_MessageQueueEP7_JNIEnv";
                regs[11].tag = "MessageQueue";
                regs[12].sym =
                    "_ZN7android36register_android_os_SystemPropertiesEP7_JNIEnv";
                regs[12].tag = "SystemProperties";
                regs[13].sym = "_ZN7android25register_android_os_TraceEP7_JNIEnv";
                regs[13].tag = "Trace";
                regs[14].sym = "_ZN7android26register_android_os_ParcelEP7_JNIEnv";
                regs[14].tag = "Parcel";
                regs[15].sym =
                    "_ZN7android31register_android_os_HidlSupportEP7_JNIEnv";
                regs[15].tag = "HidlSupport";
                for (ri = 0; ri < 16; ri++) {
                    void (*fn)(void *) = (void (*)(void *))dlsym(
                        har, regs[ri].sym);
                    if (!fn) {
                        SAY("REG: missing ");
                        write(2, regs[ri].tag, strlen(regs[ri].tag));
                        SAY("\n");
                        continue;
                    }
                    fn(env);
                    SAY("REG: registered ");
                    write(2, regs[ri].tag, strlen(regs[ri].tag));
                    SAY("\n");
                }
                {
                    void **tb = *(void ***)env;
                    void *(*fc2)(void *, const char *) =
                        (void *(*)(void *, const char *))tb[6];
                    int (*rn2)(void *, void *, const void *, int) =
                        (int (*)(void *, void *, const void *, int))tb[215];
                    void *lcls = fc2(env, "android/net/LocalSocketImpl");
                    struct { const char *name; const char *sig; void *fn; } lj;
                    lj.name = "getPeerCredentials_native";
                    lj.sig = "(Ljava/io/FileDescriptor;)Landroid/net/Credentials;";
                    lj.fn = (void *)zyg_peer_credentials;
                    if (lcls) {
                        SAY("REG: LocalSocketImpl peerCred -> ");
                        say_num("", rn2(env, lcls, &lj, 1));
                        SAY("\n");
                    }
                }
            } else {
                void (*start)(void *) = (void (*)(void *))dlsym(
                    har, "_ZN7android14AndroidRuntime8startRegEP7_JNIEnv");
                if (start) {
                    start(env);
                    SAY("REGRUNTIME: startReg done\n");
                } else {
                    SAY("REGRUNTIME: startReg missing\n");
                }
            }
        }
        a11_interpose_loaded();
        if (getenv("A11_REG_ASSETS"))
            a11_afw_init();
        if (getenv("A11_RUNTEST") && env) {
            void **tbl = *(void ***)env;
            void *(*fclass)(void *, const char *) =
                (void *(*)(void *, const char *))tbl[6];
            void *(*gsmid)(void *, void *, const char *, const char *) =
                (void *(*)(void *, void *, const char *, const char *))tbl[113];
            void (*csvm)(void *, void *, void *, ...) =
                (void (*)(void *, void *, void *, ...))tbl[141];
            void *(*excp)(void *) = (void *(*)(void *))tbl[15];
            void (*excdesc)(void *) = (void (*)(void *))tbl[16];
            void (*excclear)(void *) = (void (*)(void *))tbl[17];
            void *rcls = fclass(env, "RestTest");
            if (!rcls) {
                SAY("RESTEST: class missing\n");
                if (excp && excp(env)) {
                    excdesc(env);
                    excclear(env);
                }
            } else {
                void *rmid = gsmid(env, rcls, "main", "([Ljava/lang/String;)V");
                if (!rmid) {
                    SAY("RESTEST: main missing\n");
                    if (excp && excp(env)) {
                        excdesc(env);
                        excclear(env);
                    }
                } else {
                    SAY("RESTEST: calling main\n");
                    csvm(env, rcls, rmid, (void *)0);
                    if (excp && excp(env)) {
                        excdesc(env);
                        excclear(env);
                    }
                }
            }
        }
        /* Register the real libandroid_runtime core natives (graphics,
         * ColorSpace, SurfaceControl, ...) in the zygote parent.  The fake
         * SystemProperties/Zygote registrations below must run afterwards so
         * the QNX property shim wins; the system server inherits both. */
        if (env && strcmp(mode, "player") != 0) {
            SAY("RUNTIMEREG: startReg (parent)\n");
            register_system_server_runtime(env);
        } else if (env) {
            /* The standalone player registers the targeted runtime/graphics
             * table through register_app_binder_natives() below.  The full
             * AndroidRuntime::startReg() pulls in libsqlite, which aborts on
             * this bionic/QNX TLS canary mix; a player does not need it. */
            SAY("RUNTIMEREG: skipped in player mode\n");
        }
        if (env) {
            void **tbl = *(void ***)env;
            if (tbl) {
                int (*getver)(void *) = (int (*)(void *))tbl[4];
                void *(*findclass)(void *, const char *) =
                    (void *(*)(void *, const char *))tbl[6];
                say_num("ART-PROBE: JNI GetVersion -> ",
                        getver ? getver(env) : -1);
                say_num("ART-PROBE: FindClass Object -> ",
                        findclass ? (findclass(env, "java/lang/Object") != 0)
                                  : -1);
            }
        }
        if (strcmp(mode, "systemserver") == 0 && env) {
            SAY("SYSSERVER: setup begin\n");
            register_player_props(env);
            register_app_binder_natives(env);
            SAY("SYSSERVER: binder natives done\n");
            {
                void **tbl = *(void ***)env;
                void *(*fclass)(void *, const char *) =
                    (void *(*)(void *, const char *))tbl[6];
                void *(*gsmid)(void *, void *, const char *, const char *) =
                    (void *(*)(void *, void *, const char *,
                               const char *))tbl[113];
                void (*cvoid)(void *, void *, void *, ...) =
                    (void (*)(void *, void *, void *, ...))tbl[141];
                void *(*newarr)(void *, int, void *, void *) =
                    (void *(*)(void *, int, void *, void *))tbl[172];
                void *(*excp)(void *) = (void *(*)(void *))tbl[15];
                void (*excdesc)(void *) = (void (*)(void *))tbl[16];
                void (*excclear)(void *) = (void (*)(void *))tbl[17];
                void *scls = fclass(env, "java/lang/String");
                void *arr = newarr(env, 0, scls, 0);
                void *ss = fclass(env,
                                  "com/android/server/SystemServer");
                void *mid = ss ? gsmid(env, ss, "main",
                                       "([Ljava/lang/String;)V") : 0;
                say_num("SYSSERVER: class -> ", ss != 0);
                say_num("SYSSERVER: main -> ", mid != 0);
                install_generic_jni_probe();
                if (ss && mid) {
                    cvoid(env, ss, mid, arr);
                    if (excp && excp(env)) {
                        SAY("SYSSERVER: main threw:\n");
                        if (excdesc)
                            excdesc(env);
                        if (excclear)
                            excclear(env);
                    }
                    SAY("SYSSERVER: main returned\n");
                }
            }
            for (;;)
                sleep(60);
        }
        if ((strcmp(mode, "zygote") == 0 ||
             strcmp(mode, "zygsteps") == 0) && env) {
            void **tbl = *(void ***)env;
            void *(*fclass)(void *, const char *) =
                (void *(*)(void *, const char *))tbl[6];
            void *(*excp)(void *) = (void *(*)(void *))tbl[15];
            void (*excdesc)(void *) = (void (*)(void *))tbl[16];
            void (*excclear)(void *) = (void (*)(void *))tbl[17];
            void *(*gmid)(void *, void *, const char *, const char *) =
                (void *(*)(void *, void *, const char *, const char *))tbl[113];
            void (*cvoid)(void *, void *, ...) =
                (void (*)(void *, void *, ...))tbl[141];
            void *(*newstr)(void *, const char *) =
                (void *(*)(void *, const char *))tbl[167];
            void *(*newarr)(void *, int, void *, void *) =
                (void *(*)(void *, int, void *, void *))tbl[172];
            void (*setelem)(void *, void *, int, void *) =
                (void (*)(void *, void *, int, void *))tbl[174];
            {
                void *syscls = fclass(env, "java/lang/System");
                void *gpid = gmid(env, syscls, "getProperty",
                                  "(Ljava/lang/String;)Ljava/lang/String;");
                void *(*cobj)(void *, void *, void *, ...) =
                    (void *(*)(void *, void *, void *, ...))tbl[114];
                const char *(*gutf)(void *, void *, unsigned char *) =
                    (const char *(*)(void *, void *, unsigned char *))tbl[169];
                void (*rutf)(void *, void *, const char *) =
                    (void (*)(void *, void *, const char *))tbl[170];
                static const char *keys[4] = {
                    "android.icu.impl.ICUBinary.dataPath",
                    "android.icu.data.path",
                    "java.class.path",
                    "user.dir"
                };
                int ki;
                for (ki = 0; ki < 4; ki++) {
                    void *k = newstr(env, keys[ki]);
                    void *v = gpid ? cobj(env, syscls, gpid, k) : 0;
                    if (v) {
                        unsigned char cp = 0;
                        const char *sv = gutf(env, v, &cp);
                        char b[512];
                        int n = snprintf(b, sizeof(b), "ZPROP %s = %s\n",
                                         keys[ki], sv ? sv : "(null)");
                        if (n > 0)
                            write(2, b, (size_t)n);
                        if (sv)
                            rutf(env, v, sv);
                    } else {
                        char b[160];
                        int n = snprintf(b, sizeof(b),
                                         "ZPROP %s = (missing)\n", keys[ki]);
                        if (n > 0)
                            write(2, b, (size_t)n);
                    }
                }
            }
            register_lsocket_natives(env);
            {
                struct zyg_jni_native lmethods[2];
                int (*reg)(void *, void *, const void *, int) =
                    (int (*)(void *, void *, const void *, int))tbl[215];
                void *lcls = fclass(env, "android/util/Log");
                lmethods[0].name = "logger_entry_max_payload_native";
                lmethods[0].sig = "()I";
                lmethods[0].fn = (void *)zyg_log_max_payload;
                lmethods[1].name = "println_native";
                lmethods[1].sig = "(IILjava/lang/String;Ljava/lang/String;)I";
                lmethods[1].fn = (void *)zyg_log_println;
                say_num("ZYG: FindClass Log -> ", lcls != 0);
                say_num("ZYG: RegisterNatives Log -> ",
                        lcls ? reg(env, lcls, lmethods, 2) : -1);
                if (excp(env)) {
                    SAY("ZYG: Log registration threw:\n");
                    excdesc(env);
                    excclear(env);
                }
                {
                    struct zyg_jni_native smethods[3];
                    void *scls = fclass(env, "android/os/SystemClock");
                    smethods[0].name = "elapsedRealtime";
                    smethods[0].sig = "()J";
                    smethods[0].fn = (void *)zyg_clock_elapsed_ms;
                    smethods[1].name = "elapsedRealtimeNanos";
                    smethods[1].sig = "()J";
                    smethods[1].fn = (void *)zyg_clock_elapsed_ns;
                    smethods[2].name = "uptimeMillis";
                    smethods[2].sig = "()J";
                    smethods[2].fn = (void *)zyg_clock_uptime_ms;
                    say_num("ZYG: FindClass SystemClock -> ", scls != 0);
                    say_num("ZYG: RegisterNatives SystemClock -> ",
                            scls ? reg(env, scls, smethods, 3) : -1);
                    if (excp(env)) {
                        SAY("ZYG: SystemClock registration threw:\n");
                        excdesc(env);
                        excclear(env);
                    }
                }
                {
                    struct zyg_jni_native pmethods[8];
                    void *pcls = fclass(env, "android/os/SystemProperties");
                    pmethods[0].name = "native_get";
                    pmethods[0].sig = "(Ljava/lang/String;Ljava/lang/String;)Ljava/lang/String;";
                    pmethods[0].fn = (void *)zyg_prop_get2;
                    pmethods[1].name = "native_get_int";
                    pmethods[1].sig = "(Ljava/lang/String;I)I";
                    pmethods[1].fn = (void *)zyg_prop_get_int;
                    pmethods[2].name = "native_get_long";
                    pmethods[2].sig = "(Ljava/lang/String;J)J";
                    pmethods[2].fn = (void *)zyg_prop_get_long;
                    pmethods[3].name = "native_get_boolean";
                    pmethods[3].sig = "(Ljava/lang/String;Z)Z";
                    pmethods[3].fn = (void *)zyg_prop_get_bool;
                    pmethods[4].name = "native_set";
                    pmethods[4].sig = "(Ljava/lang/String;Ljava/lang/String;)V";
                    pmethods[4].fn = (void *)zyg_prop_set;
                    pmethods[5].name = "native_add_change_callback";
                    pmethods[5].sig = "()V";
                    pmethods[5].fn = (void *)zyg_noop;
                    pmethods[6].name = "native_report_sysprop_change";
                    pmethods[6].sig = "()V";
                    pmethods[6].fn = (void *)zyg_noop;
                    pmethods[7].name = "native_find";
                    pmethods[7].sig = "(Ljava/lang/String;)J";
                    pmethods[7].fn = (void *)zyg_zero_long;
                    say_num("ZYG: FindClass SystemProperties -> ", pcls != 0);
                    say_num("ZYG: RegisterNatives SystemProperties -> ",
                            pcls ? reg(env, pcls, pmethods, 8) : -1);
                    if (excp(env)) {
                        SAY("ZYG: SystemProperties registration threw:\n");
                        excdesc(env);
                        excclear(env);
                    }
                }
                {
                    struct zyg_jni_native tmethods[8];
                    void *tcls = fclass(env, "android/os/Trace");
                    tmethods[0].name = "nativeGetEnabledTags";
                    tmethods[0].sig = "()J";
                    tmethods[0].fn = (void *)zyg_trace_tags;
                    tmethods[1].name = "nativeSetAppTracingAllowed";
                    tmethods[1].sig = "(Z)V";
                    tmethods[1].fn = (void *)zyg_noop;
                    tmethods[2].name = "nativeSetTracingEnabled";
                    tmethods[2].sig = "(Z)V";
                    tmethods[2].fn = (void *)zyg_noop;
                    tmethods[3].name = "nativeTraceCounter";
                    tmethods[3].sig = "(JLjava/lang/String;J)V";
                    tmethods[3].fn = (void *)zyg_noop;
                    tmethods[4].name = "nativeTraceBegin";
                    tmethods[4].sig = "(JLjava/lang/String;)V";
                    tmethods[4].fn = (void *)zyg_noop;
                    tmethods[5].name = "nativeTraceEnd";
                    tmethods[5].sig = "(J)V";
                    tmethods[5].fn = (void *)zyg_noop;
                    tmethods[6].name = "nativeAsyncTraceBegin";
                    tmethods[6].sig = "(JLjava/lang/String;I)V";
                    tmethods[6].fn = (void *)zyg_noop;
                    tmethods[7].name = "nativeAsyncTraceEnd";
                    tmethods[7].sig = "(JLjava/lang/String;I)V";
                    tmethods[7].fn = (void *)zyg_noop;
                    say_num("ZYG: FindClass Trace -> ", tcls != 0);
                    say_num("ZYG: RegisterNatives Trace -> ",
                            tcls ? reg(env, tcls, tmethods, 8) : -1);
                    if (excp(env)) {
                        SAY("ZYG: Trace registration threw:\n");
                        excdesc(env);
                        excclear(env);
                    }
                }
                {
                    /* AudioService's AudioSystemThread calls
                     * MediaMetrics.Item.record() -> native_submit_bytebuffer.
                     * libmedia_jni does not register an implementation in this
                     * bring-up, and the UnsatisfiedLinkError on that handler
                     * thread kills system_server.  Bind a no-op returning 0. */
                    struct zyg_jni_native mm[1];
                    void *mcls = fclass(env, "android/media/MediaMetrics");
                    mm[0].name = "native_submit_bytebuffer";
                    mm[0].sig = "(Ljava/nio/ByteBuffer;I)I";
                    mm[0].fn = (void *)zyg_false;
                    say_num("ZYG: FindClass MediaMetrics -> ", mcls != 0);
                    say_num("ZYG: RegisterNatives MediaMetrics -> ",
                            mcls ? reg(env, mcls, mm, 1) : -1);
                    if (excp(env)) {
                        SAY("ZYG: MediaMetrics registration threw:\n");
                        excdesc(env);
                        excclear(env);
                    }
                }
                {
                    /* GraphicsStatsService.<init> calls nGetAshmemSize();
                     * its JNI is not registered in this bring-up and the
                     * UnsatisfiedLinkError kills system_server at
                     * AddGraphicsStatsService.  Bind all of its natives to
                     * benign stubs (App parses/produces statistics only). */
                    struct zyg_jni_native gs[9];
                    void *gcls = fclass(env, "android/graphics/GraphicsStatsService");
                    gs[0].name = "nGetAshmemSize";
                    gs[0].sig = "()I";
                    gs[0].fn = (void *)zyg_4096;
                    gs[1].name = "nCreateDump";
                    gs[1].sig = "(IZ)J";
                    gs[1].fn = (void *)zyg_zero_long;
                    gs[2].name = "nAddToDump";
                    gs[2].sig = "(JLjava/lang/String;Ljava/lang/String;JJJ[B)V";
                    gs[2].fn = (void *)zyg_noop;
                    gs[3].name = "nAddToDump";
                    gs[3].sig = "(JLjava/lang/String;)V";
                    gs[3].fn = (void *)zyg_noop;
                    gs[4].name = "nFinishDump";
                    gs[4].sig = "(J)V";
                    gs[4].fn = (void *)zyg_noop;
                    gs[5].name = "nFinishDumpInMemory";
                    gs[5].sig = "(JJZ)V";
                    gs[5].fn = (void *)zyg_noop;
                    gs[6].name = "nSaveBuffer";
                    gs[6].sig = "(Ljava/lang/String;Ljava/lang/String;JJJ[B)V";
                    gs[6].fn = (void *)zyg_noop;
                    gs[7].name = "nativeInit";
                    gs[7].sig = "()V";
                    gs[7].fn = (void *)zyg_noop;
                    gs[8].name = "nativeDestructor";
                    gs[8].sig = "()V";
                    gs[8].fn = (void *)zyg_noop;
                    say_num("ZYG: RegisterNatives GraphicsStats -> ",
                            gcls ? reg(env, gcls, gs, 9) : -1);
                    if (excp(env)) {
                        SAY("ZYG: GraphicsStats registration threw:\n");
                        excdesc(env);
                        excclear(env);
                    }
                }
                {
                    struct zyg_jni_native emethods[7];
                    void *ecls = fclass(env, "android/util/EventLog");
                    emethods[0].name = "writeEvent";
                    emethods[0].sig = "(II)I";
                    emethods[0].fn = (void *)zyg_event_write;
                    emethods[1].name = "writeEvent";
                    emethods[1].sig = "(IJ)I";
                    emethods[1].fn = (void *)zyg_event_write;
                    emethods[2].name = "writeEvent";
                    emethods[2].sig = "(IF)I";
                    emethods[2].fn = (void *)zyg_event_write;
                    emethods[3].name = "writeEvent";
                    emethods[3].sig = "(ILjava/lang/String;)I";
                    emethods[3].fn = (void *)zyg_event_write;
                    emethods[4].name = "writeEvent";
                    emethods[4].sig = "(I[Ljava/lang/Object;)I";
                    emethods[4].fn = (void *)zyg_event_write;
                    emethods[5].name = "readEvents";
                    emethods[5].sig = "([ILjava/util/Collection;)V";
                    emethods[5].fn = (void *)zyg_noop;
                    emethods[6].name = "readEventsOnWrapping";
                    emethods[6].sig = "([IJLjava/util/Collection;)V";
                    emethods[6].fn = (void *)zyg_noop;
                    say_num("ZYG: FindClass EventLog -> ", ecls != 0);
                    say_num("ZYG: RegisterNatives EventLog -> ",
                            ecls ? reg(env, ecls, emethods, 7) : -1);
                    if (excp(env)) {
                        SAY("ZYG: EventLog registration threw:\n");
                        excdesc(env);
                        excclear(env);
                    }
                }
                {
                    /* Our table below deliberately supplies QNX-safe stubs for
                     * the Zygote natives, but it must NOT leave
                     * nativeForkAndSpecialize / nativeForkUsap /
                     * nativeSpecializeAppProcess unregistered: without them
                     * the zygote server throws UnsatisfiedLinkError for every
                     * app spawn (the error only reaches logcat, which is
                     * faked here, so the request just stalls).  Register the
                     * real implementations first; our later table overrides
                     * only the 15 harmless/QNX-specific entries and leaves
                     * the real fork methods intact.  nativeForkSystemServer is
                     * then overridden by zyg_fork_system_server below. */
                    void *hrt = dlopen("libandroid_runtime.so", RTLD_NOW);
                    void (*rtreg)(void *) = hrt ? (void (*)(void *))dlsym(
                        hrt,
                        "_ZN7android39register_com_android_internal_os_ZygoteEP7_JNIEnv")
                        : 0;
                    if (rtreg) {
                        rtreg(env);
                        SAY("ZYG: real Zygote natives registered\n");
                        if (excp(env)) {
                            SAY("ZYG: real Zygote registration threw:\n");
                            excdesc(env);
                            excclear(env);
                        }
                    } else {
                        SAY("ZYG: real Zygote registration missing\n");
                    }
                }
                {
                    struct zyg_jni_native zmethods[16];
                    void *zcls = fclass(env, "com/android/internal/os/Zygote");
                    zmethods[0].name = "nativeInitNativeState";
                    zmethods[0].sig = "(Z)V";
                    zmethods[0].fn = (void *)zyg_noop;
                    zmethods[1].name = "nativeAllowFileAcrossFork";
                    zmethods[1].sig = "(Ljava/lang/String;)V";
                    zmethods[1].fn = (void *)zyg_noop;
                    zmethods[2].name = "nativePreApplicationInit";
                    zmethods[2].sig = "()V";
                    zmethods[2].fn = (void *)zyg_noop;
                    zmethods[3].name = "nativeInstallSeccompUidGidFilter";
                    zmethods[3].sig = "(II)V";
                    zmethods[3].fn = (void *)zyg_noop;
                    zmethods[4].name = "nativeSupportsTaggedPointers";
                    zmethods[4].sig = "()Z";
                    zmethods[4].fn = (void *)zyg_zygote_tagged;
                    zmethods[5].name = "nativeParseSigChld";
                    zmethods[5].sig = "([BI[I)I";
                    zmethods[5].fn = (void *)zyg_zygote_parse_sigchld;
                    zmethods[6].name = "nativeEmptyUsapPool";
                    zmethods[6].sig = "()V";
                    zmethods[6].fn = (void *)zyg_noop;
                    zmethods[7].name = "nativeGetUsapPoolCount";
                    zmethods[7].sig = "()I";
                    zmethods[7].fn = (void *)zyg_zygote_tagged;
                    zmethods[8].name = "nativeGetUsapPoolEventFD";
                    zmethods[8].sig = "()I";
                    zmethods[8].fn = (void *)zyg_zygote_minus1;
                    zmethods[9].name = "nativeGetUsapPipeFDs";
                    zmethods[9].sig = "()[I";
                    zmethods[9].fn = (void *)zyg_zygote_tagged;
                    zmethods[10].name = "nativeRemoveUsapTableEntry";
                    zmethods[10].sig = "(I)Z";
                    zmethods[10].fn = (void *)zyg_zygote_tagged;
                    zmethods[11].name = "nativeBoostUsapPriority";
                    zmethods[11].sig = "()V";
                    zmethods[11].fn = (void *)zyg_noop;
                    zmethods[12].name = "nativeBlockSigTerm";
                    zmethods[12].sig = "()V";
                    zmethods[12].fn = (void *)zyg_noop;
                    zmethods[13].name = "nativeUnblockSigTerm";
                    zmethods[13].sig = "()V";
                    zmethods[13].fn = (void *)zyg_noop;
                    zmethods[14].name = "nativeForkSystemServer";
                    zmethods[14].sig = "(II[II[[IJJ)I";
                    zmethods[14].fn = (void *)zyg_fork_system_server;
                    zmethods[15].name = "nativeForkAndSpecialize";
                    zmethods[15].sig =
                        "(II[II[[IILjava/lang/String;Ljava/lang/String;[I[IZLjava/lang/String;Ljava/lang/String;Z[Ljava/lang/String;[Ljava/lang/String;ZZ)I";
                    zmethods[15].fn = (void *)zyg_fork_and_specialize;
                    say_num("ZYG: FindClass Zygote -> ", zcls != 0);
                    say_num("ZYG: RegisterNatives Zygote -> ",
                            zcls ? reg(env, zcls, zmethods, 16) : -1);
                    if (excp(env)) {
                        SAY("ZYG: Zygote registration threw:\n");
                        excdesc(env);
                        excclear(env);
                    }
                }

                {
                    struct zyg_jni_native phk[1];
                    void *phcls = fclass(env, "dalvik/system/ZygoteHooks");
                    if (!g_real_postforkchild) {
                        void *ha = dlopen(A11_HOME_PATH("libart.so"),
                                          RTLD_NOW);
                        void *anchor = ha ? dlsym(ha, "JNI_CreateJavaVM") : 0;
                        Dl_info di;
                        if (anchor && dladdr(anchor, &di) && di.dli_fbase) {
                            unsigned char *p =
                                (unsigned char *)di.dli_fbase + 0x38dbdc;
                            if (p[0] == 0x2d && p[1] == 0xe9 &&
                                p[2] == 0xf0 && p[3] == 0x4f)
                                g_real_postforkchild =
                                    (void *)((unsigned long)p | 1UL);
                        }
                    }
                    say_num("ZYG: postForkChild real -> ",
                            g_real_postforkchild != 0);
                    phk[0].name = "nativePostForkChild";
                    phk[0].sig = "(JIZZLjava/lang/String;)V";
                    phk[0].fn = (void *)zyg_postforkchild;
                    say_num("ZYG: RegisterNatives ZygoteHooks -> ",
                            (phcls && g_real_postforkchild) ?
                                reg(env, phcls, phk, 1) : -1);
                    if (excp(env)) {
                        SAY("ZYG: ZygoteHooks registration threw:\n");
                        excdesc(env);
                        excclear(env);
                    }
                }

                {
                    struct zyg_jni_native mqm[6];
                    void *mqcls = fclass(env, "android/os/MessageQueue");
                    mqm[0].name = "nativeInit";
                    mqm[0].sig = "()J";
                    mqm[0].fn = (void *)zyg_mq_init;
                    mqm[1].name = "nativeDestroy";
                    mqm[1].sig = "(J)V";
                    mqm[1].fn = (void *)zyg_mq_destroy;
                    mqm[2].name = "nativePollOnce";
                    mqm[2].sig = "(JI)V";
                    mqm[2].fn = (void *)zyg_mq_poll;
                    mqm[3].name = "nativeWake";
                    mqm[3].sig = "(J)V";
                    mqm[3].fn = (void *)zyg_mq_wake;
                    mqm[4].name = "nativeIsPolling";
                    mqm[4].sig = "(J)Z";
                    mqm[4].fn = (void *)zyg_mq_is_polling;
                    mqm[5].name = "nativeSetFileDescriptorEvents";
                    mqm[5].sig = "(JII)V";
                    mqm[5].fn = (void *)zyg_mq_set_fd_events;
                    say_num("ZYG: RegisterNatives MessageQueue -> ",
                            mqcls ? reg(env, mqcls, mqm, 6) : -1);
                    if (excp(env)) {
                        SAY("ZYG: MessageQueue registration threw:\n");
                        excdesc(env);
                        excclear(env);
                    }
                }
                {
                    struct zyg_jni_native bim[8];
                    void *bicls = fclass(env,
                        "com/android/internal/os/BinderInternal");
                    bim[0].name = "disableBackgroundScheduling";
                    bim[0].sig = "(Z)V";
                    bim[0].fn = (void *)zyg_noop;
                    bim[1].name = "setMaxThreads";
                    bim[1].sig = "(I)V";
                    bim[1].fn = (void *)zyg_ok_many;
                    bim[2].name = "handleGc";
                    bim[2].sig = "()V";
                    bim[2].fn = (void *)zyg_noop;
                    bim[3].name = "joinThreadPool";
                    bim[3].sig = "()V";
                    bim[3].fn = (void *)zyg_noop;
                    bim[4].name = "getContextObject";
                    bim[4].sig = "()Landroid/os/IBinder;";
                    bim[4].fn = (void *)zyg_null;
                    bim[5].name = "nSetBinderProxyCountEnabled";
                    bim[5].sig = "(Z)V";
                    bim[5].fn = (void *)zyg_noop;
                    bim[6].name = "nGetBinderProxyPerUidCounts";
                    bim[6].sig = "()Landroid/util/SparseIntArray;";
                    bim[6].fn = (void *)zyg_null;
                    bim[7].name = "nGetBinderProxyCount";
                    bim[7].sig = "(I)I";
                    bim[7].fn = (void *)zyg_ok_int;
                    say_num("ZYG: RegisterNatives BinderInternal -> ",
                            bicls ? reg(env, bicls, bim, 8) : -1);
                    if (excp(env)) {
                        SAY("ZYG: BinderInternal registration threw:\n");
                        excdesc(env);
                        excclear(env);
                    }
                }
                {
                    struct zyg_jni_native apm[2];
                    void *apcls = fclass(env,
                        "android/content/res/ApkAssets");
                    apm[0].name = "nativeLoad";
                    apm[0].sig =
                        "(ILjava/lang/String;ILandroid/content/res/loader/AssetsProvider;)J";
                    apm[0].fn = (void *)zyg_dummy_handle;
                    apm[1].name = "nativeDestroy";
                    apm[1].sig = "(J)V";
                    apm[1].fn = (void *)zyg_noop_long;
                    say_num("ZYG: RegisterNatives ApkAssets -> ",
                            apcls ? reg(env, apcls, apm, 2) : -1);
                    if (excp(env)) {
                        SAY("ZYG: ApkAssets registration threw:\n");
                        excdesc(env);
                        excclear(env);
                    }
                }
                {
                    struct zyg_jni_native rim[2];
                    void *ricls = fclass(env,
                        "com/android/internal/os/RuntimeInit");
                    rim[0].name = "nativeFinishInit";
                    rim[0].sig = "()V";
                    rim[0].fn = (void *)zyg_noop;
                    rim[1].name = "nativeSetExitWithoutCleanup";
                    rim[1].sig = "(Z)V";
                    rim[1].fn = (void *)zyg_noop;
                    say_num("ZYG: RegisterNatives RuntimeInit -> ",
                            ricls ? reg(env, ricls, rim, 2) : -1);
                    if (excp(env)) {
                        SAY("ZYG: RuntimeInit registration threw:\n");
                        excdesc(env);
                        excclear(env);
                    }
                }
                {
                    struct zyg_jni_native zim[1];
                    void *zicls = fclass(env,
                        "com/android/internal/os/ZygoteInit");
                    zim[0].name = "nativeZygoteInit";
                    zim[0].sig = "()V";
                    zim[0].fn = (void *)zyg_mark_zygoteinit;
                    say_num("ZYG: RegisterNatives ZygoteInit -> ",
                            zicls ? reg(env, zicls, zim, 1) : -1);
                    if (excp(env)) {
                        SAY("ZYG: ZygoteInit registration threw:\n");
                        excdesc(env);
                        excclear(env);
                    }
                }
                {
                    struct zyg_jni_native clm[1];
                    void *clcls = fclass(env,
                        "com/android/internal/os/ClassLoaderFactory");
                    clm[0].name = "createClassloaderNamespace";
                    clm[0].sig =
                        "(Ljava/lang/ClassLoader;ILjava/lang/String;Ljava/lang/String;ZLjava/lang/String;)Ljava/lang/String;";
                    clm[0].fn = (void *)zyg_null;
                    say_num("ZYG: RegisterNatives ClassLoaderFactory -> ",
                            clcls ? reg(env, clcls, clm, 1) : -1);
                    if (excp(env)) {
                        SAY("ZYG: ClassLoaderFactory registration threw:\n");
                        excdesc(env);
                        excclear(env);
                    }
                }
                {
                    struct zyg_jni_native prm[30];
                    void *prcls = fclass(env, "android/os/Process");
                    int pi = 0;
                    prm[pi].name = "setArgV0";
                    prm[pi].sig = "(Ljava/lang/String;)V";
                    prm[pi].fn = (void *)zyg_noop;
                    pi++;
                    prm[pi].name = "setThreadPriority";
                    prm[pi].sig = "(II)V";
                    prm[pi].fn = (void *)zyg_ok_many;
                    pi++;
                    prm[pi].name = "setThreadPriority";
                    prm[pi].sig = "(I)V";
                    prm[pi].fn = (void *)zyg_ok_many;
                    pi++;
                    prm[pi].name = "getThreadPriority";
                    prm[pi].sig = "(I)I";
                    prm[pi].fn = (void *)zyg_ok_int;
                    pi++;
                    prm[pi].name = "setThreadGroup";
                    prm[pi].sig = "(II)V";
                    prm[pi].fn = (void *)zyg_ok_many;
                    pi++;
                    prm[pi].name = "setThreadGroupAndCpuset";
                    prm[pi].sig = "(II)V";
                    prm[pi].fn = (void *)zyg_ok_many;
                    pi++;
                    prm[pi].name = "setProcessGroup";
                    prm[pi].sig = "(II)V";
                    prm[pi].fn = (void *)zyg_ok_many;
                    pi++;
                    prm[pi].name = "getProcessGroup";
                    prm[pi].sig = "(I)I";
                    prm[pi].fn = (void *)zyg_ok_int;
                    pi++;
                    prm[pi].name = "getExclusiveCores";
                    prm[pi].sig = "()[I";
                    prm[pi].fn = (void *)zyg_ok_int;
                    pi++;
                    prm[pi].name = "setCanSelfBackground";
                    prm[pi].sig = "(Z)V";
                    prm[pi].fn = (void *)zyg_noop;
                    pi++;
                    prm[pi].name = "getElapsedCpuTime";
                    prm[pi].sig = "()J";
                    prm[pi].fn = (void *)zyg_elapsed_cpu;
                    pi++;
                    prm[pi].name = "getUidForName";
                    prm[pi].sig = "(Ljava/lang/String;)I";
                    prm[pi].fn = (void *)zyg_uid_for_name;
                    pi++;
                    prm[pi].name = "getGidForName";
                    prm[pi].sig = "(Ljava/lang/String;)I";
                    prm[pi].fn = (void *)zyg_uid_for_name;
                    pi++;
                    prm[pi].name = "setUid";
                    prm[pi].sig = "(I)I";
                    prm[pi].fn = (void *)zyg_ok_int;
                    pi++;
                    prm[pi].name = "setGid";
                    prm[pi].sig = "(I)I";
                    prm[pi].fn = (void *)zyg_ok_int;
                    pi++;
                    prm[pi].name = "sendSignal";
                    prm[pi].sig = "(II)V";
                    prm[pi].fn = (void *)zyg_send_signal;
                    pi++;
                    prm[pi].name = "sendSignalQuiet";
                    prm[pi].sig = "(II)V";
                    prm[pi].fn = (void *)zyg_send_signal;
                    pi++;
                    prm[pi].name = "getFreeMemory";
                    prm[pi].sig = "()J";
                    prm[pi].fn = (void *)zyg_free_memory;
                    pi++;
                    prm[pi].name = "getTotalMemory";
                    prm[pi].sig = "()J";
                    prm[pi].fn = (void *)zyg_total_memory;
                    pi++;
                    prm[pi].name = "readProcLines";
                    prm[pi].sig = "(Ljava/lang/String;[Ljava/lang/String;[J)V";
                    prm[pi].fn = (void *)zyg_read_proc_lines;
                    pi++;
                    prm[pi].name = "enableFreezer";
                    prm[pi].sig = "(Z)V";
                    prm[pi].fn = (void *)zyg_noop;
                    pi++;
                    prm[pi].name = "setProcessFrozen";
                    prm[pi].sig = "(IIZ)V";
                    prm[pi].fn = (void *)zyg_ok_many;
                    pi++;
                    prm[pi].name = "setSwappiness";
                    prm[pi].sig = "(IZ)Z";
                    prm[pi].fn = (void *)zyg_ok_int;
                    pi++;
                    say_num("ZYG: RegisterNatives Process -> ",
                            prcls ? reg(env, prcls, prm, pi) : -1);
                    if (excp(env)) {
                        SAY("ZYG: Process registration threw:\n");
                        excdesc(env);
                        excclear(env);
                    }
                }
            }
            if (strcmp(mode, "zygote") == 0) {
            void *cls = fclass(env, "com/android/internal/os/ZygoteInit");
            say_num("ZYG: FindClass ZygoteInit -> ", cls != 0);
            if (excp(env)) {
                SAY("ZYG: FindClass threw:\n");
                excdesc(env);
                excclear(env);
            }
            if (cls) {
                void *mid = gmid(env, cls, "main",
                                 "([Ljava/lang/String;)V");
                say_num("ZYG: GetStaticMethodID main -> ", mid != 0);
                if (excp(env)) {
                    SAY("ZYG: GetStaticMethodID threw:\n");
                    excdesc(env);
                    excclear(env);
                }
                if (mid) {
                    void *scls = fclass(env, "java/lang/String");
                    void *arr = newarr(env, 4, scls, 0);
                    void *s0 = newstr(env, "app_process");
                    void *s1 = newstr(env, "--abi-list=armeabi-v7a,armeabi");
                    void *s2 = newstr(env, "--enable-lazy-preload");
                    void *s3 = newstr(env, "start-system-server");
                    if (arr && s0)
                        setelem(env, arr, 0, s0);
                    if (arr && s1)
                        setelem(env, arr, 1, s1);
                    if (arr && s2)
                        setelem(env, arr, 2, s2);
                    if (arr && s3)
                        setelem(env, arr, 3, s3);
                    SAY("ZYG: calling ZygoteInit.main\n");
                    cvoid(env, cls, mid, arr);
                    if (excp(env)) {
                        SAY("ZYG: ZygoteInit.main threw:\n");
                        excdesc(env);
                        excclear(env);
                        a11_findclass_dump();
                    } else {
                        SAY("ZYG: ZygoteInit.main returned\n");
                    }
                }
            }
            }
        }
        if (strcmp(mode, "player") == 0 && env) {
            SAY("PLAYER: setup begin\n");
            start_memlog();
            SAY(getenv("A11_STACKDUMP") ? "PLAYER: stackdump env=1\n"
                                        : "PLAYER: stackdump env=0\n");
            if (getenv("A11_STACKDUMP")) {
                unsigned st;
                if (a11_pthread_create(&st, 0, stackdump_watch, 0) != 0)
                    SAY("PLAYER: stackdump watch failed\n");
            }
            if (getenv("A11_SLOTWATCH")) {
                unsigned wt;
                if (a11_pthread_create(&wt, 0, slot_watch_thread, 0) != 0)
                    SAY("PLAYER: slot watch failed\n");
            }
            SAY("PLAYER: props begin\n");
            register_player_props(env);
            SAY("PLAYER: props done\n");
            register_app_binder_natives(env);
            SAY("PLAYER: binder natives done\n");
            SAY("PLAYER: typeface begin\n");
            force_typeface_init(env);
            SAY("PLAYER: typeface done\n");
            SAY("PLAYER: setUpApp begin\n");
            call_static_void(env, "A11Bridge", "setUpApp", "()V");
            SAY("PLAYER: setUpApp done\n");
            SAY("PLAYER: installApp begin\n");
            call_static_void(env, "A11Bridge", "installApp", "()V");
            SAY("PLAYER: installApp done\n");
            SAY("PLAYER: startPlayer begin\n");
            call_static_void(env, "A11Bridge", "startPlayer", "()V");
            SAY("PLAYER: startPlayer done\n");
            SAY("PLAYER: runMain begin\n");
            install_generic_jni_probe();
            call_static_void(env, "A11Bridge", "runMain", "()V");
            SAY("PLAYER: runMain done\n");
            SAY("PLAYER: runMain returned; sleeping\n");
            for (;;)
                sleep(60);
        }
        if (strcmp(mode, "zygsteps") == 0 && env) {
            void **tbl = *(void ***)env;
            void *(*fclass)(void *, const char *) =
                (void *(*)(void *, const char *))tbl[6];
            void *(*excp)(void *) = (void *(*)(void *))tbl[15];
            void (*excdesc)(void *) = (void (*)(void *))tbl[16];
            void (*excclear)(void *) = (void (*)(void *))tbl[17];
            void *(*gmid)(void *, void *, const char *, const char *) =
                (void *(*)(void *, void *, const char *, const char *))tbl[113];
            void *(*gim)(void *, void *, const char *, const char *) =
                (void *(*)(void *, void *, const char *, const char *))tbl[33];
            void (*cvoid)(void *, void *, ...) =
                (void (*)(void *, void *, ...))tbl[141];
            void *(*newobj)(void *, void *, void *, ...) =
                (void *(*)(void *, void *, void *, ...))tbl[28];

            SAY("ZSTEP: startZygoteNoThreadCreation\n");
            {
                void *hc = fclass(env, "dalvik/system/ZygoteHooks");
                void *m = gmid ? gmid(env, hc,
                    "startZygoteNoThreadCreation", "()V") : 0;
                if (m)
                    cvoid(env, hc, m);
                if (excp(env)) {
                    SAY("ZSTEP: startZygote threw:\n");
                    excdesc(env);
                    excclear(env);
                }
            }
#if 0
            SAY("ZSTEP: System.gc\n");
            {
                void *sc = fclass(env, "java/lang/System");
                void *m = gmid ? gmid(env, sc, "gc", "()V") : 0;
                if (m)
                    cvoid(env, sc, m);
                if (excp(env)) {
                    SAY("ZSTEP: gc threw:\n");
                    excdesc(env);
                    excclear(env);
                }
            }
            SAY("ZSTEP: runFinalization\n");
            {
                void *sc = fclass(env, "java/lang/System");
                void *m = gmid ? gmid(env, sc, "runFinalization", "()V") : 0;
                if (m)
                    cvoid(env, sc, m);
                if (excp(env)) {
                    SAY("ZSTEP: runFinalization threw:\n");
                    excdesc(env);
                    excclear(env);
                }
            }
            SAY("ZSTEP: after runFinalization\n");
#endif
            SAY("ZSTEP: stopZygoteNoThreadCreation\n");            {
                void *hc = fclass(env, "dalvik/system/ZygoteHooks");
                void *m = gmid ? gmid(env, hc,
                    "stopZygoteNoThreadCreation", "()V") : 0;
                if (m)
                    cvoid(env, hc, m);
                if (excp(env)) {
                    SAY("ZSTEP: stopZygote threw:\n");
                    excdesc(env);
                    excclear(env);
                }
            }
            SAY("ZSTEP: initNativeState\n");
            {
                void *zc = fclass(env, "com/android/internal/os/Zygote");
                void *m = gmid ? gmid(env, zc, "initNativeState", "(Z)V") : 0;
                if (m)
                    cvoid(env, zc, m, (void *)1);
                if (excp(env)) {
                    SAY("ZSTEP: initNativeState threw:\n");
                    excdesc(env);
                    excclear(env);
                }
            }
            SAY("ZSTEP: ZygoteServer ctor\n");
            {
                void *sc = fclass(env, "com/android/internal/os/ZygoteServer");
                void *ctor = gim ? gim(env, sc, "<init>", "(Z)V") : 0;
                void *obj = (ctor && newobj) ? newobj(env, sc, ctor, (void *)1)
                                             : 0;
                say_num("ZSTEP: ZygoteServer obj -> ", obj != 0);
                if (excp(env)) {
                    SAY("ZSTEP: ZygoteServer threw:\n");
                    excdesc(env);
                    excclear(env);
                }
            }
            SAY("ZSTEP: done\n");
        }
    }

    SAY("ART-PROBE: done\n");
    done(0);
}
