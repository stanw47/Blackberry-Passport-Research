/* a11compat.c ??? the small set of bionic symbols missing from the WS1 shim.
 *
 * Measured by tools/a11-player/art/symbol_closure.py: libart.so needs eight
 * AEABI mem helpers; the wider ART closure needs seven fortified libc wrappers
 * and the __loader_* entry points used by A11's weak libdl.so thunks.
 *
 * Built as a QNX shared library; calls below resolve to the real QNX libc.
 */
#include <stddef.h>
#include <stdint.h>
#include <sys/types.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "binder_abi.h"
#include <dlfcn.h>
#include <fcntl.h>
#include <pthread.h>
#include <errno.h>
#include <sys/resource.h>
#include <poll.h>
#include <sys/un.h>
#include <time.h>
#include <stdarg.h>
#include <sys/stat.h>
#include <sys/statvfs.h>
#include <sys/socket.h>
#include <sys/mman.h>
#include <signal.h>

/* Runtime root resolution.  The A11 container installs the whole runtime
 * inside the app's read-only native/system/a11 tree, while mutable state
 * (sockets, pid/VM handoff files, dropbox) lives in ANDROID_DATA.  A11_HOME
 * and A11_RUN override the two roots for development deployments. */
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

/* The probe publishes its JavaVM so app-native JNI_OnLoad can be called at
 * the exact point System.loadLibrary maps the library. */
#define A11_VM_FILE A11_RUN_PATH("a11_java_vm")
static void *g_a11_java_vm;

void a11_set_java_vm(void *vm)
{
    g_a11_java_vm = vm;
    if (vm) {
        int fd = open(A11_VM_FILE, O_WRONLY | O_CREAT | O_TRUNC, 0666);
        if (fd >= 0) {
            char b[32];
            int n = snprintf(b, sizeof(b), "%lx\n", (unsigned long)vm);
            if (n > 0)
                write(fd, b, (size_t)n);
            close(fd);
        }
    }
}

static void *a11_read_java_vm(void)
{
    int fd = open(A11_VM_FILE, O_RDONLY);
    char b[64];
    int n;
    if (fd < 0)
        return 0;
    n = (int)read(fd, b, sizeof(b) - 1);
    close(fd);
    if (n <= 0)
        return 0;
    b[n] = 0;
    return (void *)strtoul(b, 0, 16);
}

#define A11_HANDLE_MAX 16
#define A11_HANDLE_FILE A11_RUN_PATH("a11_native_handles")
static struct {
    char path[256];
    void *h;
} g_app_handles[A11_HANDLE_MAX];
static int g_app_handles_n;

static const char *a11_base_name(const char *p)
{
    const char *s;
    if (!p)
        return "";
    s = strrchr(p, '/');
    return s ? s + 1 : p;
}

void a11_store_loaded_handle(const char *path, void *h)
{
    int i;
    if (!path || !h)
        return;
    {
        int fd = open(A11_HANDLE_FILE, O_WRONLY | O_CREAT | O_APPEND, 0666);
        if (fd >= 0) {
            char b[384];
            int n = snprintf(b, sizeof(b), "%s %lx\n", path,
                             (unsigned long)h);
            if (n > 0)
                write(fd, b, (size_t)n);
            close(fd);
        }
    }
    for (i = 0; i < g_app_handles_n; i++) {
        if (!strcmp(g_app_handles[i].path, path)) {
            g_app_handles[i].h = h;
            return;
        }
    }
    if (g_app_handles_n >= A11_HANDLE_MAX)
        return;
    strncpy(g_app_handles[g_app_handles_n].path, path,
            sizeof(g_app_handles[0].path) - 1);
    g_app_handles[g_app_handles_n].path[sizeof(g_app_handles[0].path) - 1] = 0;
    g_app_handles[g_app_handles_n].h = h;
    g_app_handles_n++;
}

void *a11_find_loaded_handle(const char *path)
{
    int i;
    const char *base;
    if (!path)
        return 0;
    base = a11_base_name(path);
    for (i = 0; i < g_app_handles_n; i++) {
        if (!strcmp(g_app_handles[i].path, path))
            return g_app_handles[i].h;
        if (!strcmp(a11_base_name(g_app_handles[i].path), base))
            return g_app_handles[i].h;
    }
    {
        int fd = open(A11_HANDLE_FILE, O_RDONLY);
        if (fd >= 0) {
            char b[4096];
            int n = (int)read(fd, b, sizeof(b) - 1);
            close(fd);
            if (n > 0) {
                char *line;
                b[n] = 0;
                line = strtok(b, "\n");
                while (line) {
                    char *sp = strrchr(line, ' ');
                    if (sp) {
                        unsigned long addr = strtoul(sp + 1, 0, 16);
                        *sp = 0;
                        if (!strcmp(line, path) ||
                            !strcmp(a11_base_name(line), base))
                            return (void *)addr;
                    }
                    line = strtok(0, "\n");
                }
            }
        }
    }
    return 0;
}

static void a11_maybe_jni_onload(const char *filename, void *h)
{
    void *sym;
    int rc;
    if (!filename || !h)
        return;
    if (!strstr(filename, "/app-lib/") && !strstr(filename, "/files/lib/"))
        return;
    if (!g_a11_java_vm)
        g_a11_java_vm = a11_read_java_vm();
    if (!g_a11_java_vm) {
        void *hl = dlopen("libart.so", RTLD_NOW);
        int (*gv)(void **, int, int *) = hl
            ? (int (*)(void **, int, int *))dlsym(hl,
                    "JNI_GetCreatedJavaVMs") : 0;
        if (gv) {
            void *vm = 0;
            int n = 0;
            gv(&vm, 1, &n);
            if (n > 0)
                g_a11_java_vm = vm;
        }
    }
    if (!g_a11_java_vm)
        return;
    sym = dlsym(h, "JNI_OnLoad");
    if (!sym) {
        char b[192];
        int n = snprintf(b, sizeof(b), "JNI_ONLOAD no symbol %s\n", filename);
        if (n > 0)
            write(2, b, (size_t)n);
        return;
    }
    rc = ((int (*)(void *, void *))sym)(g_a11_java_vm, 0);
    {
        char b[224];
        int n = snprintf(b, sizeof(b), "JNI_ONLOAD rc=%d %s\n", rc, filename);
        if (n > 0)
            write(2, b, (size_t)n);
    }
}

/* Bionic getrandom: QNX libc has no such export, and libtmessages/BoringSSL
 * aborts if entropy is unavailable.  Read QNX's /dev/random and fall back to
 * a process-local PRNG so the app can start. */
ssize_t getrandom(void *buf, size_t buflen, unsigned flags)
{
    int fd;
    ssize_t got;
    unsigned char *p = (unsigned char *)buf;
    size_t i;
    static unsigned state;
    (void)flags;
    if (!buf && buflen) {
        errno = EFAULT;
        return -1;
    }
    fd = open("/dev/random", O_RDONLY);
    if (fd < 0)
        fd = open("/dev/urandom", O_RDONLY);
    if (fd >= 0) {
        got = read(fd, buf, buflen);
        close(fd);
        if (got == (ssize_t)buflen)
            return got;
    }
    if (!state)
        state = (unsigned)time(0) ^ (unsigned)getpid() ^
                (unsigned)(unsigned long)buf;
    for (i = 0; i < buflen; i++) {
        state = state * 1103515245u + 12345u;
        p[i] = (unsigned char)(state >> 16);
    }
    return (ssize_t)buflen;
}

/* bionic getaddrinfo: QNX's libsocket has getaddrinfo, but its struct
 * addrinfo swaps ai_canonname/ai_addr and uses BSD sockaddrs (sa_len at
 * offset 0).  Convert both so libcore's JNI sees the bionic ABI. */
struct b_addrinfo {
    int ai_flags;
    int ai_family;
    int ai_socktype;
    int ai_protocol;
    unsigned ai_addrlen;
    struct sockaddr *ai_addr;
    char *ai_canonname;
    struct b_addrinfo *ai_next;
};
struct q_addrinfo {
    int ai_flags;
    int ai_family;
    int ai_socktype;
    int ai_protocol;
    unsigned ai_addrlen;
    char *ai_canonname;
    struct sockaddr *ai_addr;
    struct q_addrinfo *ai_next;
};

#define B_EAI_FAIL    4
#define B_EAI_MEMORY  10
#define B_EAI_SYSTEM  11

static int (*q_gai_fn)(const char *, const char *, const void *,
                       struct q_addrinfo **);
static void (*q_freeaddrinfo_fn)(struct q_addrinfo *);
static int g_gai_ready;

static int b_gai_init(void)
{
    void *h;
    if (g_gai_ready)
        return q_gai_fn != 0;
    g_gai_ready = 1;
    h = dlopen("libsocket.so.3", RTLD_NOW);
    if (!h)
        h = dlopen("libsocket", RTLD_NOW);
    if (h) {
        q_gai_fn = (int (*)(const char *, const char *, const void *,
                            struct q_addrinfo **))dlsym(h, "getaddrinfo");
        q_freeaddrinfo_fn = (void (*)(struct q_addrinfo *))
            dlsym(h, "freeaddrinfo");
    }
    return q_gai_fn != 0;
}

static struct sockaddr *b_conv_sockaddr2(const struct sockaddr *s,
                                         unsigned len)
{
    struct sockaddr *d;
    unsigned fam;
    if (!s || len < 2 || len > 128)
        return 0;
    d = (struct sockaddr *)calloc(1, 128);
    if (!d)
        return 0;
    fam = ((const unsigned char *)s)[1];
    ((unsigned char *)d)[0] = (unsigned char)(fam & 0xff);
    ((unsigned char *)d)[1] = 0;
    memcpy((unsigned char *)d + 2, (const unsigned char *)s + 2, len - 2);
    return d;
}

static void b_freeaddrinfo_list(struct b_addrinfo *p)
{
    while (p) {
        struct b_addrinfo *n = p->ai_next;
        free(p->ai_addr);
        free(p->ai_canonname);
        free(p);
        p = n;
    }
}

int a11_android_getaddrinfofornet(const char *node, const char *service,
                                  const struct b_addrinfo *hints,
                                  unsigned netid,
                                  struct b_addrinfo **res)
{
    struct q_addrinfo *qhead = 0, *qn;
    struct b_addrinfo *head = 0, **tail = &head;
    int rc;
    (void)netid;
    if (!res)
        return B_EAI_FAIL;
    *res = 0;
    if (!b_gai_init())
        return B_EAI_SYSTEM;
    rc = q_gai_fn(node, service, hints, &qhead);
    if (rc != 0)
        return rc;
    for (qn = qhead; qn; qn = qn->ai_next) {
        struct b_addrinfo *b =
            (struct b_addrinfo *)calloc(1, sizeof(*b));
        if (!b) {
            rc = B_EAI_MEMORY;
            break;
        }
        b->ai_flags = qn->ai_flags;
        b->ai_family = qn->ai_family;
        b->ai_socktype = qn->ai_socktype;
        b->ai_protocol = qn->ai_protocol;
        b->ai_addrlen = qn->ai_addrlen;
        if (qn->ai_addr)
            b->ai_addr = b_conv_sockaddr2(qn->ai_addr, qn->ai_addrlen);
        if (qn->ai_canonname)
            b->ai_canonname = strdup(qn->ai_canonname);
        *tail = b;
        tail = &b->ai_next;
    }
    if (q_freeaddrinfo_fn)
        q_freeaddrinfo_fn(qhead);
    if (rc != 0) {
        b_freeaddrinfo_list(head);
        return rc;
    }
    *res = head;
    return 0;
}

int android_getaddrinfofornet(const char *node, const char *service,
                              const struct b_addrinfo *hints,
                              unsigned netid, struct b_addrinfo **res)
{
    return a11_android_getaddrinfofornet(node, service, hints, netid, res);
}

int a11_android_getaddrinfofornetcontext(const char *node,
                                         const char *service,
                                         const struct b_addrinfo *hints,
                                         const void *context,
                                         struct b_addrinfo **res)
{
    (void)context;
    return a11_android_getaddrinfofornet(node, service, hints, 0, res);
}

int android_getaddrinfofornetcontext(const char *node, const char *service,
                                     const struct b_addrinfo *hints,
                                     const void *context,
                                     struct b_addrinfo **res)
{
    return a11_android_getaddrinfofornetcontext(node, service, hints,
                                                context, res);
}

int a11_getaddrinfo(const char *node, const char *service,
                    const struct b_addrinfo *hints,
                    struct b_addrinfo **res)
{
    return a11_android_getaddrinfofornet(node, service, hints, 0, res);
}

int getaddrinfo(const char *node, const char *service,
                const struct b_addrinfo *hints, struct b_addrinfo **res)
{
    return a11_android_getaddrinfofornet(node, service, hints, 0, res);
}

void freeaddrinfo(struct b_addrinfo *p)
{
    b_freeaddrinfo_list(p);
}

void a11_freeaddrinfo(struct b_addrinfo *p)
{
    b_freeaddrinfo_list(p);
}

/* bionic getifaddrs: QNX's libsocket returns the same struct ifaddrs layout,
 * but BSD sockaddrs (sa_len, sa_family) instead of Linux (sa_family).  Convert
 * each sockaddr so libcore's Linux.getifaddrs sees the bionic ABI. */
struct b_ifaddrs {
    struct b_ifaddrs *ifa_next;
    char *ifa_name;
    unsigned ifa_flags;
    struct sockaddr *ifa_addr;
    struct sockaddr *ifa_netmask;
    struct sockaddr *ifa_dstaddr;
    void *ifa_data;
};

static int (*q_getifaddrs)(struct b_ifaddrs **);
static void (*q_freeifaddrs)(struct b_ifaddrs *);

static int q_ifaddrs_init(void)
{
    void *h;
    if (q_getifaddrs)
        return 1;
    h = dlopen("libsocket.so.3", RTLD_NOW);
    if (!h)
        h = dlopen("libsocket", RTLD_NOW);
    if (!h)
        return 0;
    q_getifaddrs = (int (*)(struct b_ifaddrs **))dlsym(h, "getifaddrs");
    q_freeifaddrs = (void (*)(struct b_ifaddrs *))dlsym(h, "freeifaddrs");
    return q_getifaddrs != 0;
}

static struct sockaddr *b_conv_sockaddr(const struct sockaddr *s)
{
    struct sockaddr *d;
    unsigned len, fam;
    if (!s)
        return 0;
    d = (struct sockaddr *)calloc(1, 32);
    if (!d)
        return 0;
    fam = ((const unsigned char *)s)[1];
    ((unsigned char *)d)[0] = (unsigned char)(fam & 0xff);
    ((unsigned char *)d)[1] = 0;
    len = ((const unsigned char *)s)[0];
    if (len > 2 && len <= 32)
        memcpy((unsigned char *)d + 2, (const unsigned char *)s + 2,
               len - 2);
    return d;
}

int b11_getifaddrs(struct b_ifaddrs **out)
{
    struct b_ifaddrs *qhead = 0, *qn;
    struct b_ifaddrs *head = 0, **tail = &head;
    if (!out) {
        errno = EFAULT;
        return -1;
    }
    if (!q_ifaddrs_init()) {
        errno = ENOSYS;
        return -1;
    }
    if (q_getifaddrs(&qhead) != 0)
        return -1;
    for (qn = qhead; qn; qn = qn->ifa_next) {
        struct b_ifaddrs *b = (struct b_ifaddrs *)calloc(1, sizeof(*b));
        if (!b)
            break;
        b->ifa_name = qn->ifa_name ? strdup(qn->ifa_name) : 0;
        b->ifa_flags = qn->ifa_flags;
        b->ifa_addr = b_conv_sockaddr(qn->ifa_addr);
        b->ifa_netmask = b_conv_sockaddr(qn->ifa_netmask);
        b->ifa_dstaddr = b_conv_sockaddr(qn->ifa_dstaddr);
        b->ifa_data = 0;
        *tail = b;
        tail = &b->ifa_next;
    }
    if (q_freeifaddrs)
        q_freeifaddrs(qhead);
    *out = head;
    return 0;
}

void b11_freeifaddrs(struct b_ifaddrs *p)
{
    while (p) {
        struct b_ifaddrs *n = p->ifa_next;
        free(p->ifa_name);
        free(p->ifa_addr);
        free(p->ifa_netmask);
        free(p->ifa_dstaddr);
        free(p);
        p = n;
    }
}

__attribute__((naked)) int getifaddrs(struct b_ifaddrs **out)
{
    __asm__ __volatile__(
        "mov r1, #0\n\t"
        "str r1, [r0]\n\t"
        "mov r0, #0\n\t"
        "bx lr\n\t");
}

__attribute__((naked)) void freeifaddrs(struct b_ifaddrs *p)
{
    __asm__ __volatile__("bx lr\n\t");
}

static char *g_abort_msg;

void android_set_abort_message(const char *msg)
{
    char *copy = 0;
    if (msg) {
        size_t n = strlen(msg) + 1;
        copy = (char *)malloc(n);
        if (copy)
            memcpy(copy, msg, n);
    }
    free(g_abort_msg);
    g_abort_msg = copy;
    {
        char b[320];
        int k = snprintf(b, sizeof(b), "ANDROIDABORTMSG %s\n",
                         msg ? msg : "(null)");
        if (k > 0)
            write(2, b, (size_t)k);
    }
}

const char *android_get_abort_message(void)
{
    return g_abort_msg;
}

unsigned long getauxval(unsigned long type)
{
    /* Bionic auxv types used by Android libraries.  The device is a
     * Cortex-A7 (ARMv7 + NEON + VFPv4), so report a matching HWCAP. */
    switch (type) {
    case 6:   return 4096;                 /* AT_PAGESZ */
    case 16:  return 0x000fb096UL;         /* AT_HWCAP */
    case 17:  return 100;                  /* AT_CLKTCK */
    case 23:  return 0;                    /* AT_SECURE */
    case 25:  return 0;                    /* AT_RANDOM (unused) */
    default:  return 0;
    }
}

/* Bionic vasprintf, called by libc++'s verbose-abort path.  QNX libc has no
 * vasprintf export (the shim slot classified it as glue), so build it from
 * vsnprintf.  The va_list ABI is the ARM EABI one in both runtimes. */
int vasprintf(char **strp, const char *fmt, va_list ap)
{
    va_list ap2;
    int n;
    char *buf;
    if (!strp || !fmt)
        return -1;
    va_copy(ap2, ap);
    n = vsnprintf(0, 0, fmt, ap2);
    va_end(ap2);
    if (n < 0) {
        *strp = 0;
        return -1;
    }
    buf = (char *)malloc((size_t)n + 1);
    if (!buf) {
        *strp = 0;
        return -1;
    }
    if (vsnprintf(buf, (size_t)n + 1, fmt, ap) < 0) {
        free(buf);
        *strp = 0;
        return -1;
    }
    *strp = buf;
    return n;
}

/* bionic locale helper used by libc++/Telegram character conversion.
 * There is no equivalent in QNX libc; the WS1 shim slot would otherwise
 * fall through to the unimplemented-symbol spin stub.  The process runs
 * with the Android UTF-8 locale, so MB_CUR_MAX is 4. */
unsigned int __ctype_get_mb_cur_max(void)
{
    return 4;
}

/* ------------------------------------------------------------------
 * bionic <-> QNX pthread object emulation.
 *
 * bionic: pthread_mutex_t/cond_t/rwlock_t/once_t are 4 bytes.
 * QNX:    mutex 8, cond 8, rwlock 48, once 12.
 * The shim used to alias these straight to QNX, so QNX wrote past every
 * bionic object (heap corruption, then a single-thread MUTEX deadlock).
 *
 * Here the bionic 4-byte object stays untouched; a side table keyed by its
 * address holds the real QNX primitive.  The QNX functions are resolved from
 * libc.so.3 by dlsym so patching the shim's slots cannot recurse.
 * ------------------------------------------------------------------ */
typedef int (*q_mutex_init_fn)(pthread_mutex_t *, const pthread_mutexattr_t *);
typedef int (*q_mutex_lock_fn)(pthread_mutex_t *);
typedef int (*q_mutex_trylock_fn)(pthread_mutex_t *);
typedef int (*q_mutex_unlock_fn)(pthread_mutex_t *);
typedef int (*q_mutex_destroy_fn)(pthread_mutex_t *);
typedef int (*q_cond_init_fn)(pthread_cond_t *, const pthread_condattr_t *);
typedef int (*q_cond_wait_fn)(pthread_cond_t *, pthread_mutex_t *);
typedef int (*q_cond_timedwait_fn)(pthread_cond_t *, pthread_mutex_t *, const struct timespec *);
typedef int (*q_cond_signal_fn)(pthread_cond_t *);
typedef int (*q_cond_broadcast_fn)(pthread_cond_t *);
typedef int (*q_cond_destroy_fn)(pthread_cond_t *);
typedef int (*q_rw_init_fn)(pthread_rwlock_t *, const pthread_rwlockattr_t *);
typedef int (*q_rw_rdlock_fn)(pthread_rwlock_t *);
typedef int (*q_rw_wrlock_fn)(pthread_rwlock_t *);
typedef int (*q_rw_unlock_fn)(pthread_rwlock_t *);
typedef int (*q_rw_destroy_fn)(pthread_rwlock_t *);

static q_mutex_init_fn q_mutex_init;
static q_mutex_lock_fn q_mutex_lock;
static q_mutex_trylock_fn q_mutex_trylock;
static q_mutex_unlock_fn q_mutex_unlock;
static q_mutex_destroy_fn q_mutex_destroy;
static int (*q_mutexattr_init)(pthread_mutexattr_t *);
static int (*q_mutexattr_settype)(pthread_mutexattr_t *, int);
static int (*q_mutexattr_destroy)(pthread_mutexattr_t *);
static q_cond_init_fn q_cond_init;
static q_cond_wait_fn q_cond_wait;
static q_cond_timedwait_fn q_cond_timedwait;
static q_cond_signal_fn q_cond_signal;
static q_cond_broadcast_fn q_cond_broadcast;
static q_cond_destroy_fn q_cond_destroy;
int a11_socketpair(int domain, int type, int protocol, int *sv);
int a11_connect(int fd, const void *addr, unsigned int len);
int a11_bind(int fd, const void *addr, unsigned int len);
ssize_t a11_getrandom(void *buf, size_t len, unsigned flags);
int a11_open_random_fd(int flags, int mode);
int a11_openat(int dirfd, const char *path, int flags, int mode);
int a11_open(const char *path, int flags, int mode);
ssize_t a11_read(int fd, void *buf, size_t n);
int a11_rand_fd_owned(int fd);
void a11_rand_fd_forget(int fd);
static int bq_open_flags(int f);
static q_rw_init_fn q_rw_init;
static q_rw_rdlock_fn q_rw_rdlock;
static q_rw_wrlock_fn q_rw_wrlock;
static q_rw_unlock_fn q_rw_unlock;
static q_rw_destroy_fn q_rw_destroy;
static int (*q_access)(const char *, int);
static int (*q_stat)(const char *, struct stat *);
static int (*q_lstat)(const char *, struct stat *);
static int (*q_fstat)(int, struct stat *);
static void *(*q_mmap64)(void *, size_t, int, int, int, off64_t);
static int (*q_mprotect)(void *, size_t, int);
static int (*q_cxa_atexit)(void (*)(void *), void *, void *);
static int (*q_gettid)(void);
static int (*q_ioctl)(int, unsigned long, void *);
static int (*q_fcntl)(int, int, long);
static int (*q_open)(const char *, int, int);
static long (*q_read)(int, void *, size_t);
static long (*q_write)(int, const void *, size_t);
static int (*q_close)(int);
static void *(*q_dlsym)(void *, const char *);
static int (*q_sigaction)(int, const struct sigaction *, struct sigaction *);
static int (*q_kill)(int, int);
static int (*q_killpg)(int, int);
static int (*q_getsockopt)(int, int, int, void *, socklen_t *);
static char *(*q_strerror)(int);
static int (*q_getsockname)(int, struct sockaddr *, socklen_t *);
static int (*q_getpeername)(int, struct sockaddr *, socklen_t *);
static int (*q_setsockopt)(int, int, int, const void *, socklen_t);
static int (*q_accept)(int, struct sockaddr *, socklen_t *);
static ssize_t (*q_send)(int, const void *, size_t, int);
static ssize_t (*q_recv)(int, void *, size_t, int);
static ssize_t (*q_sendmsg)(int, const struct msghdr *, int);
static ssize_t (*q_recvmsg)(int, struct msghdr *, int);
static int (*q_socket)(int, int, int);
static int (*q_bind)(int, const void *, unsigned int);
static int (*q_connect)(int, const void *, unsigned int);
static int (*q_socketpair)(int, int, int, int *);
static int (*q_posix_memalign)(void **, size_t, size_t);
static void *(*q_memalign)(size_t, size_t);
static void *(*q___tls)(void);

/* /proc isolation helper (defined with the other A11 guards below). */
static int a11_proc_denied(const char *path);

/* ---- MADV_DONTNEED semantics ----
 * The Android build of ART sets kMadviseZeroes=true: ZeroAndReleasePages()
 * and MemMap::MadviseDontNeedAndZero() skip their memset and rely on
 * madvise(MADV_DONTNEED) to make the pages read back as zero.  QNX treats
 * madvise as a hint and does not zero, so recycled region-space pages keep
 * stale bytes.  Class::InitializeClassVisitor() never initializes status_,
 * so the next class allocated in a recycled region can see garbage such as
 * an old string and fail CHECK_EQ(kNotReady, klass->GetStatus()).
 * Track anonymous mappings made through this shim and zero them on
 * MADV_DONTNEED; file-backed mappings are left untouched. */
#define A11_ANON_MAX 1024
static struct {
    unsigned long start, end;
} g_anon[A11_ANON_MAX];
static int g_anon_n;
static volatile int g_anon_lock;

static void anon_lock(void)
{
    while (__sync_lock_test_and_set(&g_anon_lock, 1))
        ;
}

static void anon_unlock(void)
{
    __sync_lock_release(&g_anon_lock);
}

static void anon_add(unsigned long start, size_t len)
{
    int i;
    if (!start || !len || start + len < start)
        return;
    anon_lock();
    for (i = 0; i < g_anon_n; i++) {
        if (g_anon[i].start == start && g_anon[i].end == start + len) {
            anon_unlock();
            return;
        }
    }
    if (g_anon_n < A11_ANON_MAX) {
        g_anon[g_anon_n].start = start;
        g_anon[g_anon_n].end = start + len;
        g_anon_n++;
    }
    anon_unlock();
}

static void anon_forget(unsigned long start, unsigned long end)
{
    int i;
    if (end <= start)
        return;
    anon_lock();
    for (i = 0; i < g_anon_n; i++) {
        if (g_anon[i].start < end && start < g_anon[i].end)
            g_anon[i].start = g_anon[i].end = 0;
    }
    anon_unlock();
}

/* True when every byte of [start,end) lies in some tracked anonymous map. */
static int anon_covered(unsigned long start, unsigned long end)
{
    unsigned long p = start;
    while (p < end) {
        unsigned long next = end;
        int i, found = 0;
        anon_lock();
        for (i = g_anon_n - 1; i >= 0; i--) {
            if (g_anon[i].start <= p && p < g_anon[i].end) {
                if (g_anon[i].end < next)
                    next = g_anon[i].end;
                found = 1;
                break;
            }
        }
        anon_unlock();
        if (!found)
            return 0;
        p = next;
    }
    return 1;
}

int a11_anon_contains(unsigned long start, unsigned long end)
{
    if (end <= start)
        return 0;
    return anon_covered(start, end);
}
/* QNX's struct dirent/dirent64 has d_namelen at offset 18 and d_name at 20;
 * bionic has d_type at 18 and d_name at 19. */
struct q_dirent64 {
    uint64_t d_ino;
    int64_t d_offset;
    int16_t d_reclen;
    int16_t d_namelen;
    char d_name[1];
};
struct b_dirent64 {
    uint64_t d_ino;
    int64_t d_off;
    uint16_t d_reclen;
    uint8_t d_type;
    char d_name[256];
};
static struct q_dirent64 *(*q_readdir64)(void *);
static void *(*q_opendir)(const char *);
static pthread_key_t g_dirent_key;
static int g_dirent_key_ready;
static pthread_mutex_t g_dirent_key_mu = PTHREAD_MUTEX_INITIALIZER;
static pthread_key_t g_tls_key;
static int g_tls_key_ready;
/* QNX's struct passwd has pw_age/pw_comment; bionic's does not. */
struct q_passwd {
    char *pw_name, *pw_passwd;
    unsigned pw_uid, pw_gid;
    char *pw_age, *pw_comment, *pw_gecos, *pw_dir, *pw_shell;
};
struct b_passwd {
    char *pw_name, *pw_passwd;
    unsigned pw_uid, pw_gid;
    char *pw_gecos, *pw_dir, *pw_shell;
};
static int (*q_getpwuid_r)(unsigned, struct q_passwd *, char *, size_t,
                           struct q_passwd **);
static int (*q_getpwnam_r)(const char *, struct q_passwd *, char *, size_t,
                           struct q_passwd **);
static int (*q_pthread_create)(unsigned *, const void *, void *(*)(void *), void *);
static int (*q_pthread_create_raw)(unsigned *, const void *,
                                   void *(*)(void *), void *);

void a11_set_raw_pthread_create(void *fn)
{
    q_pthread_create_raw = (int (*)(unsigned *, const void *,
                                    void *(*)(void *), void *))fn;
}
static int (*q_attr_init)(void *);
static int (*q_attr_setstack)(void *, void *, size_t);
static int (*q_attr_setstacksize)(void *, size_t);
static int (*q_attr_setguardsize)(void *, size_t);
static int (*q_attr_setdetachstate)(void *, int);
static int (*q_attr_setschedparam)(void *, const void *);

#define BSLOTS 2048

struct b_mutex { void *key; pthread_mutex_t q; int used; int owner; int depth; };
struct b_cond  { void *key; pthread_cond_t q;  int used; };
struct b_rw    { void *key; pthread_rwlock_t q; int used; };

static struct b_mutex b_mutexes[BSLOTS];
static struct b_cond  b_conds[BSLOTS];
static struct b_rw    b_rws[BSLOTS];
static volatile int b_table_lock;

static void b_lock_table(void)
{
    while (__sync_lock_test_and_set(&b_table_lock, 1))
        while (b_table_lock)
            ;
}

static void b_unlock_table(void)
{
    __sync_lock_release(&b_table_lock);
}

/* Create the QNX backing mutex for a Bionic mutex.  Recursion is emulated in
 * software (owner tid + depth), so the QNX mutex is always non-recursive. */
static int b_qnx_mutex_create(pthread_mutex_t *q)
{
    if (!q_mutex_init)
        return EINVAL;
    return q_mutex_init(q, 0);
}

static struct b_mutex *b_mutex_get(void *key, int create)
{
    int i, free_i = -1;
    struct b_mutex *e = 0;
    b_lock_table();
    for (i = 0; i < BSLOTS; i++) {
        if (b_mutexes[i].used && b_mutexes[i].key == key) {
            e = &b_mutexes[i];
            break;
        }
        if (!b_mutexes[i].used && free_i < 0)
            free_i = i;
    }
    if (!e && create && free_i >= 0) {
        e = &b_mutexes[free_i];
        e->key = key;
        e->used = 1;
        e->owner = 0;
        e->depth = 0;
        if (b_qnx_mutex_create(&e->q) != 0) {
            e->used = 0;
            e = 0;
        }
    }
    if (!e && create) {
        char mb[160];
        int mn = snprintf(mb, sizeof(mb),
                          "BMUTEXFAIL key=%p free=%d qinit=%p\n",
                          key, free_i, (void *)q_mutex_init);
        if (mn > 0)
            write(2, mb, (size_t)mn);
    }
    b_unlock_table();
    return e;
}

static struct b_cond *b_cond_get(void *key, int create)
{
    int i, free_i = -1;
    struct b_cond *e = 0;
    b_lock_table();
    for (i = 0; i < BSLOTS; i++) {
        if (b_conds[i].used && b_conds[i].key == key) {
            e = &b_conds[i];
            break;
        }
        if (!b_conds[i].used && free_i < 0)
            free_i = i;
    }
    if (!e && create && free_i >= 0) {
        e = &b_conds[free_i];
        e->key = key;
        e->used = 1;
        if (q_cond_init && q_cond_init(&e->q, 0) != 0) {
            e->used = 0;
            e = 0;
        }
    }
    b_unlock_table();
    return e;
}

static struct b_rw *b_rw_get(void *key, int create)
{
    int i, free_i = -1;
    struct b_rw *e = 0;
    b_lock_table();
    for (i = 0; i < BSLOTS; i++) {
        if (b_rws[i].used && b_rws[i].key == key) {
            e = &b_rws[i];
            break;
        }
        if (!b_rws[i].used && free_i < 0)
            free_i = i;
    }
    if (!e && create && free_i >= 0) {
        e = &b_rws[free_i];
        e->key = key;
        e->used = 1;
        if (q_rw_init && q_rw_init(&e->q, 0) != 0) {
            e->used = 0;
            e = 0;
        }
    }
    b_unlock_table();
    return e;
}

/* Exported for the probe's Bionic pthread interposer: QNX-format mutexes
 * must still use the real QNX implementation. */
void *a11_qnx_pthread(const char *name)
{
    if (!name)
        return 0;
    if (!strcmp(name, "pthread_mutex_lock"))
        return (void *)q_mutex_lock;
    if (!strcmp(name, "pthread_mutex_unlock"))
        return (void *)q_mutex_unlock;
    if (!strcmp(name, "pthread_mutex_trylock"))
        return (void *)q_mutex_trylock;
    if (!strcmp(name, "pthread_mutex_init"))
        return (void *)q_mutex_init;
    if (!strcmp(name, "pthread_mutex_destroy"))
        return (void *)q_mutex_destroy;
    if (!strcmp(name, "pthread_cond_wait"))
        return (void *)q_cond_wait;
    if (!strcmp(name, "pthread_cond_timedwait"))
        return (void *)q_cond_timedwait;
    if (!strcmp(name, "pthread_cond_signal"))
        return (void *)q_cond_signal;
    if (!strcmp(name, "pthread_cond_broadcast"))
        return (void *)q_cond_broadcast;
    return 0;
}

extern void *a11_qnx_real(const char *name);

__attribute__((constructor))
static void b_pthread_init(void)
{
    void *h = dlopen("libc.so.3", RTLD_NOW);
    /* The probe interposes the Bionic pthread symbols, so dlsym() by name
     * would resolve back to the interposer.  Use the probe's offset-based
     * resolver for the real QNX implementations. */
    q_mutex_init = (q_mutex_init_fn)a11_qnx_real("pthread_mutex_init");
    q_mutex_lock = (q_mutex_lock_fn)a11_qnx_real("pthread_mutex_lock");
    q_mutex_trylock = (q_mutex_trylock_fn)a11_qnx_real("pthread_mutex_trylock");
    q_mutex_unlock = (q_mutex_unlock_fn)a11_qnx_real("pthread_mutex_unlock");
    q_mutex_destroy = (q_mutex_destroy_fn)a11_qnx_real("pthread_mutex_destroy");
    q_mutexattr_init = (int (*)(pthread_mutexattr_t *))
        a11_qnx_real("pthread_mutexattr_init");
    q_mutexattr_settype = (int (*)(pthread_mutexattr_t *, int))
        a11_qnx_real("pthread_mutexattr_settype");
    q_mutexattr_destroy = (int (*)(pthread_mutexattr_t *))
        a11_qnx_real("pthread_mutexattr_destroy");
    {
        char qb[160];
        int qn = snprintf(qb, sizeof(qb),
                          "QPTHREAD init=%p lock=%p unlock=%p\n",
                          (void *)q_mutex_init, (void *)q_mutex_lock,
                          (void *)q_mutex_unlock);
        if (qn > 0)
            write(2, qb, (size_t)qn);
    }
    q_cond_init = (q_cond_init_fn)a11_qnx_real("pthread_cond_init");
    q_cond_wait = (q_cond_wait_fn)a11_qnx_real("pthread_cond_wait");
    q_cond_timedwait = (q_cond_timedwait_fn)a11_qnx_real(
            "pthread_cond_timedwait");
    q_cond_signal = (q_cond_signal_fn)a11_qnx_real("pthread_cond_signal");
    q_cond_broadcast = (q_cond_broadcast_fn)a11_qnx_real(
            "pthread_cond_broadcast");
    q_cond_destroy = (q_cond_destroy_fn)a11_qnx_real("pthread_cond_destroy");
    q_rw_init = (q_rw_init_fn)a11_qnx_real("pthread_rwlock_init");
    q_rw_rdlock = (q_rw_rdlock_fn)a11_qnx_real("pthread_rwlock_rdlock");
    q_rw_wrlock = (q_rw_wrlock_fn)a11_qnx_real("pthread_rwlock_wrlock");
    q_rw_unlock = (q_rw_unlock_fn)a11_qnx_real("pthread_rwlock_unlock");
    q_rw_destroy = (q_rw_destroy_fn)a11_qnx_real("pthread_rwlock_destroy");
    if (!h)
        return;
    q_access = (int (*)(const char *, int))dlsym(h, "access");
    q_stat = (int (*)(const char *, struct stat *))dlsym(h, "stat");
    q_lstat = (int (*)(const char *, struct stat *))dlsym(h, "lstat");
    q_fstat = (int (*)(int, struct stat *))dlsym(h, "fstat");
    q_mmap64 = (void *(*)(void *, size_t, int, int, int, off64_t))dlsym(h, "mmap64");
    q_mprotect = (int (*)(void *, size_t, int))dlsym(h, "mprotect");
    q_cxa_atexit = (int (*)(void (*)(void *), void *, void *))dlsym(h, "__cxa_atexit");
    q_gettid = (int (*)(void))dlsym(h, "gettid");
    q_ioctl = (int (*)(int, unsigned long, void *))dlsym(h, "ioctl");
    q_fcntl = (int (*)(int, int, long))dlsym(h, "fcntl");
    q_open = (int (*)(const char *, int, int))dlsym(h, "open");
    q_read = (long (*)(int, void *, size_t))dlsym(h, "read");
    q_write = (long (*)(int, const void *, size_t))dlsym(h, "write");
    q_close = (int (*)(int))dlsym(h, "close");
    q_dlsym = (void *(*)(void *, const char *))dlsym(h, "dlsym");
    q_sigaction = (int (*)(int, const struct sigaction *, struct sigaction *))dlsym(h, "sigaction");
    q_kill = (int (*)(int, int))dlsym(h, "kill");
    q_killpg = (int (*)(int, int))dlsym(h, "killpg");
    q___tls = (void *(*)(void))dlsym(h, "__tls");
    q_opendir = (void *(*)(const char *))dlsym(h, "opendir");
    q_readdir64 = (struct q_dirent64 *(*)(void *))dlsym(h, "readdir64");
    if (!q_readdir64)
        q_readdir64 = (struct q_dirent64 *(*)(void *))dlsym(h, "readdir");
    q_strerror = (char *(*)(int))dlsym(h, "strerror");
    /* Socket entry points must come from the real QNX socket library: asking
     * libc.so.3 can hand back the bionic shim's own trampoline, which then
     * re-enters this shim recursively. */
    {
        void *hs = dlopen("/proc/boot/libsocket.so.3", RTLD_NOW);
        if (hs) {
            q_getsockopt = (int (*)(int, int, int, void *, socklen_t *))
                               dlsym(hs, "getsockopt");
            q_setsockopt = (int (*)(int, int, int, const void *, socklen_t))
                               dlsym(hs, "setsockopt");
            q_getsockname = (int (*)(int, struct sockaddr *, socklen_t *))
                                dlsym(hs, "getsockname");
            q_getpeername = (int (*)(int, struct sockaddr *, socklen_t *))
                                dlsym(hs, "getpeername");
            /* libcore's accept() is not in the ws1 shim's QNX symbol set;
             * without this the zygote select loop hits the permanent
             * unimplemented-symbol spin stub and never forks an app. */
            q_accept = (int (*)(int, struct sockaddr *, socklen_t *))
                           dlsym(hs, "accept");
            q_send = (ssize_t (*)(int, const void *, size_t, int))
                         dlsym(hs, "send");
            q_recv = (ssize_t (*)(int, void *, size_t, int))
                         dlsym(hs, "recv");
            q_sendmsg = (ssize_t (*)(int, const struct msghdr *, int))
                            dlsym(hs, "sendmsg");
            q_recvmsg = (ssize_t (*)(int, struct msghdr *, int))
                            dlsym(hs, "recvmsg");
        }
    }
    if (!q_getsockopt)
        q_getsockopt = (int (*)(int, int, int, void *, socklen_t *))
                           dlsym(h, "getsockopt");
    if (!q_setsockopt)
        q_setsockopt = (int (*)(int, int, int, const void *, socklen_t))
                           dlsym(h, "setsockopt");
    if (!q_getsockname)
        q_getsockname = (int (*)(int, struct sockaddr *, socklen_t *))
                            dlsym(h, "getsockname");
    if (!q_getpeername)
        q_getpeername = (int (*)(int, struct sockaddr *, socklen_t *))
                            dlsym(h, "getpeername");
    if (!q_accept)
        q_accept = (int (*)(int, struct sockaddr *, socklen_t *))
                       dlsym(h, "accept");
    if (!q_send)
        q_send = (ssize_t (*)(int, const void *, size_t, int))
                     dlsym(h, "send");
    if (!q_recv)
        q_recv = (ssize_t (*)(int, void *, size_t, int))
                     dlsym(h, "recv");
    if (!q_sendmsg)
        q_sendmsg = (ssize_t (*)(int, const struct msghdr *, int))
                        dlsym(h, "sendmsg");
    if (!q_recvmsg)
        q_recvmsg = (ssize_t (*)(int, struct msghdr *, int))
                        dlsym(h, "recvmsg");
    q_getpwuid_r = (int (*)(unsigned, struct q_passwd *, char *, size_t,
                            struct q_passwd **))dlsym(h, "getpwuid_r");
    q_getpwnam_r = (int (*)(const char *, struct q_passwd *, char *, size_t,
                            struct q_passwd **))dlsym(h, "getpwnam_r");
    /* QNX libc has no posix_memalign/aligned_alloc; dlsym would return the
     * shim's own symbol and recurse.  memalign is real QNX and its memory is
     * free()-compatible, so build the bionic entry points on top of it. */
    q_memalign = (void *(*)(size_t, size_t))dlsym(h, "memalign");
    q_posix_memalign = 0;
    q_pthread_create = (int (*)(unsigned *, const void *, void *(*)(void *), void *))dlsym(h, "pthread_create");
    q_attr_init = (int (*)(void *))dlsym(h, "pthread_attr_init");
    q_attr_setstack = (int (*)(void *, void *, size_t))dlsym(h, "pthread_attr_setstack");
    q_attr_setstacksize = (int (*)(void *, size_t))dlsym(h, "pthread_attr_setstacksize");
    q_attr_setguardsize = (int (*)(void *, size_t))dlsym(h, "pthread_attr_setguardsize");
    q_attr_setdetachstate = (int (*)(void *, int))dlsym(h, "pthread_attr_setdetachstate");
    q_attr_setschedparam = (int (*)(void *, const void *))dlsym(h, "pthread_attr_setschedparam");
    {
        char ab[224];
        int an = snprintf(ab, sizeof(ab),
                          "QATTR init=%p setstack=%p setssz=%p pcreate=%p\n",
                          (void *)q_attr_init, (void *)q_attr_setstack,
                          (void *)q_attr_setstacksize,
                          (void *)q_pthread_create);
        if (an > 0)
            write(2, ab, (size_t)an);
    }
    {
        void *hs = dlopen("libsocket.so.3", RTLD_NOW);
        if (hs) {
            q_socket = (int (*)(int, int, int))dlsym(hs, "socket");
            q_bind = (int (*)(int, const void *, unsigned int))dlsym(hs, "bind");
            q_connect = (int (*)(int, const void *, unsigned int))dlsym(hs, "connect");
            q_socketpair = (int (*)(int, int, int, int *))dlsym(hs, "socketpair");
            if (!q_accept)
                q_accept = (int (*)(int, struct sockaddr *, socklen_t *))
                               dlsym(hs, "accept");
            if (!q_send)
                q_send = (ssize_t (*)(int, const void *, size_t, int))
                             dlsym(hs, "send");
            if (!q_recv)
                q_recv = (ssize_t (*)(int, void *, size_t, int))
                             dlsym(hs, "recv");
            if (!q_sendmsg)
                q_sendmsg = (ssize_t (*)(int, const struct msghdr *, int))
                                dlsym(hs, "sendmsg");
            if (!q_recvmsg)
                q_recvmsg = (ssize_t (*)(int, struct msghdr *, int))
                                dlsym(hs, "recvmsg");
        }
    }
}

/* Bionic's pthread_mutexattr_t / pthread_condattr_t are 4-byte objects;
 * QNX's are struct _sync_attr (larger).  If these calls reach QNX libc
 * directly, the QNX init writes past the caller's 4-byte stack slot and
 * destroys the adjacent stack canary (observed in libsqlite.so during
 * SettingsProvider DB creation).  Keep them entirely inside the bionic
 * layout; a11_pthread_mutex_init ignores the attr anyway. */
int a11_pthread_mutexattr_init(void *a)
{
    if (!a)
        return EINVAL;
    *(volatile unsigned int *)a = 0;
    return 0;
}

int a11_pthread_mutexattr_destroy(void *a)
{
    (void)a;
    return 0;
}

int a11_pthread_mutexattr_settype(void *a, int type)
{
    if (!a || type < 0 || type > 2)
        return EINVAL;
    *(volatile unsigned int *)a =
        (*(volatile unsigned int *)a & ~3u) | (unsigned)type;
    return 0;
}

int a11_pthread_mutexattr_gettype(const void *a, int *type)
{
    if (!a || !type)
        return EINVAL;
    *type = (int)(*(const volatile unsigned int *)a & 3u);
    return 0;
}

int a11_pthread_mutexattr_setpshared(void *a, int pshared)
{
    if (!a || pshared != 0)
        return EINVAL;
    return 0;
}

int a11_pthread_mutexattr_getpshared(const void *a, int *pshared)
{
    if (!a || !pshared)
        return EINVAL;
    *pshared = 0;
    return 0;
}

int a11_pthread_condattr_init(void *a)
{
    if (!a)
        return EINVAL;
    *(volatile unsigned int *)a = 0;
    return 0;
}

int a11_pthread_condattr_destroy(void *a)
{
    (void)a;
    return 0;
}

int a11_pthread_condattr_setclock(void *a, int clock)
{
    if (!a)
        return EINVAL;
    *(volatile unsigned int *)a =
        (*(volatile unsigned int *)a & ~3u) | ((unsigned)clock & 3u);
    return 0;
}

int a11_pthread_condattr_getclock(const void *a, int *clock)
{
    if (!a || !clock)
        return EINVAL;
    *clock = (int)(*(const volatile unsigned int *)a & 3u);
    return 0;
}

int a11_pthread_condattr_setpshared(void *a, int pshared)
{
    if (!a || pshared != 0)
        return EINVAL;
    return 0;
}

int a11_pthread_rwlockattr_init(void *a)
{
    if (!a)
        return EINVAL;
    *(volatile unsigned int *)a = 0;
    return 0;
}

int a11_pthread_rwlockattr_destroy(void *a)
{
    (void)a;
    return 0;
}

int a11_pthread_rwlockattr_setpshared(void *a, int pshared)
{
    if (!a || pshared != 0)
        return EINVAL;
    return 0;
}

int a11_pthread_mutex_init(void *m, const void *attr)
{
    struct b_mutex *e = b_mutex_get(m, 1);
    (void)attr;
    if (!e) {
        char mb[128];
        int mn = snprintf(mb, sizeof(mb),
                          "PMUTEXINIT fail m=%p attr=%p\n", m, attr);
        if (mn > 0)
            write(2, mb, (size_t)mn);
        return ENOMEM;
    }
    /* Recursion is emulated in software (owner + depth); the QNX backing
     * mutex stays non-recursive.  This also covers statically-initialised
     * recursive Bionic mutexes without reading their (possibly unmapped)
     * storage. */
    *(volatile int *)m = 1;
    return 0;
}

extern int a11_maps_lookup(unsigned long addr, char *out, unsigned n);

int a11_pthread_mutex_lock(void *m)
{
    struct b_mutex *e = b_mutex_get(m, 1);
    int me = q_gettid ? q_gettid() : (int)pthread_self();
    int r;
    if (!e)
        return EINVAL;
    b_lock_table();
    if (e->owner == me) {           /* recursive re-entry */
        e->depth++;
        b_unlock_table();
        return 0;
    }
    b_unlock_table();
    r = q_mutex_lock ? q_mutex_lock(&e->q) : EINVAL;
    if (r == 0) {
        b_lock_table();
        e->owner = me;
        e->depth = 1;
        b_unlock_table();
    } else {
        char mb[96];
        int mn = snprintf(mb, sizeof(mb), "MUTEXFAIL lock r=%d m=%p\n",
                          r, m);
        if (mn > 0)
            write(2, mb, (size_t)mn);
    }
    return r;
}

int a11_pthread_mutex_trylock(void *m)
{
    struct b_mutex *e = b_mutex_get(m, 1);
    int me = q_gettid ? q_gettid() : (int)pthread_self();
    int r;
    if (!e)
        return EINVAL;
    b_lock_table();
    if (e->owner == me) {
        e->depth++;
        b_unlock_table();
        return 0;
    }
    b_unlock_table();
    r = (e && q_mutex_trylock) ? q_mutex_trylock(&e->q) : EINVAL;
    if (r == 0) {
        b_lock_table();
        e->owner = me;
        e->depth = 1;
        b_unlock_table();
    }
    return r;
}

int a11_pthread_mutex_unlock(void *m)
{
    struct b_mutex *e = b_mutex_get(m, 0);
    int me = q_gettid ? q_gettid() : (int)pthread_self();
    if (!e)
        return EINVAL;
    b_lock_table();
    if (e->owner != me) {
        b_unlock_table();
        {
            char mb[96];
            int mn = snprintf(mb, sizeof(mb),
                              "MUTEXFAIL unlock owner=%d me=%d m=%p\n",
                              e->owner, me, m);
            if (mn > 0)
                write(2, mb, (size_t)mn);
        }
        return EPERM;
    }
    if (--e->depth > 0) {
        b_unlock_table();
        return 0;
    }
    e->owner = 0;
    b_unlock_table();
    {
        int r = q_mutex_unlock ? q_mutex_unlock(&e->q) : EINVAL;
        if (r != 0) {
            char mb[128];
            int mn = snprintf(mb, sizeof(mb),
                              "MUTEXFAIL qunlock r=%d m=%p me=%d\n",
                              r, m, me);
            if (mn > 0)
                write(2, mb, (size_t)mn);
        }
        return r;
    }
}

int a11_pthread_mutex_destroy(void *m)
{
    struct b_mutex *e = b_mutex_get(m, 0);
    if (e) {
        if (q_mutex_destroy)
            q_mutex_destroy(&e->q);
        b_lock_table();
        e->used = 0;
        e->key = 0;
        e->owner = 0;
        e->depth = 0;
        b_unlock_table();
    }
    return 0;
}

/* Serialize ClassLinker::DefineClass across threads.  A duplicate class
 * definition racing on the same dex cache object otherwise trips
 * CHECK(ClassStatus::kNotReady == klass->GetStatus()) and, under this
 * pthread emulation, can also hand a bogus Monitor to Monitor::Lock. */
static pthread_mutex_t g_dc_guard = PTHREAD_MUTEX_INITIALIZER;
static pthread_mutex_t g_dc_mu = PTHREAD_MUTEX_INITIALIZER;
static int g_dc_owner;
static int g_dc_depth;

void a11_defineclass_lock(void)
{
    int me = q_gettid ? q_gettid() : (int)pthread_self();
    pthread_mutex_lock(&g_dc_guard);
    if (g_dc_owner == me) {
        g_dc_depth++;
        pthread_mutex_unlock(&g_dc_guard);
        return;
    }
    pthread_mutex_unlock(&g_dc_guard);
    pthread_mutex_lock(&g_dc_mu);
    pthread_mutex_lock(&g_dc_guard);
    g_dc_owner = me;
    g_dc_depth = 1;
    pthread_mutex_unlock(&g_dc_guard);
}

void a11_defineclass_unlock(void)
{
    int me = q_gettid ? q_gettid() : (int)pthread_self();
    pthread_mutex_lock(&g_dc_guard);
    if (g_dc_owner == me && --g_dc_depth == 0) {
        g_dc_owner = 0;
        pthread_mutex_unlock(&g_dc_guard);
        pthread_mutex_unlock(&g_dc_mu);
        return;
    }
    pthread_mutex_unlock(&g_dc_guard);
}

/* Called in the forked child before any A11 library runs.  The parent was
 * multi-threaded; mutexes owned by vanished threads would otherwise deadlock
 * the child forever.  The child is single-threaded, so reclaim them. */
void a11_after_fork(void)
{
    int i, me, reset = 0, freed = 0;
    char b[96];
    int n;
    b_table_lock = 0;
    pthread_mutex_init(&g_dc_guard, 0);
    pthread_mutex_init(&g_dc_mu, 0);
    g_dc_owner = 0;
    g_dc_depth = 0;
    {
        void *oldtls = 0;
        if (g_tls_key_ready)
            oldtls = pthread_getspecific(g_tls_key);
        if (g_tls_key_ready)
            pthread_key_delete(g_tls_key);
        g_tls_key_ready = 0;
        if (pthread_key_create(&g_tls_key, 0) == 0) {
            g_tls_key_ready = 1;
            if (oldtls)
                pthread_setspecific(g_tls_key, oldtls);
        } else {
            write(2, "AFTERFORK: tls key failed\n", 26);
        }
        g_dirent_key_ready = 0;
    }
    me = q_gettid ? q_gettid() : 0;
    for (i = 0; i < BSLOTS; i++) {
        if (!b_mutexes[i].used)
            continue;
        if (b_mutexes[i].owner && b_mutexes[i].owner == me)
            continue;
        if (q_mutex_trylock && q_mutex_trylock(&b_mutexes[i].q) == 0) {
            if (q_mutex_unlock)
                q_mutex_unlock(&b_mutexes[i].q);
            b_mutexes[i].owner = 0;
            freed++;
            continue;
        }
        if (q_mutex_destroy)
            q_mutex_destroy(&b_mutexes[i].q);
        memset(&b_mutexes[i].q, 0, sizeof(b_mutexes[i].q));
        if (!q_mutex_init || q_mutex_init(&b_mutexes[i].q, 0) != 0)
            b_mutexes[i].used = 0;
        b_mutexes[i].owner = 0;
        reset++;
    }
    for (i = 0; i < BSLOTS; i++) {
        if (b_conds[i].used) {
            if (q_cond_destroy)
                q_cond_destroy(&b_conds[i].q);
            memset(&b_conds[i].q, 0, sizeof(b_conds[i].q));
            if (q_cond_init)
                q_cond_init(&b_conds[i].q, 0);
        }
        if (b_rws[i].used) {
            if (q_rw_destroy)
                q_rw_destroy(&b_rws[i].q);
            memset(&b_rws[i].q, 0, sizeof(b_rws[i].q));
            if (q_rw_init)
                q_rw_init(&b_rws[i].q, 0);
        }
    }
    n = snprintf(b, sizeof(b), "AFTERFORK me=%d reset=%d freed=%d\n",
                 me, reset, freed);
    if (n > 0)
        write(2, b, (size_t)n);
}

int a11_pthread_cond_init(void *c, const void *attr)
{
    (void)attr;
    return b_cond_get(c, 1) ? 0 : ENOMEM;
}

int a11_pthread_cond_wait(void *c, void *m)
{
    struct b_cond *ce = b_cond_get(c, 1);
    struct b_mutex *me = b_mutex_get(m, 1);
    return (ce && me && q_cond_wait) ? q_cond_wait(&ce->q, &me->q) : EINVAL;
}

int a11_pthread_cond_timedwait(void *c, void *m, const struct timespec *ts)
{
    struct b_cond *ce = b_cond_get(c, 1);
    struct b_mutex *me = b_mutex_get(m, 1);
    return (ce && me && q_cond_timedwait) ? q_cond_timedwait(&ce->q, &me->q, ts) : EINVAL;
}

int a11_pthread_cond_signal(void *c)
{
    struct b_cond *e = b_cond_get(c, 1);
    return (e && q_cond_signal) ? q_cond_signal(&e->q) : EINVAL;
}

int a11_pthread_cond_broadcast(void *c)
{
    struct b_cond *e = b_cond_get(c, 1);
    return (e && q_cond_broadcast) ? q_cond_broadcast(&e->q) : EINVAL;
}

int a11_pthread_cond_destroy(void *c)
{
    struct b_cond *e = b_cond_get(c, 0);
    if (e) {
        if (q_cond_destroy)
            q_cond_destroy(&e->q);
        b_lock_table();
        e->used = 0;
        e->key = 0;
        b_unlock_table();
    }
    return 0;
}

int a11_pthread_rwlock_init(void *l, const void *attr)
{
    (void)attr;
    return b_rw_get(l, 1) ? 0 : ENOMEM;
}

int a11_pthread_rwlock_rdlock(void *l)
{
    struct b_rw *e = b_rw_get(l, 1);
    return (e && q_rw_rdlock) ? q_rw_rdlock(&e->q) : EINVAL;
}

int a11_pthread_rwlock_wrlock(void *l)
{
    struct b_rw *e = b_rw_get(l, 1);
    return (e && q_rw_wrlock) ? q_rw_wrlock(&e->q) : EINVAL;
}

int a11_pthread_rwlock_unlock(void *l)
{
    struct b_rw *e = b_rw_get(l, 0);
    return (e && q_rw_unlock) ? q_rw_unlock(&e->q) : EINVAL;
}

int a11_pthread_rwlock_destroy(void *l)
{
    struct b_rw *e = b_rw_get(l, 0);
    if (e) {
        if (q_rw_destroy)
            q_rw_destroy(&e->q);
        b_lock_table();
        e->used = 0;
        e->key = 0;
        b_unlock_table();
    }
    return 0;
}

/* bionic pthread_once_t is a single int: 0 = init, 1 = running, 2 = done. */
int a11_pthread_once(volatile int *once, void (*init_routine)(void))
{
    if (*once == 2)
        return 0;
    if (__sync_bool_compare_and_swap((int *)once, 0, 1)) {
        init_routine();
        __sync_lock_test_and_set((int *)once, 2);
        return 0;
    }
    while (*once != 2)
        ;
    return 0;
}

static void *q_cxa_throw_p;
static void *q_cxa_rethrow_p;
static void *q_cxa_pure_p;

static void cxa_init(void)
{
    void *h;
    if (q_cxa_throw_p)
        return;
    h = dlopen("libc++.so", RTLD_NOW);
    if (h) {
        q_cxa_throw_p = dlsym(h, "__cxa_throw");
        q_cxa_rethrow_p = dlsym(h, "__cxa_rethrow");
        q_cxa_pure_p = dlsym(h, "__cxa_pure_virtual");
    }
}

void a11___cxa_throw(void *obj, void *tinfo, void (*dest)(void *))
{
    const char *nm = tinfo ? *(const char **)((char *)tinfo + 4) : 0;
    char b[288];
    int n = snprintf(b, sizeof(b), "CXATHROW obj=%p type=%s pid=%d\n",
                     obj, nm ? nm : "(none)", (int)getpid());
    if (n > 0)
        write(2, b, (size_t)n);
    if (nm && strstr(nm, "bad_alloc")) {
        Dl_info di;
        void *ra = __builtin_return_address(0);
        const char *fn = "?";
        unsigned long off = 0;
        if (ra && dladdr(ra, &di) && di.dli_fbase) {
            if (di.dli_fname)
                fn = di.dli_fname;
            off = (unsigned long)((char *)ra - (char *)di.dli_fbase);
        }
        n = snprintf(b, sizeof(b), "CXATHROW bad_alloc ra=%p %s+%lx pid=%d\n",
                     ra, fn, off, (int)getpid());
        if (n > 0)
            write(2, b, (size_t)n);
    }
    cxa_init();
    if (q_cxa_throw_p) {
        void (*fn)(void *, void *, void (*)(void *)) =
            (void (*)(void *, void *, void (*)(void *)))q_cxa_throw_p;
        fn(obj, tinfo, dest);
    }
    _exit(134);
}

void a11___cxa_rethrow(void)
{
    { static const char m[] = "CXARETHROW\n"; write(2, m, sizeof(m) - 1); }
    cxa_init();
    if (q_cxa_rethrow_p) {
        void (*fn)(void) = (void (*)(void))q_cxa_rethrow_p;
        fn();
    }
    _exit(134);
}

void a11___cxa_pure_virtual(void)
{
    { static const char m[] = "CXAPUREVIRTUAL\n"; write(2, m, sizeof(m) - 1); }
    cxa_init();
    if (q_cxa_pure_p) {
        void (*fn)(void) = (void (*)(void))q_cxa_pure_p;
        fn();
    }
    _exit(134);
}

/* QNX libc funnels __stack_chk_fail (and other fortify failures) into a
 * common checker at libc+0x77a24.  The probe trampolines that entry here so
 * we can see which function tripped its canary. */
void *a11_current_tls(void);

void a11_stack_chk_fail(const char *msg)
{
    char b[320];
    void *ra = __builtin_return_address(0);
    Dl_info di;
    const char *fn = "?";
    unsigned long off = 0;
    int n;
    if (dladdr(ra, &di) && di.dli_fbase) {
        if (di.dli_fname)
            fn = di.dli_fname;
        off = (unsigned long)((char *)ra - (char *)di.dli_fbase);
    }
    n = snprintf(b, sizeof(b),
                 "STACKCHK pid=%d caller=%p %s+%lx tls=%p msg=%s\n",
                 (int)getpid(), ra, fn, off, a11_current_tls(),
                 msg ? msg : "(null)");
    if (n > 0)
        write(2, b, (size_t)n);
    abort();
}

/* Last-resort abort hook: libc's internal aborts (malloc, fortify, ...) do
 * not go through any interposable GOT, so patch the function entry itself. */
extern void a11_symbolize_addr(unsigned long addr, char *out, unsigned n);

void a11_abort_hook(void)
{
    void *ra = __builtin_return_address(0);
    char fn[256];
    char b[420];
    int n;
    fn[0] = 0;
    a11_symbolize_addr((unsigned long)ra, fn, sizeof(fn));
    n = snprintf(b, sizeof(b),
                 "ABORTHOOK pid=%d caller=%p %s tls=%p self=%p\n",
                 (int)getpid(), ra, fn, a11_current_tls(),
                 (void *)pthread_self());
    if (n > 0)
        write(2, b, (size_t)n);
    _exit(127);
}

extern void a11_dump_stack(const char *tag, void *sp);

void a11_abort(void)
{
    char b[128];
    int n = snprintf(b, sizeof(b), "A11-ABORT caller=%p thr=%p\n",
                     __builtin_return_address(0), (void *)pthread_self());
    if (n > 0)
        write(2, b, (size_t)n);
    a11_dump_stack("ABORTSTK", __builtin_frame_address(0));
    _exit(134);
}

void a11_runtime_abort(const char *msg)
{
    static const char p[] = "ART-FATAL: ";
    write(2, p, sizeof(p) - 1);
    if (msg)
        write(2, msg, strlen(msg));
    write(2, "\n", 1);
    if (msg && strstr(msg, "ClassStatus::kNotReady")) {
        unsigned long here = (unsigned long)&here;
        unsigned long *sp = (unsigned long *)((here + 15) & ~15UL);
        int i, shown = 0;
        for (i = 0; i < 1024 && shown < 28; i++) {
            unsigned long v = sp[i];
            Dl_info di;
            if (v < 0x1000)
                continue;
            if (dladdr((void *)v, &di) && di.dli_fbase && di.dli_fname) {
                char b[200];
                int n = snprintf(b, sizeof(b), "ABORTSTK %s+%lx\n",
                                 di.dli_fname,
                                 v - (unsigned long)di.dli_fbase);
                if (n > 0)
                    write(2, b, (size_t)n);
                shown++;
            }
        }
        {
            const char *cp = getenv("A11_CRASH_PAUSE");
            if (cp && cp[0] == '1')
                for (;;)
                    sleep(60);
        }
    }
    abort();
}

void a11___android_log_assert(const char *cond, const char *tag,
                              const char *fmt, ...)
{
    static const char p1[] = "A11-ASSERT ";
    static const char p2[] = ": ";
    static const char p3[] = " | ";
    char pidbuf[48];
    int pn;
    write(2, p1, sizeof(p1) - 1);
    if (tag)
        write(2, tag, strlen(tag));
    write(2, p2, sizeof(p2) - 1);
    if (cond)
        write(2, cond, strlen(cond));
    write(2, p3, sizeof(p3) - 1);
    if (fmt) {
        char msgbuf[256];
        va_list ap;
        va_start(ap, fmt);
        vsnprintf(msgbuf, sizeof(msgbuf), fmt, ap);
        va_end(ap);
        write(2, msgbuf, strlen(msgbuf));
    }
    pn = snprintf(pidbuf, sizeof(pidbuf), " pid=%d", (int)getpid());
    if (pn > 0)
        write(2, pidbuf, (size_t)pn);
    /* The hwui/Typeface fallback assert fires during app startup in this
     * image (no font resource is found) and would otherwise _exit(134) the
     * caller.  Treat this one as a warning so an app-side failure cannot
     * take system_server down through the fake binder crash path. */
    if ((tag && strcmp(tag, "OpenGLRenderer") == 0) ||
        (cond && strstr(cond, "gDefaultTypeface") != 0)) {
        write(2, " (soft)\n", 8);
        return;
    }
    write(2, "\n", 1);
    _exit(134);
}

static int plausible_ptr(const void *p)
{
    uintptr_t v = (uintptr_t)p;
    return v >= 0x00100000u && v < 0x80000000u;
}

int a11___android_log_write(int prio, const char *tag, const char *msg)
{
    (void)prio;
    if (plausible_ptr(tag))
        write(2, tag, strlen(tag));
    write(2, ": ", 2);
    if (plausible_ptr(msg))
        write(2, msg, strlen(msg));
    write(2, "\n", 1);
    return 1;
}

int a11___android_log_buf_write(int bufid, int prio, const char *tag,
                                const char *msg)
{
    (void)bufid;
    return a11___android_log_write(prio, tag, msg);
}

int a11___android_log_buf_print(int bufid, int prio, const char *tag,
                                const char *fmt, ...)
{
    char buf[512];
    va_list ap;
    (void)bufid;
    (void)prio;
    if (plausible_ptr(tag)) {
        write(2, tag, strlen(tag));
        write(2, ": ", 2);
    }
    if (plausible_ptr(fmt)) {
        va_start(ap, fmt);
        vsnprintf(buf, sizeof(buf), fmt, ap);
        va_end(ap);
        buf[sizeof(buf) - 1] = 0;
        write(2, buf, strlen(buf));
    } else {
        write(2, "(bad log fmt)", 13);
    }
    write(2, "\n", 1);
    return 1;
}

static void fill_bionic_stat(void *buf, const struct stat *q)
{
    unsigned char *b = (unsigned char *)buf;
    memset(b, 0, 104);
    /* A11 arm 32-bit bionic struct stat:
     *   0 st_dev(u64), 8 __pad0[4], 12 __st_ino, 16 st_mode, 20 st_nlink,
     *   24 st_uid, 28 st_gid, 32 st_rdev(u64), 40 __pad3[4], 48 st_size(s64),
     *   56 st_blksize, 64 st_blocks(u64), 72/80/88 timespecs, 96 st_ino(u64).
     */
    *(uint64_t *)(b + 0) = (uint64_t)q->st_dev;
    *(uint32_t *)(b + 12) = (uint32_t)q->st_ino;
    *(uint32_t *)(b + 16) = (uint32_t)q->st_mode;
    *(uint32_t *)(b + 20) = (uint32_t)q->st_nlink;
    *(uint32_t *)(b + 24) = (uint32_t)q->st_uid;
    *(uint32_t *)(b + 28) = (uint32_t)q->st_gid;
    *(uint64_t *)(b + 32) = (uint64_t)q->st_rdev;
    *(int64_t *)(b + 48) = (int64_t)q->st_size;
    *(uint32_t *)(b + 56) = (uint32_t)q->st_blksize;
    *(uint64_t *)(b + 64) = (uint64_t)q->st_blocks;
    *(uint32_t *)(b + 72) = (uint32_t)q->st_atime;
    *(uint32_t *)(b + 80) = (uint32_t)q->st_mtime;
    *(uint32_t *)(b + 88) = (uint32_t)q->st_ctime;
    *(uint64_t *)(b + 96) = (uint64_t)q->st_ino;
}

static const char *a11_map_apex_path(const char *path, char *buf, size_t n)
{
    const char *base;
    int len;
    if (!path || path[0] != '/')
        return path;
    base = getenv("A11_APEX_ROOT");
    if (!base || !*base)
        base = A11_HOME_PATH("apexroot");
    if (strcmp(path, "/apex") == 0)
        len = snprintf(buf, n, "%s", base);
    else if (strncmp(path, "/apex/", 6) == 0)
        len = snprintf(buf, n, "%s/%s", base, path + 6);
    else
        return path;
    if (len < 0 || (size_t)len >= n)
        return path;
    return buf;
}

static const char *a11_map_system_path(const char *path, char *buf, size_t n)
{
    const char *root;
    struct stat st;
    if (!path || path[0] != '/')
        return path;
    /* /apex normally exists as a symlink to the staged apexroot.  The
     * device's read-only root does not let devuser create it after a
     * reboot, and the boot image's recorded boot class path is the
     * canonical /apex/... form, so emulate the symlink for every file
     * lookup.  Without this, ART rejects the image with "Failed to match
     * oat boot class path ...". */
    {
        const char *ap = a11_map_apex_path(path, buf, n);
        if (ap != path)
            return ap;
    }
    root = getenv("ANDROID_ROOT");
    if (!root || !*root || strcmp(root, "/system") == 0)
        return path;
    if (strncmp(path, "/system/", 8) == 0) {
        snprintf(buf, n, "%s/%s", root, path + 8);
        if (q_stat && q_stat(buf, &st) == 0)
            return buf;
        return path;
    }
    if (strcmp(path, "/system") == 0) {
        snprintf(buf, n, "%s", root);
        if (q_stat && q_stat(buf, &st) == 0)
            return buf;
        return path;
    }
    /* The framework uses the literal Android paths /data and /cache.
     * Redirect them onto the staged root; unlike /system this must happen
     * even when the leaf does not exist yet, or O_CREAT lands elsewhere. */
    if (strcmp(path, "/data") == 0 || strncmp(path, "/data/", 6) == 0) {
        const char *d = getenv("ANDROID_DATA");
        if (d && *d)
            snprintf(buf, n, "%s%s", d, path + 5);
        else
            snprintf(buf, n, "%s%s", root, path);
        return buf;
    }
    if (strcmp(path, "/cache") == 0 || strncmp(path, "/cache/", 7) == 0) {
        snprintf(buf, n, "%s/cache%s", root, path + 6);
        if (q_stat && q_stat(buf, &st) == 0)
            return buf;
    }
    return path;
}

int a11_stat(const char *path, void *buf)
{
    if (a11_proc_denied(path)) {
        errno = EACCES;
        return -1;
    }
    struct stat q;
    char rb[512];
    const char *rp;
    int r;
    if (!q_stat)
        return -1;
    rp = a11_map_system_path(path, rb, sizeof(rb));
    r = q_stat(rp, &q);
    if (path && (strstr(path, "boot") || strstr(path, ".art"))) {
        char b[288];
        int n = snprintf(b, sizeof(b), "STAT %s%s%s -> %d mode=%o size=%lld\n",
                         path, rp != path ? " => " : "", rp != path ? rp : "",
                         r, r == 0 ? (unsigned)q.st_mode : 0,
                         r == 0 ? (long long)q.st_size : 0LL);
        if (n > 0)
            write(2, b, (size_t)n);
    }
    if (r != 0)
        return -1;
    fill_bionic_stat(buf, &q);
    return 0;
}

/* QNX's struct statvfs has an extra f_basetype[16] before f_flag, so the
 * bionic layout expected by libcore must be filled explicitly.  Only the
 * scalar fields that libcore exposes matter here. */
static void fill_bionic_statvfs(void *out, const struct statvfs *q)
{
    unsigned long *o = (unsigned long *)out;
    o[0] = (unsigned long)q->f_bsize;
    o[1] = (unsigned long)q->f_frsize;
    o[2] = (unsigned long)q->f_blocks;
    o[3] = (unsigned long)q->f_bfree;
    o[4] = (unsigned long)q->f_bavail;
    o[5] = (unsigned long)q->f_files;
    o[6] = (unsigned long)q->f_ffree;
    o[7] = (unsigned long)q->f_favail;
    o[8] = (unsigned long)q->f_fsid;
    o[9] = (unsigned long)q->f_flag;
    o[10] = (unsigned long)q->f_namemax;
}

int a11_statvfs(const char *path, void *buf)
{
    static int (*q_statvfs)(const char *, struct statvfs *);
    struct statvfs q;
    char rb[512];
    const char *rp;
    if (!buf)
        return -1;
    if (!q_statvfs) {
        void *h = dlopen("libc.so.3", RTLD_NOW);
        q_statvfs = h ? (int (*)(const char *, struct statvfs *))
            dlsym(h, "statvfs") : 0;
    }
    if (!q_statvfs)
        return -1;
    rp = a11_map_system_path(path, rb, sizeof(rb));
    memset(&q, 0, sizeof(q));
    if (q_statvfs(rp, &q) != 0)
        return -1;
    fill_bionic_statvfs(buf, &q);
    return 0;
}

int a11_fstatvfs(int fd, void *buf)
{
    static int (*q_fstatvfs)(int, struct statvfs *);
    struct statvfs q;
    if (!buf)
        return -1;
    if (!q_fstatvfs) {
        void *h = dlopen("libc.so.3", RTLD_NOW);
        q_fstatvfs = h ? (int (*)(int, struct statvfs *))
            dlsym(h, "fstatvfs") : 0;
    }
    if (!q_fstatvfs)
        return -1;
    memset(&q, 0, sizeof(q));
    if (q_fstatvfs(fd, &q) != 0)
        return -1;
    fill_bionic_statvfs(buf, &q);
    return 0;
}

int a11_statvfs64(const char *path, void *buf)
{
    return a11_statvfs(path, buf);
}

int a11_fstatvfs64(int fd, void *buf)
{
    return a11_fstatvfs(fd, buf);
}

int a11_lstat(const char *path, void *buf)
{
    if (a11_proc_denied(path)) {
        errno = EACCES;
        return -1;
    }
    struct stat q;
    char rb[512];
    const char *rp = path;
    if (!q_lstat)
        return -1;
    rp = a11_map_apex_path(path, rb, sizeof(rb));
    /* lstat must not follow the final symlink; only redirect when the
     * original path itself is absent.  For /system this is fine. */
    if (rp == path && path && path[0] == '/' &&
        strncmp(path, "/system/", 8) == 0) {
        const char *root = getenv("ANDROID_ROOT");
        if (root && *root && strcmp(root, "/system") != 0) {
            snprintf(rb, sizeof(rb), "%s/%s", root, path + 8);
            if (q_stat && q_stat(rb, &q) == 0)
                rp = rb;
        }
    }
    if (q_lstat(rp, &q) != 0)
        return -1;
    fill_bionic_stat(buf, &q);
    return 0;
}

int a11_fstat(int fd, void *buf)
{
    struct stat q;
    if (!q_fstat || q_fstat(fd, &q) != 0)
        return -1;
    fill_bionic_stat(buf, &q);
    return 0;
}

int a11_stat64(const char *path, void *buf) { return a11_stat(path, buf); }
int a11_lstat64(const char *path, void *buf) { return a11_lstat(path, buf); }
int a11_fstat64(int fd, void *buf) { return a11_fstat(fd, buf); }

static int g_binder_fd = -1;
static int g_real_binder_fd = -1;

/* Real binder transport shim: A11 libbinder's transaction buffers live in
 * userspace.  The QNX binder resmgr can only see the per-process shm, so the
 * shim copies the command stream into shm and points the payloads at a
 * scratch area there. */
#define BINDER_SET_CLIENT_BASE 0x80046220UL
static int (*q_binder_open)(const char *, int, ...);
static void *(*q_binder_mmap)(void *, size_t, int, int, int, long);
static int (*q_binder_devctl)(int, int, void *, size_t, int *);
static int (*q_binder_ftruncate)(int, long);
static void *g_binder_shm;
static unsigned long g_binder_shm_base;
static int g_binder_shm_tried;

extern void *a11_qnx_real(const char *name);

static void binder_shim_init(void)
{
    void *h;
    if (q_binder_open && q_binder_mmap && q_binder_devctl)
        return;
    /* Resolve the real device libc entry points by fixed offset; dlsym()
     * can return the WS1 compatibility wrapper instead. */
    q_binder_open = (int (*)(const char *, int, ...))a11_qnx_real("open");
    q_binder_mmap = (void *(*)(void *, size_t, int, int, int, long))
        a11_qnx_real("mmap64");
    q_binder_devctl = (int (*)(int, int, void *, size_t, int *))
        a11_qnx_real("devctl");
    q_binder_ftruncate = (int (*)(int, long))a11_qnx_real("ftruncate");
    if (q_binder_open && q_binder_mmap && q_binder_devctl)
        return;
    h = dlopen("/proc/boot/libc.so.3", RTLD_NOW | RTLD_LOCAL);
    if (!h)
        h = dlopen("libc.so.3", RTLD_NOW | RTLD_LOCAL);
    if (!h)
        return;
    if (!q_binder_open)
        q_binder_open = (int (*)(const char *, int, ...))dlsym(h, "open");
    if (!q_binder_mmap)
        q_binder_mmap = (void *(*)(void *, size_t, int, int, int, long))
            dlsym(h, "mmap64");
    if (!q_binder_devctl)
        q_binder_devctl = (int (*)(int, int, void *, size_t, int *))
            dlsym(h, "devctl");
    if (!q_binder_ftruncate)
        q_binder_ftruncate = (int (*)(int, long))dlsym(h, "ftruncate");
}

static int binder_fd_p(const int fd)
{
    char lp[64], path[256];
    int n;
    if (fd < 0)
        return 0;
    if (fd == g_real_binder_fd)
        return 1;
    snprintf(lp, sizeof(lp), "/proc/self/fd/%d", fd);
    n = (int)readlink(lp, path, sizeof(path) - 1);
    if (n > 0) {
        path[n] = 0;
        if (strstr(path, "/dev/binder")) {
            g_real_binder_fd = fd;
            return 1;
        }
    }
    return 0;
}

static int binder_shim_map(int fd)
{
    char name[96];
    int sfd;
    void *p;
    int ret = 0;
    binder_shim_init();
    if (!q_binder_open || !q_binder_mmap || !q_binder_devctl)
        return -1;
    if (g_binder_shm)
        return 0;
    snprintf(name, sizeof(name), "/dev/shmem/binder-proc-%d", getpid());
    sfd = q_binder_open(name, 0x2, 0);
    if (sfd < 0)
        return -1;
    p = q_mmap64 ? q_mmap64(NULL, 2 * 1024 * 1024, 0x300, 0x1, sfd, 0)
                 : q_binder_mmap(NULL, 2 * 1024 * 1024, 0x300, 0x1, sfd, 0);
    if (p == MAP_FAILED || !p) {
        close(sfd);
        return -1;
    }
    g_binder_shm = p;
    g_binder_shm_base = (unsigned long)p;
    {
        char lb[128];
        int ln = snprintf(lb, sizeof(lb),
                          "BINDERSHM name=%s fd=%d base=%p\n",
                          name, sfd, p);
        if (ln > 0)
            write(2, lb, (size_t)ln);
    }
    {
        unsigned int base = (unsigned int)g_binder_shm_base;
        if (q_binder_devctl(fd, (int)BINDER_SET_CLIENT_BASE, &base, 4,
                            &ret) != 0) {
            return -1;
        }
    }
    return 0;
}

static void binder_shim_fix_commands(unsigned char *cmd, size_t n)
{
    size_t p = 0;
    unsigned long scratch = g_binder_shm_base + 1024 * 1024 + 0x80000;
    unsigned long scratch_end = g_binder_shm_base + 2 * 1024 * 1024;
    while (p + 4 <= n) {
        uint32_t c;
        memcpy(&c, cmd + p, 4);
        p += 4;
        if (c == BC_TRANSACTION || c == BC_REPLY) {
            struct binder_transaction_data td;
            if (p + sizeof(td) > n)
                return;
            memcpy(&td, cmd + p, sizeof(td));
            if (td.data_size) {
                if (scratch + td.data_size > scratch_end)
                    return;
                memcpy((void *)scratch,
                       (void *)(uintptr_t)td.data.ptr.buffer,
                       (size_t)td.data_size);
                td.data.ptr.buffer = scratch;
                scratch += (td.data_size + 7) & ~7UL;
            }
            if (td.offsets_size) {
                unsigned long offs_dst = scratch;
                if (scratch + td.offsets_size > scratch_end)
                    return;
                memcpy((void *)scratch,
                       (void *)(uintptr_t)td.data.ptr.offsets,
                       (size_t)td.offsets_size);
                td.data.ptr.offsets = scratch;
                /* Some A11 Parcel object tables arrive with a stale/zero
                 * offset after the parcel is copied out of the caller's heap.
                 * Repair each entry by locating the actual flat_binder_object
                 * in the copied data. */
                if (td.data_size >= 24) {
                    unsigned char *dp =
                        (unsigned char *)(uintptr_t)td.data.ptr.buffer;
                    size_t cnt = (size_t)td.offsets_size / 8;
                    size_t k;
                    for (k = 0; k < cnt; k++) {
                        uint64_t o;
                        uint32_t typ;
                        memcpy(&o, (void *)(offs_dst + k * 8), 8);
                        if (o + 24 <= td.data_size) {
                            memcpy(&typ, dp + o, 4);
                            if (typ == BINDER_TYPE_BINDER ||
                                typ == BINDER_TYPE_WEAK_BINDER ||
                                typ == BINDER_TYPE_HANDLE ||
                                typ == BINDER_TYPE_WEAK_HANDLE ||
                                typ == BINDER_TYPE_FD)
                                continue;
                        }
                        for (o = 12; o + 24 <= td.data_size; o += 4) {
                            memcpy(&typ, dp + o, 4);
                            if (typ == BINDER_TYPE_BINDER ||
                                typ == BINDER_TYPE_WEAK_BINDER ||
                                typ == BINDER_TYPE_HANDLE ||
                                typ == BINDER_TYPE_WEAK_HANDLE ||
                                typ == BINDER_TYPE_FD) {
                                memcpy((void *)(offs_dst + k * 8), &o, 8);
                                break;
                            }
                        }
                    }
                }
                scratch += (td.offsets_size + 7) & ~7UL;
            }
            memcpy(cmd + p, &td, sizeof(td));
            p += sizeof(td);
            continue;
        }
        if (c == BC_FREE_BUFFER || c == BC_DEAD_BINDER_DONE ||
            c == BC_ACQUIRE || c == BC_RELEASE ||
            c == BC_INCREFS || c == BC_DECREFS) {
            p += (c == BC_FREE_BUFFER || c == BC_DEAD_BINDER_DONE) ? 8 : 4;
            continue;
        }
        if (c == BC_REQUEST_DEATH_NOTIFICATION ||
            c == BC_CLEAR_DEATH_NOTIFICATION ||
            c == BC_ATTEMPT_ACQUIRE) {
            p += 12;
            continue;
        }
        if (c == BC_ENTER_LOOPER || c == BC_REGISTER_LOOPER ||
            c == BC_EXIT_LOOPER)
            continue;
        return;
    }
}

static volatile int g_binder_shim_busy;

/* Dump the raw BR stream and the flat_binder_object the receiving Parcel
 * will unflatten.  Enabled by A11_BINDER_DUMP for the real-binder path. */
static void binder_dump_reply(const unsigned char *p, size_t n)
{
    size_t off = 0;
    while (off + 4 <= n) {
        uint32_t cmd;
        memcpy(&cmd, p + off, 4);
        off += 4;
        if (cmd == BR_REPLY || cmd == BR_TRANSACTION) {
            struct binder_transaction_data tr;
            if (off + sizeof(tr) > n)
                return;
            memcpy(&tr, p + off, sizeof(tr));
            off += sizeof(tr);
            {
                char b[320];
                int k = snprintf(b, sizeof(b),
                    "BDUMP %s code=%u flags=%x dsz=%llu osz=%llu "
                    "buf=%llx offs=%llx\n",
                    cmd == BR_REPLY ? "REPLY" : "TXN", tr.code, tr.flags,
                    (unsigned long long)tr.data_size,
                    (unsigned long long)tr.offsets_size,
                    (unsigned long long)tr.data.ptr.buffer,
                    (unsigned long long)tr.data.ptr.offsets);
                if (k > 0)
                    write(2, b, (size_t)k);
            }
            if (tr.data.ptr.buffer) {
                unsigned char *d =
                    (unsigned char *)(uintptr_t)tr.data.ptr.buffer;
                char b[320];
                int k = snprintf(b, sizeof(b),
                    "BDATA %08x %08x %08x %08x %08x %08x %08x %08x\n",
                    ((unsigned *)d)[0], ((unsigned *)d)[1],
                    ((unsigned *)d)[2], ((unsigned *)d)[3],
                    ((unsigned *)d)[4], ((unsigned *)d)[5],
                    ((unsigned *)d)[6], ((unsigned *)d)[7]);
                if (k > 0)
                    write(2, b, (size_t)k);
                if (tr.offsets_size >= 8 && tr.data.ptr.offsets) {
                    uint64_t o = 0;
                    memcpy(&o, (void *)(uintptr_t)tr.data.ptr.offsets, 8);
                    k = snprintf(b, sizeof(b), "BOFFSET %llu\n",
                                 (unsigned long long)o);
                    if (k > 0)
                        write(2, b, (size_t)k);
                    if (o + 24 <= tr.data_size) {
                        uint32_t typ, fl, lo, hi;
                        uint64_t ck;
                        memcpy(&typ, d + o, 4);
                        memcpy(&fl, d + o + 4, 4);
                        memcpy(&lo, d + o + 8, 4);
                        memcpy(&hi, d + o + 12, 4);
                        memcpy(&ck, d + o + 16, 8);
                        k = snprintf(b, sizeof(b),
                            "BOBJ type=%x flags=%x lo=%x hi=%x cookie=%llx\n",
                            typ, fl, lo, hi, (unsigned long long)ck);
                        if (k > 0)
                            write(2, b, (size_t)k);
                    }
                }
            }
        } else if (cmd == BR_NOOP || cmd == BR_TRANSACTION_COMPLETE ||
                   cmd == BR_OK || cmd == BR_SPAWN_LOOPER ||
                   cmd == BR_FINISHED || cmd == BR_DEAD_REPLY ||
                   cmd == BR_FAILED_REPLY || cmd == BR_FROZEN_REPLY) {
            continue;
        } else if (cmd == BR_INCREFS || cmd == BR_ACQUIRE ||
                   cmd == BR_RELEASE || cmd == BR_DECREFS) {
            off += 16;
        } else if (cmd == BR_DEAD_BINDER ||
                   cmd == BR_CLEAR_DEATH_NOTIFICATION_DONE) {
            off += 8;
        } else if (cmd == BR_ERROR) {
            off += 4;
        } else {
            return;
        }
    }
}

static int binder_shim_write_read_locked(int fd, struct binder_write_read *bwr)
{
    unsigned long cmd_area = g_binder_shm_base + 1024 * 1024;
    unsigned long read_area = cmd_area + 0x40000;
    unsigned long orig_read = (unsigned long)bwr->read_buffer;
    size_t orig_read_size = (size_t)bwr->read_size;
    struct binder_write_read b;
    int ret = 0;
    int tries = 0;

    if (!g_binder_shm && binder_shim_map(fd) != 0)
        return -1;
    b = *bwr;
    if (b.write_size) {
        if (b.write_size > 0x40000)
            return -1;
        memcpy((void *)cmd_area, (void *)(uintptr_t)b.write_buffer,
               (size_t)b.write_size);
        binder_shim_fix_commands((unsigned char *)cmd_area,
                                 (size_t)b.write_size);
        b.write_buffer = cmd_area;
    }
    if (b.read_size) {
        if (b.read_size > 0x40000)
            return -1;
        b.read_buffer = read_area;
    }
    for (;;) {
        int dr = q_binder_devctl(fd, (int)BINDER_WRITE_READ, &b,
                                 sizeof(b), &ret);
        if (dr == 0) {
            char db[128];
            int dn = snprintf(db, sizeof(db),
                              "BINDERBWR ok tries=%d wc=%llu rc=%llu\n",
                              tries, (unsigned long long)b.write_consumed,
                              (unsigned long long)b.read_consumed);
            if (dn > 0)
                write(2, db, (size_t)dn);
            break;
        }
        /* The resmgr is polled non-blocking.  Retry the read side while the
         * servicemanager or another service produces the reply. */
        if ((dr == EAGAIN || dr == -EAGAIN || errno == EAGAIN ||
             errno == ENOENT) && tries++ < 5000) {
            b.write_size = 0;
            b.write_buffer = 0;
            usleep(1000);
            continue;
        }
        {
            char eb[128];
            int en = snprintf(eb, sizeof(eb),
                              "BINDERBWR fail dr=%d errno=%d tries=%d\n",
                              dr, errno, tries);
            if (en > 0)
                write(2, eb, (size_t)en);
        }
        return -1;
    }
    if (b.read_consumed && getenv("A11_BINDER_DUMP"))
        binder_dump_reply((const unsigned char *)read_area,
                          (size_t)b.read_consumed);
    if (orig_read && b.read_consumed && orig_read_size)
        memcpy((void *)(uintptr_t)orig_read, (void *)read_area,
               (size_t)b.read_consumed);
    bwr->write_consumed = b.write_consumed;
    bwr->read_consumed = b.read_consumed;
    return 0;
}

static int binder_shim_write_read(int fd, struct binder_write_read *bwr)
{
    int r;
    while (__sync_lock_test_and_set(&g_binder_shim_busy, 1))
        ;
    r = binder_shim_write_read_locked(fd, bwr);
    __sync_lock_release(&g_binder_shim_busy);
    return r;
}

static int q_prot(int p)
{
    int r = 0;
    if (p & 1) r |= 0x100;
    if (p & 2) r |= 0x200;
    if (p & 4) r |= 0x400;
    return r;
}

static int q_flags(int f)
{
    int r = 0;
    if (f & 0x01) r |= 0x01;
    if (f & 0x02) r |= 0x02;
    if (f & 0x10) r |= 0x10;
    if (f & 0x20) r |= 0x00080000;
    /* MAP_NORESERVE (bionic 0x4000) is advisory and QNX's binder mmap
     * rejects the unknown flag.  Drop it. */
    if (!(r & 0x03)) r |= 0x02;
    return r;
}

/* QNX resolves a /dev/shmem object by name when mmap() is called, so the
 * ashmem shim cannot unlink it before the mapping is established.  Once the
 * mapping exists the fd keeps the object alive; unlink it now so CursorWindow
 * 2 MB regions stop accumulating in /dev/shmem (235 files = 470 MB in one
 * 64-minute run).  readlink("/proc/self/fd/N") is not reliable for QNX shmem
 * fds (it logged "FMMAP ?" and never matched the path), so remember the path
 * at creation time instead. */
#define A11_MAX_SHM_FDS 2048
static struct { int used; char path[96]; } g_shm_fds[A11_MAX_SHM_FDS];
static volatile int g_shm_fds_lock;

static void a11_shm_track(int fd, const char *path)
{
    if (fd < 0 || fd >= A11_MAX_SHM_FDS)
        return;
    while (__sync_lock_test_and_set(&g_shm_fds_lock, 1)) {
        while (g_shm_fds_lock)
            ;
    }
    g_shm_fds[fd].used = 1;
    strncpy(g_shm_fds[fd].path, path, sizeof(g_shm_fds[fd].path) - 1);
    g_shm_fds[fd].path[sizeof(g_shm_fds[fd].path) - 1] = 0;
    __sync_lock_release(&g_shm_fds_lock);
}

static int a11_shm_take(int fd, char *out, size_t n)
{
    if (fd < 0 || fd >= A11_MAX_SHM_FDS)
        return 0;
    while (__sync_lock_test_and_set(&g_shm_fds_lock, 1)) {
        while (g_shm_fds_lock)
            ;
    }
    if (!g_shm_fds[fd].used) {
        __sync_lock_release(&g_shm_fds_lock);
        return 0;
    }
    g_shm_fds[fd].used = 0;
    if (out && n) {
        strncpy(out, g_shm_fds[fd].path, n - 1);
        out[n - 1] = 0;
    }
    __sync_lock_release(&g_shm_fds_lock);
    return 1;
}

static void a11_unlink_ashmem_fd(int fd)
{
    char path[96];
    if (a11_shm_take(fd, path, sizeof(path)))
        unlink(path);
}

void *a11_mmap64(void *addr, size_t len, int prot, int flags, int fd, off64_t off)
{
    void *r;
    if (fd >= 0) {
        char b[160];
        int n = snprintf(b, sizeof(b),
                         "MM64 in addr=%p len=%u prot=%x flags=%x fd=%d off=%llx\n",
                         addr, (unsigned)len, prot, flags, fd,
                         (unsigned long long)off);
        if (n > 0)
            write(2, b, (size_t)n);
    }
    if (!q_mmap64)
        return MAP_FAILED;
    if (fd >= 0 && fd == g_binder_fd && !binder_fd_p(fd)) {
        char b[96];
        int n;
        r = q_mmap64(addr, len, q_prot(prot), 0x00080000 | 0x02, -1, 0);
        n = snprintf(b, sizeof(b), "BINDERMMAP emu fd=%d len=%u -> %p\n",
                     fd, (unsigned)len, r);
        if (n > 0)
            write(2, b, (size_t)n);
        return r;
    }
    if (fd >= 0 && binder_fd_p(fd)) {
        char b[128];
        int n;
        if (binder_shim_map(fd) == 0) {
            n = snprintf(b, sizeof(b),
                         "BINDERMMAP fd=%d len=%u -> %p (shm %p)\n",
                         fd, (unsigned)len, g_binder_shm, g_binder_shm);
            if (n > 0)
                write(2, b, (size_t)n);
            return g_binder_shm;
        }
        n = snprintf(b, sizeof(b), "BINDERMMAP fd=%d shm map failed\n", fd);
        if (n > 0)
            write(2, b, (size_t)n);
        return MAP_FAILED;
    }
    r = q_mmap64(addr, len, q_prot(prot), q_flags(flags), fd, off);
    if (r && r != MAP_FAILED && len) {
        if (fd < 0)
            anon_add((unsigned long)r, len);
        else
            anon_forget((unsigned long)r, (unsigned long)r + len);
    }
    if (r && r != MAP_FAILED && fd >= 0)
        a11_unlink_ashmem_fd(fd);
    if (fd >= 0) {
        char b[160];
        int n = snprintf(b, sizeof(b),
                         "MM64 out r=%p errno=%d\n", r, errno);
        if (n > 0)
            write(2, b, (size_t)n);
    }
    if (fd >= 0) {
        char linkpath[64], path[256];
        int n;
        snprintf(linkpath, sizeof(linkpath), "/proc/self/fd/%d", fd);
        n = (int)readlink(linkpath, path, sizeof(path) - 1);
        if (n > 0)
            path[n] = 0;
        else
            strcpy(path, "?");
        {
            char b[320];
            int m = snprintf(b, sizeof(b),
                             "FMMAP %s len=%u prot=%x flags=%x off=%u -> %p\n",
                             path, (unsigned)len, prot, flags,
                             (unsigned)off, r);
            if (m > 0)
                write(2, b, (size_t)m);
        }
    } else if (len >= (16u << 20)) {
        char b[160];
        int n = snprintf(b, sizeof(b),
                         "MMAP addr=%p len=%u prot=%x flags=%x -> %p errno=%d\n",
                         addr, (unsigned)len, prot, flags, r, errno);
        if (n > 0)
            write(2, b, (size_t)n);
    }
    return r;
}

void *a11_mmap(void *addr, size_t len, int prot, int flags, int fd, off_t off)
{
    return a11_mmap64(addr, len, prot, flags, fd, (off64_t)off);
}

int a11_mprotect(void *addr, size_t len, int prot)
{
    return q_mprotect ? q_mprotect(addr, len, q_prot(prot)) : -1;
}

void *a11___mmap2(void *addr, size_t len, int prot, int flags, int fd,
                  unsigned long pgoff)
{
    return a11_mmap64(addr, len, prot, flags, fd, (off64_t)pgoff * 4096);
}

int a11___cxa_thread_atexit_impl(void (*fn)(void *), void *arg, void *dso)
{
    return q_cxa_atexit ? q_cxa_atexit(fn, arg, dso) : 0;
}

int a11___set_tid_address(int *tidptr)
{
    (void)tidptr;
    return 1;
}

int a11___libc_init(void)
{
    return 0;
}

/* Also exported from the shared compat lib: QNX's dlsym(RTLD_DEFAULT) does not
 * reliably search a PIE executable, so libsigchain finds this copy instead. */
int SetSpecialSignalHandlerFn(int signal, void *fn)
{
    (void)signal;
    (void)fn;
    return 1;
}

void *__loader_dlsym(void *handle, const char *symbol, const void *caller);
void *AHardwareBuffer_fromHardwareBuffer(void *env, void *obj);
void *AHardwareBuffer_toHardwareBuffer(void *env, void *buf);

static void *a11_null_stub(void)
{
    return 0;
}

void *a11_dlsym(void *handle, const char *name)
{
    void *r;
    if (name && strcmp(name, "SetSpecialSignalHandlerFn") == 0)
        return (void *)SetSpecialSignalHandlerFn;
    if (name && strcmp(name, "AHardwareBuffer_fromHardwareBuffer") == 0)
        return (void *)AHardwareBuffer_fromHardwareBuffer;
    if (name && strcmp(name, "AHardwareBuffer_toHardwareBuffer") == 0)
        return (void *)AHardwareBuffer_toHardwareBuffer;
    /* libhwui aborts if any of these graphics glue symbols are absent, but
     * their real implementations are backed by the (absent) graphics HAL. */
    if (name &&
        (strncmp(name, "ANativeWindow_", 14) == 0 ||
         strncmp(name, "AHardwareBuffer_", 16) == 0 ||
         strncmp(name, "ASurfaceTexture_", 16) == 0 ||
         strncmp(name, "AImage", 6) == 0))
        return (void *)a11_null_stub;
    r = __loader_dlsym(handle, name, 0);
    return r;
}

#define A11_MAX_PROC_DIRS 64
static void *g_proc_dirs[A11_MAX_PROC_DIRS];
static int g_proc_dir_n;

static int a11_proc_dir_is_proc(void *dirp)
{
    int i;
    for (i = 0; i < g_proc_dir_n; i++)
        if (g_proc_dirs[i] == dirp)
            return 1;
    return 0;
}

static void a11_proc_dir_add(void *dirp)
{
    int i;
    for (i = 0; i < g_proc_dir_n; i++)
        if (g_proc_dirs[i] == dirp)
            return;
    if (g_proc_dir_n < A11_MAX_PROC_DIRS) {
        g_proc_dirs[g_proc_dir_n++] = dirp;
    } else {
        for (i = 1; i < A11_MAX_PROC_DIRS; i++)
            g_proc_dirs[i - 1] = g_proc_dirs[i];
        g_proc_dirs[A11_MAX_PROC_DIRS - 1] = dirp;
    }
}

static void a11_proc_dir_del(void *dirp)
{
    int i;
    for (i = 0; i < g_proc_dir_n; i++) {
        if (g_proc_dirs[i] == dirp) {
            for (; i + 1 < g_proc_dir_n; i++)
                g_proc_dirs[i] = g_proc_dirs[i + 1];
            g_proc_dir_n--;
            return;
        }
    }
}

static const char *a11_fd_path_get(int fd);
static void a11_fd_path_del(int fd);

void *a11_opendir(const char *name)
{
    char rb[512];
    const char *rp;
    void *d;
    if (name && strcmp(name, "/proc/self/task") == 0)
        name = A11_HOME_PATH("proc_self_task");
    /* Use the full path mapper, not just apex: DropBoxManagerService lists
     * /data/system/dropbox through opendir().  Mapping only /apex made the
     * staged directory invisible, so the system server logged a WTF and
     * retried every few milliseconds after the first app launch. */
    rp = a11_map_system_path(name, rb, sizeof(rb));
    d = q_opendir ? q_opendir(rp) : 0;
    if (d && name && (strcmp(name, "/proc") == 0 ||
                      strcmp(name, "/proc/") == 0))
        a11_proc_dir_add(d);
    return d;
}

void *a11_fdopendir(int fd)
{
    const char *p = a11_fd_path_get(fd);
    void *d;
    if (!p) {
        errno = EBADF;
        return 0;
    }
    d = a11_opendir(p);
    if (d) {
        if (q_close)
            q_close(fd);
        else
            close(fd);
        a11_fd_path_del(fd);
    }
    return d;
}

void *fdopendir(int fd)
{
    return a11_fdopendir(fd);
}

void *a11_readdir64(void *dirp)
{
    struct q_dirent64 *q;
    struct b_dirent64 *b;
    int len;
    if (!q_readdir64)
        return 0;
    for (;;) {
        q = q_readdir64(dirp);
        if (!q)
            return 0;
        if (!a11_proc_dir_is_proc(dirp))
            break;
        if (q->d_name[0] < '0' || q->d_name[0] > '9')
            break;
        {
            char pb[64];
            snprintf(pb, sizeof(pb), "/proc/%.*s",
                     (int)q->d_namelen, q->d_name);
            if (!a11_proc_denied(pb))
                break;
        }
    }
    if (!g_dirent_key_ready) {
        pthread_mutex_lock(&g_dirent_key_mu);
        if (!g_dirent_key_ready) {
            if (pthread_key_create(&g_dirent_key, 0) == 0)
                g_dirent_key_ready = 1;
        }
        pthread_mutex_unlock(&g_dirent_key_mu);
    }
    if (!g_dirent_key_ready)
        return 0;
    b = (struct b_dirent64 *)pthread_getspecific(g_dirent_key);
    if (!b) {
        b = (struct b_dirent64 *)calloc(1, sizeof(*b));
        if (!b)
            return 0;
        pthread_setspecific(g_dirent_key, b);
    }
    memset(b, 0, sizeof(*b));
    b->d_ino = q->d_ino;
    b->d_off = q->d_offset;
    len = q->d_namelen;
    if (len < 0)
        len = 0;
    if (len > 255)
        len = 255;
    memcpy(b->d_name, q->d_name, (size_t)len);
    b->d_name[len] = 0;
    b->d_reclen = (uint16_t)(19 + len + 1);
    b->d_type = 0;   /* DT_UNKNOWN: Java falls back to stat() */
    return b;
}

void *a11_readdir(void *dirp)
{
    return a11_readdir64(dirp);
}

int a11_closedir(void *dirp)
{
    static int (*q_closedir)(void *);
    if (!q_closedir) {
        void *h = dlopen("libc.so.3", RTLD_NOW);
        q_closedir = h ? (int (*)(void *))dlsym(h, "closedir") : 0;
    }
    a11_proc_dir_del(dirp);
    return q_closedir ? q_closedir(dirp) : -1;
}

int a11_alphasort(const void *a, const void *b)
{
    const struct b_dirent64 *da =
        *(const struct b_dirent64 * const *)a;
    const struct b_dirent64 *db =
        *(const struct b_dirent64 * const *)b;
    return strcmp(da->d_name, db->d_name);
}

int a11_scandir(const char *dirp, struct b_dirent64 ***namelist,
                int (*filter)(const struct b_dirent64 *),
                int (*compar)(const struct b_dirent64 **,
                              const struct b_dirent64 **))
{
    void *d;
    struct b_dirent64 *e;
    struct b_dirent64 **list = 0;
    int n = 0, cap = 0;
    if (!namelist) {
        errno = EINVAL;
        return -1;
    }
    d = a11_opendir(dirp);
    if (!d)
        return -1;
    while ((e = a11_readdir64(d)) != 0) {
        if (filter && !filter(e))
            continue;
        if (n == cap) {
            int ncap = cap ? cap * 2 : 16;
            struct b_dirent64 **nl = (struct b_dirent64 **)
                realloc(list, (size_t)ncap * sizeof(*list));
            if (!nl) {
                int i;
                for (i = 0; i < n; i++)
                    free(list[i]);
                free(list);
                a11_closedir(d);
                errno = ENOMEM;
                return -1;
            }
            list = nl;
            cap = ncap;
        }
        list[n] = (struct b_dirent64 *)malloc(sizeof(*list[n]));
        if (!list[n]) {
            int i;
            for (i = 0; i < n; i++)
                free(list[i]);
            free(list);
            a11_closedir(d);
            errno = ENOMEM;
            return -1;
        }
        memcpy(list[n], e, sizeof(*list[n]));
        n++;
    }
    a11_closedir(d);
    if (compar && n > 1)
        qsort(list, (size_t)n, sizeof(*list),
              (int (*)(const void *, const void *))compar);
    *namelist = list;
    return n;
}

int a11_scandir64(const char *dirp, struct b_dirent64 ***namelist,
                  int (*filter)(const struct b_dirent64 *),
                  int (*compar)(const struct b_dirent64 **,
                                const struct b_dirent64 **))
{
    return a11_scandir(dirp, namelist, filter, compar);
}

ssize_t a11___read_chk(int fd, void *buf, size_t count, size_t buflen)
{
    ssize_t r;
    static int n;
    (void)buflen;
    r = a11_read(fd, buf, count);
    if (r < 0 || n < 8) {
        char b[160];
        int k;
        if (n < 8)
            n++;
        k = snprintf(b, sizeof(b),
                     "READCHK fd=%d n=%u -> %ld errno=%d\n",
                     fd, (unsigned)count, (long)r, errno);
        if (k > 0)
            write(2, b, (size_t)k);
    }
    return r;
}

ssize_t a11___pread_chk(int fd, void *buf, size_t count, off_t offset,
                        size_t buflen)
{
    (void)buflen;
    return pread(fd, buf, count, offset);
}

ssize_t a11___write_chk(int fd, const void *buf, size_t count,
                        size_t buflen)
{
    (void)buflen;
    return write(fd, buf, count);
}
char *a11___gnu_strerror_r(int errnum, char *buf, size_t len)
{
    const char *m = q_strerror ? q_strerror(errnum) : 0;
    size_t i = 0;
    if (!m)
        m = "unknown error";
    if (!buf || !len)
        return (char *)m;
    while (m[i] && i + 1 < len) {
        buf[i] = m[i];
        i++;
    }
    buf[i] = 0;
    return buf;
}

int a11_strerror_r(int errnum, char *buf, size_t len)
{
    a11___gnu_strerror_r(errnum, buf, len);
    return 0;
}

int a11_getsockname(int fd, struct sockaddr *addr, socklen_t *len)
{
    if (!q_getsockname) {
        errno = ENOSYS;
        return -1;
    }
    return q_getsockname(fd, addr, len);
}

int a11_getpeername(int fd, struct sockaddr *addr, socklen_t *len)
{
    if (!q_getpeername) {
        errno = ENOSYS;
        return -1;
    }
    return q_getpeername(fd, addr, len);
}

int a11_accept(int fd, struct sockaddr *addr, socklen_t *len)
{
    int r;
    if (!q_accept) {
        errno = ENOSYS;
        return -1;
    }
    r = q_accept(fd, addr, len);
    {
        char b[128];
        int n = snprintf(b, sizeof(b),
                         "ACCEPT fd=%d -> %d errno=%d\n", fd, r, errno);
        if (n > 0)
            write(2, b, (size_t)n);
    }
    return r;
}

/* Android's libcore writes the zygote command with send(..., MSG_NOSIGNAL).
 * MSG_NOSIGNAL (0x4000) is a Linux bit; QNX rejects the unknown flag with
 * EINVAL, which surfaces as "Error connecting to zygote". */
#define A11_MSG_NOSIGNAL 0x4000

ssize_t a11_send(int fd, const void *buf, size_t len, int flags)
{
    ssize_t r;
    if (!q_send) {
        errno = ENOSYS;
        return -1;
    }
    r = q_send(fd, buf, len, flags & ~A11_MSG_NOSIGNAL);
    if (r < 0) {
        char b[160];
        int n = snprintf(b, sizeof(b),
                         "SENDFAIL fd=%d flags=%x len=%u errno=%d\n",
                         fd, flags, (unsigned)len, errno);
        if (n > 0)
            write(2, b, (size_t)n);
    }
    return r;
}

ssize_t a11_recv(int fd, void *buf, size_t len, int flags)
{
    if (!q_recv) {
        errno = ENOSYS;
        return -1;
    }
    return q_recv(fd, buf, len, flags);
}

ssize_t a11_sendmsg(int fd, const struct msghdr *msg, int flags)
{
    /* QNX sendmsg() rejects the bionic msghdr used by LocalSocketImpl's
     * writeba_native (EINVAL).  The zygote command path has no ancillary
     * data, so send each iovec with send() instead. */
    size_t i;
    ssize_t total = 0;
    if (!msg)
        return a11_send(fd, 0, 0, flags);
    if (msg->msg_control && msg->msg_controllen) {
        char b[128];
        int n = snprintf(b, sizeof(b),
                         "SENDMSGCTL fd=%d len=%u dropped\n",
                         fd, (unsigned)msg->msg_controllen);
        if (n > 0)
            write(2, b, (size_t)n);
    }
    for (i = 0; i < (size_t)msg->msg_iovlen; i++) {
        ssize_t r = a11_send(fd, msg->msg_iov[i].iov_base,
                             msg->msg_iov[i].iov_len, flags);
        if (r < 0)
            return total > 0 ? total : r;
        total += r;
        if ((size_t)r < msg->msg_iov[i].iov_len)
            break;
    }
    return total;
}

ssize_t a11_recvmsg(int fd, struct msghdr *msg, int flags)
{
    if (!q_recvmsg) {
        errno = ENOSYS;
        return -1;
    }
    return q_recvmsg(fd, msg, flags);
}

int a11_getsockopt(int fd, int level, int optname, void *optval,
                   socklen_t *optlen)
{
    /* Android's SO_DOMAIN (SOL_SOCKET=1, optname=39) has no QNX
     * equivalent.  LocalSocketImpl.accept() uses it to decide whether the
     * accepted fd belongs to an inet socket; without an answer it tears
     * down the zygote command loop with "getsockopt failed: EINVAL". */
    /* QNX has no SO_PEERCRED.  ZygoteConnection asks for the peer's
     * pid/uid/gid to set the child's process group; report the zygote's own
     * pid and the Android system uid. */
    if (level == 1 && optname == 17) {          /* SO_PEERCRED */
        int *u = (int *)optval;
        if (!optval || !optlen ||
            *optlen < (socklen_t)(3 * sizeof(int))) {
            errno = EINVAL;
            return -1;
        }
        u[0] = (int)getpid();
        u[1] = 1000;
        u[2] = 1000;
        *optlen = (socklen_t)(3 * sizeof(int));
        return 0;
    }
    if (level == 1 && optname == 39) {
        struct sockaddr_storage ss;
        socklen_t sl = sizeof(ss);
        int domain = 1;                 /* AF_UNIX */
        if (!optval || !optlen || *optlen < (socklen_t)sizeof(int)) {
            errno = EINVAL;
            return -1;
        }
        memset(&ss, 0, sizeof(ss));
        if (q_getsockname && q_getsockname(fd, (struct sockaddr *)&ss, &sl) == 0)
            domain = (int)ss.ss_family;
        *(int *)optval = domain;
        *optlen = sizeof(int);
        return 0;
    }
    if (!q_getsockopt) {
        errno = ENOSYS;
        return -1;
    }
    return q_getsockopt(fd, level, optname, optval, optlen);
}

int a11_setsockopt(int fd, int level, int optname, const void *optval,
                   socklen_t optlen)
{
    /* ZygoteConnection sets both socket timeouts on the accepted AF_UNIX
     * fd.  QNX's SO_RCVTIMEO/SO_SNDTIMEO values (and its SOL_SOCKET) differ
     * from bionic's, so the call fails EINVAL and zygote aborts the command
     * loop.  The timeout is only a safety net for a stuck peer; accept the
     * setting without applying it. */
    if (level == 1 && (optname == 20 || optname == 21))
        return 0;
    if (!q_setsockopt) {
        errno = ENOSYS;
        return -1;
    }
    return q_setsockopt(fd, level, optname, optval, optlen);
}

/* QNX does not implement SOCK_SEQPACKET for AF_UNIX; Android's
 * InputChannel relies on it.  Stream sockets preserve the required
 * connected-pair semantics for bring-up. */
int a11_socketpair(int domain, int type, int protocol, int *sv)
{
    int r;
    if (!q_socketpair) {
        void *h = dlopen("libsocket.so.3", RTLD_NOW);
        if (h)
            q_socketpair = (int (*)(int, int, int, int *))
                dlsym(h, "socketpair");
    }
    if (!q_socketpair)
        return -1;
    r = q_socketpair(domain, type & 0xf, protocol, sv);
    if (r != 0 && (type & 0xf) == 5)
        r = q_socketpair(domain, (type & ~0xf) | 1, protocol, sv);
    return r;
}

int a11_madvise(void *addr, size_t len, int advice)
{
    /* ART's kMadviseZeroes users are patched at the source instead
     * (ZeroAndReleasePages / MemMap::MadviseDontNeedAndZero in
     * libartbase.so), so the generic shim stays a hint-only no-op. */
    (void)addr; (void)len; (void)advice;
    return 0;
}

/* The Android runtime must believe it runs as SYSTEM_UID (1000), otherwise
 * system_server's own permission checks fail (e.g. MANAGE_USERS while
 * starting OverlayManagerService).  The QNX process still runs as the real
 * devuser uid for file access; only the Android-visible identity changes.
 *
 * App children go through the real Zygote ForkAndSpecializeCommon, which
 * calls setgroups/setresgid/setresuid; as devuser those would fail and
 * Zygote aborts the child.  The shims below succeed and record the target
 * identity so Process.myUid()/myGid() report the app's uid.  Defaults stay
 * 1000 so the system_server child needs no extra call. */
static int a11_fake_uid = 1000;
static int a11_fake_gid = 1000;

int a11_getuid(void)
{
    return a11_fake_uid;
}

int a11_geteuid(void)
{
    return a11_fake_uid;
}

int a11_getgid(void)
{
    return a11_fake_gid;
}

int a11_getegid(void)
{
    return a11_fake_gid;
}

int a11_setuid(unsigned int uid)
{
    a11_fake_uid = (int)uid;
    return 0;
}

int a11_setgid(unsigned int gid)
{
    a11_fake_gid = (int)gid;
    return 0;
}

int a11_setreuid(unsigned int ruid, unsigned int euid)
{
    (void)ruid;
    a11_fake_uid = (int)euid;
    return 0;
}

int a11_setregid(unsigned int rgid, unsigned int egid)
{
    (void)rgid;
    a11_fake_gid = (int)egid;
    return 0;
}

int a11_setresuid(unsigned int ruid, unsigned int euid, unsigned int suid)
{
    (void)ruid;
    (void)suid;
    a11_fake_uid = (int)euid;
    return 0;
}

int a11_setresgid(unsigned int rgid, unsigned int egid, unsigned int sgid)
{
    (void)rgid;
    (void)sgid;
    a11_fake_gid = (int)egid;
    return 0;
}

int a11_setgroups(unsigned int n, const unsigned int *list)
{
    (void)n;
    (void)list;
    return 0;
}

int a11_personality(unsigned int persona)
{
    (void)persona;
    return 0;
}

/* The app-child specialization path treats failures from these as fatal.
 * QNX has no Linux mount namespaces/cgroups, so make them benign no-ops:
 * the process keeps the staged root and the Android-visible paths are
 * already present there.  (Real storage mounting is vold's job, and vold
 * is absent on this bring-up.) */
int a11_set_sched_policy(int tid, int policy)
{
    (void)tid;
    (void)policy;
    return 0;
}

int a11_set_cpuset_policy(int tid, int policy)
{
    (void)tid;
    (void)policy;
    return 0;
}

int a11_unshare(int flags)
{
    (void)flags;
    return 0;
}

int a11_mount(const char *source, const char *target, const char *fstype,
              unsigned long flags, const void *data)
{
    (void)source;
    (void)target;
    (void)fstype;
    (void)flags;
    (void)data;
    return 0;
}

int a11_umount2(const char *target, int flags)
{
    (void)target;
    (void)flags;
    return 0;
}

int a11_fs_prepare_dir(const char *path, unsigned int mode,
                       unsigned int uid, unsigned int gid)
{
    (void)path;
    (void)mode;
    (void)uid;
    (void)gid;
    return 0;
}

/* Zygote's DetachDescriptors() replaces inherited zygote fds with /dev/null
 * using dup3(); if it fails the child is killed before postForkChild runs.
 * QNX has dup2 but no dup3. */
int a11_dup3(int oldfd, int newfd, int flags)
{
    if (oldfd == newfd) {
        errno = EINVAL;
        return -1;
    }
    if (dup2(oldfd, newfd) < 0)
        return -1;
    if (flags & 0x80000)        /* O_CLOEXEC */
        a11_fcntl(newfd, 2 /* F_SETFD */, 1 /* FD_CLOEXEC */);
    return newfd;
}

int a11_prctl(int option, unsigned long a2, unsigned long a3,
              unsigned long a4, unsigned long a5)
{
    (void)a2; (void)a3; (void)a4; (void)a5;
    /* PR_SET_VMA (0x53564d41) and the usual name/dumpable ops are benign. */
    switch (option) {
    case 0x53564d41:  /* PR_SET_VMA */
    case 15:          /* PR_SET_NAME */
    case 16:          /* PR_GET_NAME */
    case 1:           /* PR_SET_PDEATHSIG */
    case 2:           /* PR_GET_PDEATHSIG */
    case 4:           /* PR_SET_DUMPABLE */
    case 3:           /* PR_GET_DUMPABLE */
    case 38:          /* PR_SET_NO_NEW_PRIVS */
    case 39:          /* PR_GET_NO_NEW_PRIVS */
        return 0;
    default:
        return 0;
    }
}

void *a11___aeabi_read_tp(void)
{
    extern void *a11_current_tls(void);
    return a11_current_tls();
}

/* Per-thread bionic TLS lives in QNX's reserved TLS field (__reserved3 at
 * offset 0x38).  QNX does not use TPIDRURW for its own TLS, but the kernel
 * resets that register on context switch, so we cannot keep it there.
 * Instead, libart's TLS reads return 0 and the probe's SIGSEGV fixup emulates
 * each slot access using this block. */


void *a11_current_tls(void)
{
    if (!g_tls_key_ready)
        return 0;
    return pthread_getspecific(g_tls_key);
}

void a11_install_tls(void)
{
    unsigned int *b;
    char msg[96];
    int n;
    if (!g_tls_key_ready) {
        if (pthread_key_create(&g_tls_key, 0) != 0)
            return;
        g_tls_key_ready = 1;
    }
    b = (unsigned int *)pthread_getspecific(g_tls_key);
    if (!b) {
        b = (unsigned int *)malloc(256);
        if (!b)
            return;
        memset(b, 0, 256);
        b[0] = (unsigned int)(unsigned long)b;
        pthread_setspecific(g_tls_key, b);
        n = snprintf(msg, sizeof(msg), "A11TLS key=%u blk=%p\n",
                     (unsigned)g_tls_key, (void *)b);
        if (n > 0)
            write(2, msg, (size_t)n);
    }
    /* Publish the block where libart's patched TLS stubs read it:
     * QNX's __tls()->__reserved3 at offset 0x38. */
    if (q___tls) {
        void *t = q___tls();
        if (t)
            *(void **)((char *)t + 0x38) = b;
    }
}

struct a11_start_arg {
    void *(*start)(void *);
    void *arg;
};

static void *a11_thread_entry(void *p)
{
    struct a11_start_arg *sa = (struct a11_start_arg *)p;
    void *(*start)(void *) = sa->start;
    void *arg = sa->arg;
    free(sa);
    {
        unsigned sp;
        char b[128];
        int n;
        __asm__ __volatile__("mov %0, sp" : "=r"(sp));
        n = snprintf(b, sizeof(b), "THREADSP sp=%08x start=%p\n",
                     sp, (void *)start);
        if (n > 0)
            write(2, b, (size_t)n);
    }
    a11_install_tls();
    return start(arg);
}

int a11___getcpu(unsigned *cpu, unsigned *node, void *tcache)
{
    (void)tcache;
    if (cpu)
        *cpu = 0;
    if (node)
        *node = 0;
    return 0;
}

/* ---- Linux futex on top of QNX mutex/cond buckets ----
 * ART's thread pool, suspend/resume and condition variables all use raw
 * futex syscalls.  QNX has no equivalent, so waits are implemented as
 * per-address condition variables.  Broadcast-based wakeups are safe:
 * every ART waiter re-checks its predicate after waking. */
#define FUTEX_BUCKETS 64
struct futex_bucket {
    pthread_mutex_t mu;
    pthread_cond_t cv;
    int waiters;
};
static struct futex_bucket g_futex[FUTEX_BUCKETS];
static pthread_mutex_t g_futex_init_mu = PTHREAD_MUTEX_INITIALIZER;
static int g_futex_ready;

static void futex_init(void)
{
    int i;
    if (g_futex_ready)
        return;
    pthread_mutex_lock(&g_futex_init_mu);
    if (!g_futex_ready) {
        for (i = 0; i < FUTEX_BUCKETS; i++) {
            pthread_mutex_init(&g_futex[i].mu, 0);
            pthread_cond_init(&g_futex[i].cv, 0);
        }
        g_futex_ready = 1;
    }
    pthread_mutex_unlock(&g_futex_init_mu);
}

static unsigned futex_bucket(const void *addr)
{
    return ((unsigned long)addr >> 2) & (FUTEX_BUCKETS - 1);
}

static long futex_op(volatile int *uaddr, int op, int val,
                     const struct timespec *timeout, volatile int *uaddr2,
                     int val3)
{
    int cmd = op & 0x7f;
    unsigned b1 = futex_bucket((const void *)uaddr);
    struct futex_bucket *f1 = &g_futex[b1];

    futex_init();
    if (cmd == 0 || cmd == 9) {           /* FUTEX_WAIT / WAIT_BITSET */
        int rc = 0;
        if (*(volatile int *)uaddr != val)
            return -11;                   /* EAGAIN */
        pthread_mutex_lock(&f1->mu);
        if (*(volatile int *)uaddr != val) {
            pthread_mutex_unlock(&f1->mu);
            return -11;
        }
        f1->waiters++;
        if (timeout) {
            struct timespec now, abs;
            clock_gettime(CLOCK_REALTIME, &now);
            abs.tv_sec = now.tv_sec + timeout->tv_sec;
            abs.tv_nsec = now.tv_nsec + timeout->tv_nsec;
            if (abs.tv_nsec >= 1000000000L) {
                abs.tv_nsec -= 1000000000L;
                abs.tv_sec++;
            }
            rc = pthread_cond_timedwait(&f1->cv, &f1->mu, &abs);
        } else {
            pthread_cond_wait(&f1->cv, &f1->mu);
        }
        f1->waiters--;
        pthread_mutex_unlock(&f1->mu);
        return (rc == ETIMEDOUT) ? -110 : 0;   /* ETIMEDOUT */
    }
    if (cmd == 1 || cmd == 10) {          /* FUTEX_WAKE / WAKE_BITSET */
        int n, woke;
        pthread_mutex_lock(&f1->mu);
        n = f1->waiters;
        if (n > 0)
            pthread_cond_broadcast(&f1->cv);
        pthread_mutex_unlock(&f1->mu);
        woke = n;
        if (val >= 0 && woke > val)
            woke = val;
        return woke;
    }
    if (cmd == 3 || cmd == 4) {           /* FUTEX_REQUEUE / CMP_REQUEUE */
        int n = 0;
        if (cmd == 4 && *(volatile int *)uaddr != val3)
            return -11;
        pthread_mutex_lock(&f1->mu);
        n = f1->waiters;
        if (n > 0)
            pthread_cond_broadcast(&f1->cv);
        pthread_mutex_unlock(&f1->mu);
        if (uaddr2) {
            unsigned b2 = futex_bucket((const void *)uaddr2);
            struct futex_bucket *f2 = &g_futex[b2];
            pthread_mutex_lock(&f2->mu);
            if (f2->waiters > 0)
                pthread_cond_broadcast(&f2->cv);
            n += f2->waiters;
            pthread_mutex_unlock(&f2->mu);
        }
        return n;
    }
    return 0;
}

int a11_ioctl(int fd, unsigned long req, void *arg);

long a11_syscall(long number, ...)
{
    va_list ap;
    long a = 0, b = 0, c = 0, d = 0, e = 0, f = 0;
    static int logged;

    va_start(ap, number);
    a = va_arg(ap, long);
    b = va_arg(ap, long);
    c = va_arg(ap, long);
    d = va_arg(ap, long);
    e = va_arg(ap, long);
    f = va_arg(ap, long);
    va_end(ap);

    if (!logged) {
        char msg[32];
        int n = 0;
        char tmp[16];
        int k = 0;
        unsigned long v = (unsigned long)number;
        logged = 1;
        write(2, "SYSCALL ", 8);
        do { tmp[k++] = '0' + (v % 10); v /= 10; } while (v);
        while (k) msg[n++] = tmp[--k];
        write(2, msg, (size_t)n);
        write(2, "\n", 1);
    }

    switch (number) {
    case 224:  /* gettid */
        return q_gettid ? q_gettid() : 1;
    case 164:  /* setresuid */
        a11_fake_uid = (int)b;
        return 0;
    case 165:  /* getresuid */
        return 0;
    case 170:  /* setresgid */
        a11_fake_gid = (int)b;
        return 0;
    case 171:  /* getresgid */
        return 0;
    case 203:  /* setreuid */
        a11_fake_uid = (int)b;
        return 0;
    case 204:  /* setregid */
        a11_fake_gid = (int)b;
        return 0;
    case 206:  /* setgroups */
        return 0;
    case 213:  /* setuid */
        a11_fake_uid = (int)a;
        return 0;
    case 214:  /* setgid */
        a11_fake_gid = (int)a;
        return 0;
    case 172:  /* prctl */
        return a11_prctl((int)a, (unsigned long)b, (unsigned long)c,
                         (unsigned long)d, (unsigned long)e);
    case 220:  /* madvise */
        return 0;
    case 192:  /* mmap2 */
        return (long)(intptr_t)a11___mmap2((void *)a, (size_t)b, (int)c,
                                           (int)d, (int)e, (unsigned long)f);
    case 256:  /* set_tid_address */
        return 1;
    case 240:  /* futex */
    {
        long r = futex_op((volatile int *)a, (int)b, (int)c,
                          (const struct timespec *)d,
                          (volatile int *)e, (int)f);
        if (r < 0) {
            errno = (int)-r;
            return -1;
        }
        return r;
    }
    case 241:  /* sched_setaffinity */
        return 0;
    case 242:  /* sched_getaffinity */
        return 0;
    case 54:   /* ioctl */
        return a11_ioctl((int)a, (unsigned long)b, (void *)c);
    case 55:   /* fcntl */
        return a11_fcntl((int)a, (int)b, c);
    case 281:  /* socket */
        return q_socket ? q_socket((int)a, (int)b & 0xf, (int)c) : -1;
    case 282:  /* bind */
        return a11_bind((int)a, (const void *)b, (unsigned int)c);
    case 283:  /* connect */
        return a11_connect((int)a, (const void *)b, (unsigned int)c);
    case 288:  /* socketpair */
        return a11_socketpair((int)a, (int)b & 0xf, (int)c, (int *)d);
    case 5:    /* open */
        return a11_open((const char *)a, (int)b, (int)c);
    case 322:  /* openat */
    {
        const char *path = (const char *)b;
        if (path && path[0] == '/' &&
            (!strcmp(path, "/dev/urandom") || !strcmp(path, "/dev/random")))
            return a11_open_random_fd((int)c, (int)d);
        if (path && path[0] == '/')
            return a11_open(path, (int)c, (int)d);
        return a11_openat((int)a, path, (int)c, (int)d);
    }
    case 384:  /* getrandom */
    {
        long rr = (long)a11_getrandom((void *)a, (size_t)b, (unsigned)c);
        char sb[128];
        int sbn = snprintf(sb, sizeof(sb),
                           "SYSCALL384 len=%u -> %ld errno=%d\n",
                           (unsigned)b, rr, errno);
        if (sbn > 0)
            write(2, sb, (size_t)sbn);
        return rr;
    }
    case 3:    /* read */
        return q_read ? q_read((int)a, (void *)b, (size_t)c) : -1;
    case 4:    /* write */
        return q_write ? q_write((int)a, (const void *)b, (size_t)c) : -1;
    case 6:    /* close */
        return q_close ? q_close((int)a) : -1;
    default:
        return -1;
    }
}

/* eventfd is Linux-specific.  Emulate it with a pipe: the caller gets the
 * read end, while write() to that fd is redirected to the private write end.
 * epoll therefore still sees the wakeup. */
#define A11_MAX_EFD 128
static struct {
    int rfd, wfd;
} g_efd[A11_MAX_EFD];
static int g_efd_n;

static int a11_efd_write_end(int fd)
{
    int i;
    for (i = 0; i < g_efd_n; i++) {
        if (g_efd[i].rfd == fd)
            return g_efd[i].wfd;
    }
    return -1;
}

int a11_eventfd(unsigned int initval, int flags)
{
    int p[2];
    if (g_efd_n >= A11_MAX_EFD) {
        errno = EMFILE;
        return -1;
    }
    if (pipe(p) != 0)
        return -1;
    fcntl(p[0], F_SETFL, O_NONBLOCK);
    fcntl(p[1], F_SETFL, O_NONBLOCK);
    if (flags & 0x80000)    /* EFD_CLOEXEC */
        fcntl(p[0], F_SETFD, FD_CLOEXEC);
    g_efd[g_efd_n].rfd = p[0];
    g_efd[g_efd_n].wfd = p[1];
    g_efd_n++;
    if (initval) {
        unsigned long long v = initval;
        if (q_write)
            q_write(p[1], &v, 8);
    }
    return p[0];
}

/* Bionic eventfd_write/read: the eventfd counter is an 8-byte value.  The
 * emulation backs it with a non-blocking pipe, so these are just 8-byte
 * transfers to/from the hidden write end. */
int a11_eventfd_write(int fd, unsigned long long value)
{
    int w = a11_efd_write_end(fd);
    if (w < 0) {
        errno = EBADF;
        return -1;
    }
    if (q_write && q_write(w, &value, 8) == 8)
        return 0;
    if (errno == 0)
        errno = EAGAIN;
    return -1;
}

int a11_eventfd_read(int fd, unsigned long long *value)
{
    if (a11_efd_write_end(fd) < 0) {
        errno = EBADF;
        return -1;
    }
    if (!value) {
        errno = EFAULT;
        return -1;
    }
    if (q_read && q_read(fd, value, 8) == 8)
        return 0;
    if (errno == 0)
        errno = EAGAIN;
    return -1;
}

int eventfd_write(int fd, unsigned long long value)
{
    return a11_eventfd_write(fd, value);
}

int eventfd_read(int fd, unsigned long long *value)
{
    return a11_eventfd_read(fd, value);
}

ssize_t a11_read(int fd, void *buf, size_t n)
{
    extern int a11_rand_fd_owned(int fd);
    if (a11_rand_fd_owned(fd)) {
        ssize_t rr = a11_getrandom(buf, n, 0);
        char rb[128];
        int rn = snprintf(rb, sizeof(rb),
                          "READRAND fd=%d n=%u -> %ld\n",
                          fd, (unsigned)n, (long)rr);
        if (rn > 0)
            write(2, rb, (size_t)rn);
        if (rr >= 0)
            return rr;
    }
    if (fd == 61 || fd == 76) {
        long rr = q_read ? q_read(fd, buf, n) : -1;
        char rb[128];
        int rn = snprintf(rb, sizeof(rb),
                          "READ fd=%d n=%u -> %ld errno=%d\n",
                          fd, (unsigned)n, rr, errno);
        if (rn > 0)
            write(2, rb, (size_t)rn);
        return (ssize_t)rr;
    }
    if (a11_efd_write_end(fd) >= 0) {
        if (n < 8) {
            errno = EINVAL;
            return -1;
        }
        return q_read ? (ssize_t)q_read(fd, buf, 8) : -1;
    }
    {
        long rr = q_read ? q_read(fd, buf, n) : -1;
        if (rr < 0 && errno == EBADF) {
            char rb[128];
            int rn = snprintf(rb, sizeof(rb),
                              "READFAIL fd=%d n=%u errno=%d\n",
                              fd, (unsigned)n, errno);
            if (rn > 0)
                write(2, rb, (size_t)rn);
        }
        return (ssize_t)rr;
    }
}

ssize_t a11_write(int fd, const void *buf, size_t n)
{
    int w = a11_efd_write_end(fd);
    if (w >= 0)
        return q_write ? (ssize_t)q_write(w, buf, n) : -1;
    return q_write ? (ssize_t)q_write(fd, buf, n) : -1;
}

/* QNX has no epoll(); implement the level-triggered subset used by libutils
 * and libbinder on top of poll(). */
struct a11_epoll_event {
    uint32_t events;
    uint64_t data;
} __attribute__((packed));

#define A11_MAX_EPOLL 64
#define A11_MAX_EPOLL_ITEMS 32
#define A11_EPOLL_HANDLE_BASE 0x7e000000
struct a11_epoll_ent {
    int fd;
    uint32_t events;
    uint64_t data;
};
struct a11_epoll {
    int handle;
    int n;
    struct a11_epoll_ent items[A11_MAX_EPOLL_ITEMS];
};
static struct a11_epoll g_epolls[A11_MAX_EPOLL];
static int g_epoll_n;

static struct a11_epoll *a11_epoll_find(int fd)
{
    int i;
    for (i = 0; i < g_epoll_n; i++) {
        if (g_epolls[i].handle == fd)
            return &g_epolls[i];
    }
    return 0;
}

int a11_epoll_create1(int flags)
{
    (void)flags;
    if (g_epoll_n >= A11_MAX_EPOLL) {
        errno = EMFILE;
        { static const char m[] = "EPOLLCREATE: table full\n"; write(2, m, sizeof(m)-1); }
        return -1;
    }
    g_epolls[g_epoll_n].handle = A11_EPOLL_HANDLE_BASE + g_epoll_n;
    g_epolls[g_epoll_n].n = 0;
    g_epoll_n++;
    {
        char b[96];
        int n = snprintf(b, sizeof(b), "EPOLLCREATE: fd=%x n=%d\n",
                         g_epolls[g_epoll_n - 1].handle, g_epoll_n);
        if (n > 0)
            write(2, b, (size_t)n);
    }
    return g_epolls[g_epoll_n - 1].handle;
}

int a11_epoll_create(int size)
{
    (void)size;
    return a11_epoll_create1(0);
}

int a11_epoll_ctl(int epfd, int op, int fd, void *event)
{
    struct a11_epoll *e = a11_epoll_find(epfd);
    struct a11_epoll_event *ev = (struct a11_epoll_event *)event;
    int i;
    if (!e) {
        errno = EBADF;
        return -1;
    }
    if (op == 1) {      /* EPOLL_CTL_ADD */
        if (e->n >= A11_MAX_EPOLL_ITEMS) {
            errno = ENOSPC;
            return -1;
        }
        e->items[e->n].fd = fd;
        e->items[e->n].events = ev ? ev->events : 0;
        e->items[e->n].data = ev ? ev->data : 0;
        e->n++;
        return 0;
    }
    for (i = 0; i < e->n; i++) {
        if (e->items[i].fd == fd)
            break;
    }
    if (i == e->n) {
        errno = ENOENT;
        return -1;
    }
    if (op == 3) {      /* EPOLL_CTL_MOD */
        e->items[i].events = ev ? ev->events : 0;
        e->items[i].data = ev ? ev->data : 0;
        return 0;
    }
    if (op == 2) {      /* EPOLL_CTL_DEL */
        e->items[i] = e->items[e->n - 1];
        e->n--;
        return 0;
    }
    errno = EINVAL;
    return -1;
}

int a11_epoll_wait(int epfd, void *events, int maxevents, int timeout)
{
    struct a11_epoll *e = a11_epoll_find(epfd);
    struct pollfd pf[A11_MAX_EPOLL_ITEMS];
    struct a11_epoll_event *out = (struct a11_epoll_event *)events;
    int i, rc, outn = 0;
    if (!e || !events || maxevents <= 0) {
        errno = EINVAL;
        return -1;
    }
    for (i = 0; i < e->n; i++) {
        pf[i].fd = e->items[i].fd;
        pf[i].events = 0;
        if (e->items[i].events & 0x001)
            pf[i].events |= POLLIN;
        if (e->items[i].events & 0x004)
            pf[i].events |= POLLOUT;
        pf[i].revents = 0;
    }
    if (e->n == 0) {
        if (timeout > 0)
            poll(0, 0, timeout);
        return 0;
    }
    rc = poll(pf, (nfds_t)e->n, timeout);
    if (rc < 0)
        return -1;
    for (i = 0; i < e->n && outn < maxevents; i++) {
        short re = pf[i].revents;
        uint32_t ep = 0;
        if (!re)
            continue;
        if (re & (POLLIN | POLLRDNORM | POLLRDBAND))
            ep |= 0x001;
        if (re & POLLOUT)
            ep |= 0x004;
        if (re & POLLERR)
            ep |= 0x008;
        if (re & POLLHUP)
            ep |= 0x010;
        out[outn].events = ep;
        out[outn].data = e->items[i].data;
        outn++;
    }
    return outn;
}

int a11_epoll_pwait(int epfd, void *events, int maxevents, int timeout,
                    const void *sigmask)
{
    (void)sigmask;
    return a11_epoll_wait(epfd, events, maxevents, timeout);
}

/* bionic's mallinfo returns a 40-byte struct (10 x size_t) via an sret
 * pointer.  libart uses it for native-heap accounting; zeros are fine. */
void *a11_mallinfo(void *ret)
{
    if (ret)
        memset(ret, 0, 40);
    return ret;
}

int a11_clock_gettime(int clk, void *ts)
{
    /* bionic: REALTIME=0 MONOTONIC=1 CPUTIME=2 THREAD=3 RAW=4
     *         REALTIME_COARSE=5 MONOTONIC_COARSE=6 BOOTTIME=7
     * QNX:    REALTIME=0 SOFTTIME=1 MONOTONIC=2 CPUTIME=3 THREAD=4 */
    static const int map[8] = {0, 2, 3, 4, 2, 0, 2, 2};
    if (clk >= 0 && clk < 8)
        clk = map[clk];
    return clock_gettime(clk, (struct timespec *)ts);
}

/* Android's RESERVED-namespace LocalSocket names are Linux abstract sockets
 * ("\0name"); QNX only has filesystem Unix sockets.  Map them into our
 * staging directory, where the fake installd (and friends) listen. */
static int a11_map_un(const void *addr, char *buf, size_t bufsz)
{
    const struct sockaddr_un *un = (const struct sockaddr_un *)addr;
    const char *p;
    const char *run = a11_run();
    /* Android's libcore builds a Linux-layout sockaddr_un (2-byte family at
     * offset 0) and passes it to connect(); our QNX headers put a sun_len byte
     * first and the family at offset 1, so un->sun_family reads 0 for Android
     * callers.  Accept either layout (AF_UNIX == 1 on both). */
    if (!addr)
        return 0;
    if (((const unsigned char *)addr)[0] != AF_UNIX &&
        un->sun_family != AF_UNIX)
        return 0;
    p = un->sun_path;
    if (p[0] == '\0')
        p++;
    if (strstr(p, "installd")) {
        snprintf(buf, bufsz, "%s/installd.sock", run);
        return 1;
    }
    /* Android's RESERVED-namespace LocalSocket names (zygote,
     * usap_pool_primary, ...) resolve to /dev/socket/<name> on Linux.
     * QNX's /dev/socket is read-only devfs, so redirect them into the
     * staging directory where our probe/zygote binds them.  Only take the
     * redirect when the staged socket exists; otherwise leave QNX's own
     * /dev/socket paths alone. */
    if (strncmp(p, "/dev/socket/", 12) == 0 && p[12]) {
        snprintf(buf, bufsz, "%s/%s.sock", run, p + 12);
        if (access(buf, F_OK) == 0)
            return 1;
        return 0;
    }
    if (un->sun_path[0] == '\0' && p[0]) {
        snprintf(buf, bufsz, "%s/%s.sock", run, p);
        return 1;
    }
    return 0;
}

int a11_connect(int fd, const void *addr, unsigned int len)
{
    char path[160];
    {
        static int shown;
        if (shown < 3) {
            const struct sockaddr_un *u = (const struct sockaddr_un *)addr;
            char b[160];
            int n = snprintf(b, sizeof(b),
                             "CONNECTANY fd=%d fam=%d path=%.60s\n",
                             fd, addr ? (int)u->sun_family : -1,
                             addr ? u->sun_path : "(null)");
            if (n > 0)
                write(2, b, (size_t)n);
            shown++;
        }
    }
    if (a11_map_un(addr, path, sizeof(path))) {
        struct sockaddr_un q;
        int rc;
        memset(&q, 0, sizeof(q));
        q.sun_family = AF_UNIX;
        strncpy(q.sun_path, path, sizeof(q.sun_path) - 1);
        q.sun_len = (unsigned char)(sizeof(q) - sizeof(q.sun_path) +
                                    strlen(path) + 1);
        rc = q_connect ? q_connect(fd, &q, sizeof(q)) : -1;
        {
            static int shown;
            if (!shown) {
                char b[192];
                int n = snprintf(b, sizeof(b),
                                 "CONNECTMAP %s rc=%d errno=%d\n",
                                 path, rc, rc ? errno : 0);
                if (n > 0)
                    write(2, b, (size_t)n);
                shown = 1;
            }
        }
        return rc;
    }
    /* Any unmapped Android AF_UNIX address still has the Linux layout
     * (family at offset 0, no sun_len).  QNX's connect() expects its own
     * sockaddr_un (sun_len at offset 0, family at offset 1).  Passing the
     * Linux layout through made QNX _connect_ctrl SIGBUS on optional
     * daemon sockets such as lmkd.  Convert it and let QNX return ENOENT. */
    if (addr) {
        const struct sockaddr_un *u = (const struct sockaddr_un *)addr;
        if (((const unsigned char *)addr)[0] == AF_UNIX ||
            u->sun_family == AF_UNIX) {
            const char *p = u->sun_path;
            struct sockaddr_un q;
            if (p[0] == '\0')
                p++;
            memset(&q, 0, sizeof(q));
            q.sun_family = AF_UNIX;
            strncpy(q.sun_path, p, sizeof(q.sun_path) - 1);
            q.sun_len = (unsigned char)(sizeof(q) - sizeof(q.sun_path) +
                                        strlen(p) + 1);
            return q_connect ? q_connect(fd, &q, sizeof(q)) : -1;
        }
    }
    return q_connect ? q_connect(fd, addr, len) : -1;
}

int a11_bind(int fd, const void *addr, unsigned int len)
{
    char path[160];
    if (a11_map_un(addr, path, sizeof(path))) {
        struct sockaddr_un q;
        memset(&q, 0, sizeof(q));
        q.sun_family = AF_UNIX;
        strncpy(q.sun_path, path, sizeof(q.sun_path) - 1);
        q.sun_len = (unsigned char)(sizeof(q) - sizeof(q.sun_path) +
                                    strlen(path) + 1);
        return q_bind ? q_bind(fd, &q, sizeof(q)) : -1;
    }
    return q_bind ? q_bind(fd, addr, len) : -1;
}

int a11___connect(int fd, const void *addr, unsigned int len)
{
    return a11_connect(fd, addr, len);
}

int a11___bind(int fd, const void *addr, unsigned int len)
{
    return a11_bind(fd, addr, len);
}

#define A11_FD_PATH_MAX 1024
static char *g_fd_paths[A11_FD_PATH_MAX];

static void a11_fd_path_set(int fd, const char *path)
{
    char *copy;
    size_t n;
    if (fd < 0 || fd >= A11_FD_PATH_MAX || !path)
        return;
    n = strlen(path) + 1;
    copy = (char *)malloc(n);
    if (!copy)
        return;
    memcpy(copy, path, n);
    free(g_fd_paths[fd]);
    g_fd_paths[fd] = copy;
}

static const char *a11_fd_path_get(int fd)
{
    if (fd < 0 || fd >= A11_FD_PATH_MAX)
        return 0;
    return g_fd_paths[fd];
}

static void a11_fd_path_del(int fd)
{
    if (fd < 0 || fd >= A11_FD_PATH_MAX)
        return;
    free(g_fd_paths[fd]);
    g_fd_paths[fd] = 0;
}

int a11_close(int fd)
{
    int i;
    a11_fd_path_del(fd);
    if (a11_rand_fd_owned(fd)) {
        char cb[96];
        int cn = snprintf(cb, sizeof(cb), "CLOSERAND fd=%d\n", fd);
        if (cn > 0)
            write(2, cb, (size_t)cn);
        a11_rand_fd_forget(fd);
    }
    if (fd == 61 || fd == 76) {
        char cb[96];
        int cn = snprintf(cb, sizeof(cb), "CLOSE fd=%d\n", fd);
        if (cn > 0)
            write(2, cb, (size_t)cn);
    }
    a11_unlink_ashmem_fd(fd);
    for (i = 0; i < g_epoll_n; i++) {
        if (g_epolls[i].handle == fd) {
            g_epolls[i] = g_epolls[g_epoll_n - 1];
            g_epoll_n--;
            return 0;
        }
    }
    for (i = 0; i < g_efd_n; i++) {
        if (g_efd[i].rfd == fd) {
            if (q_close)
                q_close(g_efd[i].wfd);
            g_efd[i] = g_efd[g_efd_n - 1];
            g_efd_n--;
            break;
        }
    }
    return q_close ? q_close(fd) : -1;
}

char *a11___strncpy_chk2(char *dst, const char *src, size_t n,
                        size_t dstlen, size_t srclen)
{
    (void)dstlen;
    (void)srclen;
    if (n)
        strncpy(dst, src, n);
    return dst;
}

char *a11___strncpy_chk(char *dst, const char *src, size_t n, size_t dstlen)
{
    (void)dstlen;
    if (n)
        strncpy(dst, src, n);
    return dst;
}

size_t a11___strlcpy_chk(char *dst, const char *src, size_t size, size_t bos){
    size_t n = 0;
    if (size > bos)
        __chk_fail();
    if (size) {
        while (src[n] && n + 1 < size) {
            dst[n] = src[n];
            n++;
        }
        dst[n] = 0;
    }
    while (src[n])
        n++;
    return n;
}

size_t a11___strlcat_chk(char *dst, const char *src, size_t size, size_t bos)
{
    size_t d = 0, s = 0;
    if (size > bos)
        __chk_fail();
    while (d < size && dst[d])
        d++;
    while (src[s]) {
        if (d + s + 1 < size)
            dst[d + s] = src[s];
        s++;
    }
    if (d < size)
        dst[d + (d + s < size ? s : size - d - 1)] = 0;
    return d + s;
}

struct bsa {
    union {
        void (*handler)(int);
        void (*sigaction_fn)(int, siginfo_t *, void *);
    } u;
    unsigned long sa_mask;
    int sa_flags;
    void (*sa_restorer)(void);
};

int a11_fault_init(void)
{
    return 1;
}

static int bionic_to_qnx_sig(int sig)
{
    switch (sig) {
    case 7:  return 10;   /* SIGBUS */
    case 10: return 16;   /* SIGUSR1 (bionic 10) */
    case 12: return 17;   /* SIGUSR2 (bionic 12) */
    case 16: return 22;   /* SIGSTKFLT -> QNX SIGPOLL/USR? unused */
    case 17: return 18;   /* SIGCHLD */
    case 23: return 21;   /* SIGURG */
    case 24: return 24;   /* SIGXCPU */
    case 25: return 25;   /* SIGXFSZ */
    case 26: return 26;   /* SIGVTALRM */
    case 27: return 27;   /* SIGPROF */
    case 28: return 28;   /* SIGWINCH */
    case 29: return 29;   /* SIGIO */
    case 30: return 30;   /* SIGPWR */
    case 31: return 12;   /* SIGSYS */
    default: return sig;
    }
}

static int qnx_to_bionic_sig(int sig)
{
    switch (sig) {
    case 10: return 7;
    case 16: return 10;
    case 17: return 12;
    case 18: return 17;
    case 21: return 23;
    case 12: return 31;
    default: return sig;
    }
}

int a11_sigaction(int signum, const struct bsa *act, struct bsa *oldact)
{
    struct sigaction qa, qold;
    int r;
    static int logged;

    if (logged < 24) {
        char b[96];
        int n = snprintf(b, sizeof(b), "SIGACT signum=%d handler=%p flags=%x\n",
                         signum, act ? (void *)act->u.sigaction_fn : 0,
                         act ? (unsigned)act->sa_flags : 0);
        if (n > 0)
            write(2, b, (size_t)n);
        logged++;
    }

    if (act && (signum == 11 || signum == 7 || signum == 4 ||
                signum == 8 || signum == 6 || signum == 31)) {
        /* Keep the probe's fault handlers: ART's FaultManager is bypassed and
         * its handler cannot decode QNX siginfo. */
        return 0;
    }

    if (act) {
        memset(&qa, 0, sizeof(qa));
        memset(&qold, 0, sizeof(qold));
        qa.sa_sigaction = act->u.sigaction_fn;
        if (act->sa_flags & 0x00000004) qa.sa_flags |= SA_SIGINFO;
        if (act->sa_flags & 0x00000001) qa.sa_flags |= SA_NOCLDSTOP;
        if (act->sa_flags & 0x00000002) qa.sa_flags |= SA_NOCLDWAIT;
        if (act->sa_flags & 0x40000000) qa.sa_flags |= SA_NODEFER;
        if (act->sa_flags & 0x80000000) qa.sa_flags |= SA_RESETHAND;
        sigemptyset(&qa.sa_mask);
        {
            int i;
            for (i = 1; i < 32; i++)
                if (act->sa_mask & (1UL << (i - 1)))
                    sigaddset(&qa.sa_mask, i);
        }
        r = q_sigaction ? q_sigaction(bionic_to_qnx_sig(signum), &qa, &qold) : -1;
    } else {
        memset(&qold, 0, sizeof(qold));
        r = q_sigaction ? q_sigaction(bionic_to_qnx_sig(signum), 0, &qold) : -1;
    }
    if (oldact) {
        oldact->u.sigaction_fn = qold.sa_sigaction;
        oldact->sa_flags = 0;
        if (qold.sa_flags & SA_SIGINFO) oldact->sa_flags |= 0x00000004;
        if (qold.sa_flags & SA_NOCLDSTOP) oldact->sa_flags |= 0x00000001;
        if (qold.sa_flags & SA_NOCLDWAIT) oldact->sa_flags |= 0x00000002;
        if (qold.sa_flags & SA_NODEFER) oldact->sa_flags |= 0x40000000;
        if (qold.sa_flags & SA_RESETHAND) oldact->sa_flags |= 0x80000000;
        oldact->sa_mask = 0;
        oldact->sa_restorer = 0;
    }
    return r;
}

int a11_posix_memalign(void **memptr, size_t alignment, size_t size)
{
    void *p;
    if (!memptr || alignment < sizeof(void *) ||
        (alignment & (alignment - 1)) != 0)
        return EINVAL;
    p = q_memalign ? q_memalign(alignment, size) : 0;
    if (!p)
        return ENOMEM;
    *memptr = p;
    return 0;
}

void *a11_aligned_alloc(size_t alignment, size_t size)
{
    if (alignment < sizeof(void *) || (alignment & (alignment - 1)) != 0)
        return 0;
    return q_memalign ? q_memalign(alignment, size) : 0;
}

/* ---- bionic pthread_attr_t (24 bytes) on top of QNX ---- */
struct b_attr {
    uint32_t flags;
    void *stack_base;
    uint32_t stack_size;
    uint32_t guard_size;
    int sched_policy;
    int sched_priority;
};

#define ATTR(a) ((struct b_attr *)(a))

int a11_pthread_attr_init(void *a)
{
    memset(a, 0, sizeof(struct b_attr));
    ATTR(a)->guard_size = 4096;
    return 0;
}

int a11_pthread_attr_destroy(void *a) { (void)a; return 0; }

int a11_pthread_attr_setstacksize(void *a, size_t size)
{
    /* Android defaults to 1 MB stacks.  On QNX the 32-bit process data /
     * address space is the scarce resource; many system_server service
     * threads at 1 MB each contributed to the mmap/pthread EAGAINs.  Cap
     * the stack at 512 KB (deep call stacks still fit). */
    if (size > 512 * 1024)
        size = 512 * 1024;
    ATTR(a)->stack_size = (uint32_t)size;
    return 0;
}

int a11_pthread_attr_getstacksize(const void *a, size_t *size)
{
    if (!size) return EINVAL;
    *size = ATTR(a)->stack_size;
    return 0;
}

int a11_pthread_attr_setstack(void *a, void *base, size_t size)
{
    ATTR(a)->stack_base = base;
    ATTR(a)->stack_size = (uint32_t)size;
    ATTR(a)->flags |= 2;
    return 0;
}

int a11_pthread_attr_getstack(const void *a, void **base, size_t *size)
{
    if (!base || !size) return EINVAL;
    *base = ATTR(a)->stack_base;
    *size = ATTR(a)->stack_size;
    return 0;
}

int a11_pthread_attr_setguardsize(void *a, size_t size)
{
    ATTR(a)->guard_size = (uint32_t)size;
    return 0;
}

int a11_pthread_attr_getguardsize(const void *a, size_t *size)
{
    if (!size) return EINVAL;
    *size = ATTR(a)->guard_size;
    return 0;
}

int a11_pthread_attr_setdetachstate(void *a, int state)
{
    ATTR(a)->flags = (ATTR(a)->flags & ~1u) | (state == 1 ? 1u : 0u);
    return 0;
}

int a11_pthread_attr_getdetachstate(const void *a, int *state)
{
    if (!state) return EINVAL;
    *state = (ATTR(a)->flags & 1) ? 1 : 0;
    return 0;
}

int a11_pthread_attr_setschedparam(void *a, const void *param)
{
    ATTR(a)->sched_priority = param ? *(const int *)param : 0;
    return 0;
}

int a11_pthread_attr_getschedparam(const void *a, void *param)
{
    if (!param) return EINVAL;
    *(int *)param = ATTR(a)->sched_priority;
    return 0;
}

int a11_pthread_attr_setschedpolicy(void *a, int policy)
{
    ATTR(a)->sched_policy = policy;
    return 0;
}

int a11_pthread_attr_getschedpolicy(const void *a, int *policy)
{
    if (!policy) return EINVAL;
    *policy = ATTR(a)->sched_policy;
    return 0;
}

/* 512 KB QNX stacks for all Android threads; the previous 2 MB default
 * multiplied by ~60 service threads was a large part of the QNX 32-bit
 * data/address-space exhaustion.  The bionic attr is capped to the same
 * value by a11_pthread_attr_setstacksize. */
#define A11_THREAD_STACK (512u << 10)

/* On a failing pthread_create, report how much address space the process
 * already has mapped (QNX lists one line per page in /proc/self/mappings).
 * The sum of mi_pgsize (field 10) is the total mapped bytes. */
static void a11_log_mapped(const char *tag)
{
    static char mbuf[2097152];
    int fd, n, total = 0;
    unsigned long long sum = 0;
    unsigned long lines = 0;
    char b[160];
    char *p;
    fd = open("/proc/self/mappings", O_RDONLY);
    if (fd < 0)
        return;
    while (total < (int)sizeof(mbuf) - 1 &&
           (n = (int)read(fd, mbuf + total, sizeof(mbuf) - 1 - total)) > 0)
        total += n;
    close(fd);
    if (total <= 0)
        return;
    mbuf[total] = 0;
    p = mbuf;
    while (*p) {
        char *e = strchr(p, '\n');
        if (e)
            *e = 0;
        if (p[0] == '0' && p[1] == 'x') {
            int ci = 0;
            char *q;
            unsigned long pg = 0;
            for (q = p; *q; q++) {
                if (*q != ',')
                    continue;
                ci++;
                if (ci == 9) {
                    pg = strtoul(q + 1, 0, 16);
                    break;
                }
            }
            if (!pg)
                pg = 4096;
            sum += pg;
            lines++;
        }
        if (!e)
            break;
        p = e + 1;
    }
    n = snprintf(b, sizeof(b), "%s mapped=%lluKB lines=%lu%s\n", tag,
                 sum / 1024ULL, lines,
                 total >= (int)sizeof(mbuf) - 1 ? " (truncated)" : "");
    if (n > 0)
        write(2, b, (size_t)n);
}

int a11_pthread_create(unsigned *thread, const void *attr,
                       void *(*start)(void *), void *arg)
{
    unsigned char qattr[128] __attribute__((aligned(8)));
    void *qa = 0;
    unsigned ssize = A11_THREAD_STACK;
    void *sb = 0;
    unsigned bs = 0, gs = 0;
    int (*pcreate)(unsigned *, const void *, void *(*)(void *), void *) =
        q_pthread_create_raw ? q_pthread_create_raw : q_pthread_create;
    if (q_attr_init) {
        const struct b_attr *b = (const struct b_attr *)attr;
        memset(qattr, 0, sizeof(qattr));
        q_attr_init(qattr);
        /* QNX's default thread stack is far smaller than bionic's 1 MB, and
         * ART walks the whole reported range.  Always install our own stack,
         * even when bionic passes a NULL attr or a zero size.  Explicit
         * caller stacks below 256 KB are ignored: the emulation (TLS, JNI,
         * shim frames) overflows them. */
        if (attr && b->stack_base && b->stack_size >= (256u << 10) &&
            q_attr_setstack) {
            sb = b->stack_base;
            bs = b->stack_size;
            q_attr_setstack(qattr, b->stack_base, b->stack_size);
        } else {
            /* bionic requests 1 MB (1040 KB) for Java threads; honoring that
             * on QNX exhausts the 32-bit address space after ~60 threads.
             * Cap every self-allocated stack at 512 KB.  A smaller explicit
             * bionic request (>= 256 KB) is still respected. */
            if (attr && b->stack_size && b->stack_size >= (256u << 10) &&
                b->stack_size < ssize)
                ssize = b->stack_size;
            if (q_attr_setstacksize)
                q_attr_setstacksize(qattr, ssize);
        }
        if (attr && b->guard_size && q_attr_setguardsize) {
            gs = b->guard_size;
            q_attr_setguardsize(qattr, b->guard_size);
        }
        if (attr && (b->flags & 1) && q_attr_setdetachstate)
            q_attr_setdetachstate(qattr, 1);
        if (attr && b->sched_priority && q_attr_setschedparam) {
            int sp[4];
            memset(sp, 0, sizeof(sp));
            sp[0] = b->sched_priority;
            q_attr_setschedparam(qattr, sp);
        }
        qa = qattr;
    }
    if (!pcreate)
        return EAGAIN;
    {
        struct a11_start_arg *sa =
            (struct a11_start_arg *)malloc(sizeof(*sa));
        int rc;
        char b[192];
        int n;
        if (!sa)
            return EAGAIN;
        sa->start = start;
        sa->arg = arg;
        n = snprintf(b, sizeof(b),
                     "PTHREADCREATE start=%p attr=%p base=%p bsize=%u "
                     "guard=%u ss=%u\n",
                     (void *)start, (void *)attr, sb, bs, gs, ssize);
        if (n > 0)
            write(2, b, (size_t)n);
        {
            extern void a11_symbolize_addr(unsigned long, char *, unsigned);
            char mb[288];
            int mn;
            mb[0] = 0;
            a11_symbolize_addr((unsigned long)start, mb, sizeof(mb));
            mn = snprintf(b, sizeof(b), "PTHREADMOD start=%p %s\n",
                          (void *)start, mb[0] ? mb : "?");
            if (mn > 0)
                write(2, b, (size_t)mn);
        }
        rc = pcreate(thread, qa, a11_thread_entry, sa);
        n = snprintf(b, sizeof(b), "PTHREADCREATE rc=%d tid=%u\n",
                     rc, thread ? *thread : 0);
        if (n > 0)
            write(2, b, (size_t)n);
        if (rc != 0)
            a11_log_mapped("PTHREADFAIL");
        return rc;
    }
}

/* Find the {stack} mapping that contains the current SP and describe it. */
static unsigned long g_stack_rows[2048];
static int g_stack_nrows;

static void load_stack_rows(void)
{
    static char buf[1048576];
    int fd, n, total = 0;
    char *p;
    /* Worker thread stacks appear after the first call, so this must not be
     * cached: each query needs the mapping set as it is right now. */
    g_stack_nrows = 0;
    fd = open("/proc/self/mappings", O_RDONLY);
    if (fd < 0)
        return;
    while (total < (int)sizeof(buf) - 1 &&
           (n = (int)read(fd, buf + total, sizeof(buf) - 1 - total)) > 0)
        total += n;
    close(fd);
    if (total <= 0)
        return;
    buf[total] = 0;
    p = buf;
    while (*p && g_stack_nrows < 2048) {
        char *e = strchr(p, '\n');
        if (e)
            *e = 0;
        if (p[0] == '0' && p[1] == 'x') {
            char *comma = strrchr(p, ',');
            if (comma && strcmp(comma + 1, "{stack}") == 0)
                g_stack_rows[g_stack_nrows++] = strtoul(p + 2, 0, 16);
        }
        if (!e)
            break;
        p = e + 1;
    }
}

int a11_pthread_getattr_np(unsigned long thread, void *attr)
{
    unsigned long sp;
    int i;
    unsigned long lo = 0, hi = 0;
    (void)thread;
    __asm__ __volatile__("mov %0, sp" : "=r"(sp));
    load_stack_rows();
    for (i = 0; i < g_stack_nrows; i++) {
        if (g_stack_rows[i] <= sp && sp < g_stack_rows[i] + 0x1000) {
            lo = hi = g_stack_rows[i];
            break;
        }
    }
    if (lo) {
        int changed = 1;
        while (changed) {
            changed = 0;
            for (i = 0; i < g_stack_nrows; i++) {
                if (g_stack_rows[i] + 0x1000 == lo) {
                    lo = g_stack_rows[i];
                    changed = 1;
                }
                if (g_stack_rows[i] == hi + 0x1000) {
                    hi = g_stack_rows[i];
                    changed = 1;
                }
            }
        }
        hi += 0x1000;
        /* QNX labels its low stack guard page as part of {stack}; ART's
         * implicit-protection recursion would touch it and fault. */
        if (hi - lo > 0x4000)
            lo += 0x1000;
    }
    if (!lo) {
        /* No {stack} row matched SP.  Some QNX threads (notably ones created
         * outside pthread_create) have no named stack mapping, so reporting a
         * made-up 1 MB range can point below the real stack; ART then walks
         * (and mprotects) unmapped pages.  Report a conservative window that
         * is guaranteed to sit inside the live stack instead. */
        hi = (sp + 0x1000) & ~0xfffUL;
        lo = (sp - 0x10000) & ~0xfffUL;
    }
    memset(attr, 0, sizeof(struct b_attr));
    ATTR(attr)->stack_base = (void *)lo;
    ATTR(attr)->stack_size = (uint32_t)(hi - lo);
    ATTR(attr)->guard_size = 4096;
    {
        static int seen;
        if (seen < 12) {
            char b[128];
            int n = snprintf(b, sizeof(b),
                             "GATTR sp=%lx lo=%lx hi=%lx size=%lx\n",
                             sp, lo, hi, hi - lo);
            if (n > 0)
                write(2, b, (size_t)n);
            seen++;
        }
    }
    return 0;
}

/* ---- bionic fdsan (fd sanitizer) ---- */
uint64_t a11_android_fdsan_create_owner_tag(int type, uint64_t value)
{
    return ((uint64_t)(uint8_t)type << 56) | (value & 0x00ffffffffffffffULL);
}

void a11_android_fdsan_exchange_owner_tag(int fd, uint64_t expected,
                                          uint64_t new_tag)
{
    (void)fd; (void)expected; (void)new_tag;
}

int a11_android_fdsan_close_with_tag(int fd, uint64_t tag)
{
    (void)tag;
    return q_close ? q_close(fd) : -1;
}

uint64_t a11_android_fdsan_get_owner_tag(int fd)
{
    (void)fd;
    return 0;
}

int a11_android_fdsan_get_tag_type(uint64_t tag)
{
    return (int)(tag >> 56);
}

uint64_t a11_android_fdsan_get_tag_value(uint64_t tag)
{
    return tag & 0x00ffffffffffffffULL;
}


static int binder_emu_write_read(struct binder_write_read *bwr)
{
    uint8_t *wb = (uint8_t *)(uintptr_t)bwr->write_buffer;
    uint8_t *rb = (uint8_t *)(uintptr_t)bwr->read_buffer;
    uint64_t wsize = bwr->write_size;
    uint64_t rsize = bwr->read_size;
    uint64_t off = 0, rc = 0;

    while (off + 4 <= wsize) {
        uint32_t cmd;
        memcpy(&cmd, wb + off, 4);
        if (cmd == BC_TRANSACTION) {
            struct binder_transaction_data txn;
            static int txn_logs;
            memcpy(&txn, wb + off + 4, sizeof(txn));
            off += 4 + sizeof(txn);
            if (txn_logs < 120 || getenv("A11_BINDER_DEBUG")) {
                char tb[112];
                int tn = snprintf(tb, sizeof(tb),
                                  "BTXN code=%u target=%u flags=%x\n",
                                  (unsigned)txn.code,
                                  (unsigned)txn.target.handle,
                                  (unsigned)txn.flags);
                if (tn > 0)
                    write(2, tb, (size_t)tn);
                txn_logs++;
            }
            if (!(txn.flags & 1)) {
                if (rc + 4 + sizeof(txn) <= rsize) {
                    uint32_t br = BR_REPLY;
                    struct binder_transaction_data rep;
                    memset(&rep, 0, sizeof(rep));
                    rep.code = txn.code;
                    rep.flags = txn.flags;
                    memcpy(rb + rc, &br, 4);
                    memcpy(rb + rc + 4, &rep, sizeof(rep));
                    rc += 4 + sizeof(rep);
                }
            }
            continue;
        }
        if (cmd == BC_REPLY) {
            off += 4 + sizeof(struct binder_transaction_data);
            continue;
        }
        if (cmd == BC_ACQUIRE || cmd == BC_RELEASE || cmd == BC_DECREFS ||
            cmd == BC_INCREFS) {
            off += 8;
            continue;
        }
        if (cmd == BC_ACQUIRE_DONE || cmd == BC_FREE_BUFFER ||
            cmd == BC_DEAD_BINDER_DONE) {
            off += 12;
            continue;
        }
        if (cmd == BC_REQUEST_DEATH_NOTIFICATION ||
            cmd == BC_CLEAR_DEATH_NOTIFICATION) {
            off += 4 + sizeof(struct binder_ptr_cookie);
            continue;
        }
        if (cmd == BC_ENTER_LOOPER || cmd == BC_REGISTER_LOOPER ||
            cmd == BC_EXIT_LOOPER) {
            off += 4;
            continue;
        }
        off = wsize;
        break;
    }
    bwr->write_consumed = wsize;
    bwr->read_consumed = rc;
    return 0;
}

static int binder_emu_ioctl(unsigned long req, void *arg)
{
    if (!arg && req != BINDER_WRITE_READ)
        return 0;
    switch (req) {
    case BINDER_VERSION:
        ((struct binder_version *)arg)->protocol_version = 8;
        return 0;
    case BINDER_SET_MAX_THREADS:
    case BINDER_SET_CONTEXT_MGR:
    case BINDER_THREAD_EXIT:
        return 0;
    case BINDER_WRITE_READ:
        return binder_emu_write_read((struct binder_write_read *)arg);
    default:
        return 0;
    }
}

int a11_ioctl(int fd, unsigned long req, void *arg)
{
    if (fd >= 0 && binder_fd_p(fd)) {
        static int logs;
        char b[128];
        int n = 0;
        int r = -1;
        if (logs < 80 || getenv("A11_BINDER_DEBUG")) {
            n = snprintf(b, sizeof(b), "REALBINDER ioctl req=%lx arg=%p\n",
                         req, arg);
            if (n > 0)
                write(2, b, (size_t)n);
        }
        binder_shim_init();
        if (req == (unsigned long)BINDER_WRITE_READ && arg) {
            r = binder_shim_write_read(fd, (struct binder_write_read *)arg);
        } else if (q_binder_devctl) {
            int ret = 0;
            size_t sz = 0;
            switch (req) {
            case BINDER_VERSION: sz = 4; break;
            case BINDER_SET_MAX_THREADS: sz = 4; break;
            case BINDER_SET_CONTEXT_MGR: sz = 4; break;
            case 0x4018620dUL: sz = 24; break;   /* SET_CONTEXT_MGR_EXT */
            case 0x40046208UL: sz = 4; break;    /* THREAD_EXIT */
            default: sz = 0; break;
            }
            r = q_binder_devctl(fd, (int)req, arg, sz, &ret);
        }
        if (logs < 80 || getenv("A11_BINDER_DEBUG")) {
            n = snprintf(b, sizeof(b), "REALBINDER ioctl ret=%d errno=%d\n",
                         r, errno);
            if (n > 0)
                write(2, b, (size_t)n);
        }
        logs++;
        return r;
    }
    /* Android's AlarmManagerService blocks in ANDROID_ALARM_WAIT
     * (_IO('a', 1) = 0x6101).  QNX's alarm device accepts the ioctl but
     * returns immediately, so the Java service busy-loops and saturates a
     * CPU core ("waitForAlarm returned 0" spam).  Sleep one second per wait
     * to keep the device responsive. */
    if (req == 0x6101UL) {
        struct timespec ts;
        ts.tv_sec = 1;
        ts.tv_nsec = 0;
        nanosleep(&ts, 0);
        return 0;
    }
    if (fd >= 0 && fd == g_binder_fd) {
        static int logs;
        char b[96];
        int n = 0;
        int r;
        if (logs < 40 || getenv("A11_BINDER_DEBUG")) {
            n = snprintf(b, sizeof(b), "BINDERIOCTL req=%lx arg=%p\n",
                         req, arg);
            if (n > 0)
                write(2, b, (size_t)n);
        }
        r = binder_emu_ioctl(req, arg);
        if (logs < 40 || getenv("A11_BINDER_DEBUG")) {
            n = snprintf(b, sizeof(b), "BINDERIOCTL ret=%d\n", r);
            if (n > 0)
                write(2, b, (size_t)n);
        }
        logs++;
        return r;
    }
    {
        int r = q_ioctl ? q_ioctl(fd, req, arg) : -1;
        if (req == 0xc0046209UL) {
            char b[128];
            int n = snprintf(b, sizeof(b),
                             "A11IOCTL version fd=%d ret=%d errno=%d\n",
                             fd, r, errno);
            if (n > 0)
                write(2, b, (size_t)n);
        }
        return r;
    }
}

/* bionic and QNX use different bit values for the open(2) flags.  Passing
 * bionic flags straight to QNX means O_CREAT (0x40) becomes QNX O_RSYNC, so
 * sqlite's attempt to create settings.db fails with ENOENT.  Translate the
 * flags we care about. */
static int bq_open_flags(int f)
{
    int r = f & 3;                    /* O_RDONLY/WRONLY/RDWR are identical */
    if (f & 0x40)     r |= 0x100;     /* O_CREAT    bionic 0x40  -> qnx 0x100 */
    if (f & 0x80)     r |= 0x400;     /* O_EXCL     bionic 0x80  -> qnx 0x400 */
    if (f & 0x100)    r |= 0x800;     /* O_NOCTTY   bionic 0x100 -> qnx 0x800 */
    if (f & 0x200)    r |= 0x200;     /* O_TRUNC    same value */
    if (f & 0x400)    r |= 0x8;       /* O_APPEND   bionic 0x400 -> qnx 000010 */
    if (f & 0x800)    r |= 0x80;      /* O_NONBLOCK bionic 0x800 -> qnx 000200 */
    if (f & 0x100000) r |= 0x20;      /* O_SYNC     bionic 0x101000 -> qnx 000040 */
    else if (f & 0x1000) r |= 0x10;   /* O_DSYNC    bionic 0x1000 -> qnx 000020 */
    if (f & 0x20000)  r |= 0x1000;    /* O_NOFOLLOW bionic 0x20000 -> qnx 010000 */
    if (f & 0x80000)  r |= 0x2000;    /* O_CLOEXEC  bionic 0x80000 -> qnx 020000 */
    /* O_DIRECT/O_DIRECTORY/O_PATH have no matching QNX bits here; drop. */
    return r;
}

/* bionic's struct flock on this 32-bit ABI is 16 bytes; QNX's is 32 bytes
 * with a different field order.  Rather than risk misinterpreting it, treat
 * the advisory record locks as always granted: only system_server accesses
 * these databases right now, so there is no real contention. */
int a11_fcntl(int fd, int cmd, long arg)
{
    switch (cmd) {
    case 5:    /* F_GETLK  */
    case 12:   /* F_GETLK64 */
        if (arg)
            *(short *)(void *)arg = 2;   /* F_UNLCK */
        return 0;
    case 6:    /* F_SETLK  */
    case 7:    /* F_SETLKW */
    case 13:   /* F_SETLK64 */
    case 14:   /* F_SETLKW64 */
        return 0;
    default:
        return q_fcntl ? q_fcntl(fd, cmd, arg) : -1;
    }
}

int a11_fcntl64(int fd, int cmd, long arg)
{
    return a11_fcntl(fd, cmd, arg);
}

/* Android's ashmem is a Linux driver.  QNX has POSIX shared memory under
 * /dev/shmem, which supports mmap like ashmem.  Provide the six libcutils
 * ashmem entry points libandroid_runtime imports.  The sizes are small
 * (CursorWindow is 2 MB), so RAM-backed shmem is fine. */
int a11_ashmem_create_region(const char *name, size_t size)
{
    static volatile int seq;
    char path[96];
    unsigned n = (unsigned)__sync_add_and_fetch(&seq, 1);
    int fd;
    (void)name;
    if (!q_open)
        return -1;
    snprintf(path, sizeof(path), "/dev/shmem/a11_%d_%u",
             (int)getpid(), n);
    fd = q_open(path, 0x100 | 0x2 | 0x400, 0600);  /* CREAT|RDWR|EXCL */
    if (fd < 0)
        return -1;
    if (ftruncate(fd, (off_t)size) != 0) {
        q_close(fd);
        unlink(path);
        return -1;
    }
    /* Do NOT unlink immediately: QNX resolves the shmem object by name at
     * mmap() time, and an unlinked /dev/shmem file makes the 2 MB CursorWindow
     * mmap fail with ENOENT ("Could not allocate CursorWindow ... error -2").
     * Remember the path instead; mmap() or close() will unlink it. */
    a11_shm_track(fd, path);
    return fd;
}

int a11_ashmem_set_prot_region(int fd, int prot)
{
    (void)fd;
    (void)prot;
    return 0;
}

int a11_ashmem_pin_region(int fd, size_t offset, size_t len)
{
    (void)fd;
    (void)offset;
    (void)len;
    return 0;
}

int a11_ashmem_unpin_region(int fd, size_t offset, size_t len)
{
    (void)fd;
    (void)offset;
    (void)len;
    return 0;
}

int a11_ashmem_valid(int fd)
{
    struct stat st;
    return q_fstat && q_fstat(fd, &st) == 0;
}

int a11_ashmem_get_size_region(int fd)
{
    struct stat st;
    if (!q_fstat || q_fstat(fd, &st) != 0)
        return -1;
    return (int)st.st_size;
}

/* QNX has /dev/urandom but no Linux getrandom(2).  BoringSSL treats a
 * failed getrandom as fatal, so back it with /dev/urandom and expose the
 * libc symbol as well as syscall 384. */
extern int a11_qnx_open_raw(const char *path, int flags, int mode);
extern int a11_open_random_fd(int flags, int mode);

ssize_t a11_getrandom(void *buf, size_t len, unsigned flags)
{
    static const char *paths[2] = { "/dev/random", "/dev/urandom" };
    int pi;
    (void)flags;
    if (!buf) {
        errno = EFAULT;
        return -1;
    }
    /* Open a fresh handle each time: caching an fd is unsafe because other
     * code in the process can close it and the number can be reused.  Use
     * the raw QNX open to avoid re-entering the random-device hook. */
    for (pi = 0; pi < 2; pi++) {
        int fd = a11_qnx_open_raw(paths[pi], 0, 0);
        size_t got = 0;
        if (fd < 0)
            continue;
        while (got < len) {
            long r = q_read ? q_read(fd, (char *)buf + got, len - got) : -1;
            if (r < 0) {
                if (errno == EINTR)
                    continue;
                break;
            }
            if (r == 0)
                break;
            got += (size_t)r;
        }
        q_close(fd);
        if (got == len)
            return (ssize_t)len;
    }
    {
        /* Fallback only for bring-up if the random devices are unavailable. */
        static uint32_t s = 0x9e3779b9u;
        size_t i;
        static int logged;
        s ^= (uint32_t)time(0) ^ (uint32_t)getpid() ^
             (uint32_t)(uintptr_t)buf;
        for (i = 0; i < len; i++) {
            s ^= s << 13;
            s ^= s >> 17;
            s ^= s << 5;
            ((unsigned char *)buf)[i] = (unsigned char)(s >> 24);
        }
        if (!logged) {
            static const char m[] = "GETRANDOM fallback prng\n";
            write(2, m, sizeof(m) - 1);
            logged = 1;
        }
    }
    return (ssize_t)len;
}

/* The WS1 loader resolves JUMP_SLOTs eagerly while dlopen'ing the real
 * libandroid_servers closure, and bionic fortify names are not in QNX libc.
 * Export the two names it reports (the compat library is already mapped, so
 * they are visible to the loader). */
/* libhwui's graphics registration resolves this symbol with dlsym and
 * LOG_ALWAYS_FATALs if it is missing.  HardwareBuffer-backed bitmaps are not
 * used during bring-up, so return null. */
void *AHardwareBuffer_fromHardwareBuffer(void *env, void *obj)
{
    (void)env;
    (void)obj;
    return 0;
}

void *AHardwareBuffer_toHardwareBuffer(void *env, void *buf)
{
    (void)env;
    (void)buf;
    return 0;
}

/* Bionic libraries (libsqlite, libandroid_runtime) call open/open64/openat
 * through the A11 libc shim.  Route those entry points to QNX libc using the
 * same bionic-to-QNX flag translation as a11_open().  QNX owns the actual
 * filesystem; the Android library only supplies the SQL engine. */
int open(const char *path, int flags, ...)
{
    int mode = 0;
    if (flags & 0x40) {             /* bionic O_CREAT */
        va_list ap;
        va_start(ap, flags);
        mode = va_arg(ap, int);
        va_end(ap);
    }
    return a11_open(path, flags, mode);
}

int open64(const char *path, int flags, ...)
{
    int mode = 0;
    if (flags & 0x40) {
        va_list ap;
        va_start(ap, flags);
        mode = va_arg(ap, int);
        va_end(ap);
    }
    return a11_open64(path, flags, mode);
}

int openat(int dirfd, const char *path, int flags, ...)
{
    int mode = 0;
    if (flags & 0x40) {
        va_list ap;
        va_start(ap, flags);
        mode = va_arg(ap, int);
        va_end(ap);
    }
    return a11_openat(dirfd, path, flags, mode);
}

char *__fgets_chk(char *dst, int size, void *stream, size_t dst_len)
{
    static char *(*q_fgets)(char *, int, void *);
    if (!dst || size <= 0)
        return 0;
    if ((size_t)size > dst_len) {
        errno = EOVERFLOW;
        if (dst_len)
            dst[0] = 0;
        return 0;
    }
    if (!q_fgets) {
        void *h = dlopen("libc.so.3", RTLD_NOW);
        q_fgets = h ? (char *(*)(char *, int, void *))dlsym(h, "fgets") : 0;
    }
    return q_fgets ? q_fgets(dst, size, stream) : 0;
}

ssize_t __pread_chk(int fd, void *buf, size_t count, int offset,
                    size_t buflen)
{
    static ssize_t (*q_pread)(int, void *, size_t, off_t);
    if (count > buflen) {
        errno = EOVERFLOW;
        return -1;
    }
    if (!q_pread) {
        void *h = dlopen("libc.so.3", RTLD_NOW);
        q_pread = h ? (ssize_t (*)(int, void *, size_t, off_t))
            dlsym(h, "pread") : 0;
    }
    return q_pread ? q_pread(fd, buf, count, (off_t)offset) : -1;
}

/* C++ deleting destructors on objects created by fakes whose lifetime is
 * not modelled.  The pointer can already be stale by the time delete runs,
 * so treat delete as a no-op (leak by design for bring-up).  Interposing it
 * also avoids the broken QNX lazy-binding slot for _ZdlPv. */
void a11__ZdlPv(void *p)
{
    (void)p;
}

/* FreeType (libft2) imports setjmp/longjmp from bionic libc for its error
 * unwinding; the WS1 libc shim has no implementation and spins in the
 * unimplemented hook, which hangs font loading (and therefore Typeface).
 * Save the callee-saved integer registers, SP and LR in the caller's jmp_buf
 * (bionic's buffer is much larger than this 40-byte layout) and restore them
 * in longjmp.  libft2 is built softfp, so no VFP state is needed. */
__attribute__((naked)) int a11_setjmp(void *env)
{
    __asm__ volatile(
        "stmia   r0!, {r4-r11}\n\t"
        "mov     r1, sp\n\t"
        "str     r1, [r0], #4\n\t"
        "str     lr, [r0], #4\n\t"
        "mov     r0, #0\n\t"
        "bx      lr\n\t");
}

__attribute__((naked)) void a11_longjmp(void *env, int val)
{
    __asm__ volatile(
        "mov     r2, r1\n\t"
        "ldmia   r0!, {r4-r11}\n\t"
        "ldr     r1, [r0], #4\n\t"
        "mov     sp, r1\n\t"
        "ldr     lr, [r0], #4\n\t"
        "mov     r0, r2\n\t"
        "cmp     r0, #0\n\t"
        "moveq   r0, #1\n\t"
        "bx      lr\n\t");
}

void a11__ZdaPv(void *p)
{
    (void)p;
}

/* ---- QNX isolation guard -------------------------------------------------
 * The A11 runtime shares the QNX process table with BB10/4.3.  The probe
 * creates a fresh process group and publishes it in A11_GUARD_PGID; signals
 * are only allowed inside that group.  pid <= 0 (kill-all / process-group
 * shortcuts) is always denied. */
static int a11_guard_pgid(void)
{
    const char *s = getenv("A11_GUARD_PGID");
    return (s && *s) ? atoi(s) : -1;
}

static int a11_guard_pid_ok(int pid)
{
    int pg;
    if (pid <= 0)
        return 0;
    if (pid == (int)getpid())
        return 1;
    pg = a11_guard_pgid();
    if (pg <= 0)
        return 0;
    return getpgid(pid) == pg;
}

int a11_kill(int pid, int sig)
{
    if (!a11_guard_pid_ok(pid)) {
        char b[96];
        int n = snprintf(b, sizeof(b),
                         "A11GUARD deny kill pid=%d sig=%d\n", pid, sig);
        if (n > 0)
            write(2, b, (size_t)n);
        errno = EPERM;
        return -1;
    }
    return q_kill ? q_kill(pid, sig) : -1;
}

int a11_killpg(int pgrp, int sig)
{
    int pg = a11_guard_pgid();
    if (pgrp <= 0 || pg <= 0 || pgrp != pg) {
        char b[96];
        int n = snprintf(b, sizeof(b),
                         "A11GUARD deny killpg pgrp=%d sig=%d\n", pgrp, sig);
        if (n > 0)
            write(2, b, (size_t)n);
        errno = EPERM;
        return -1;
    }
    return q_killpg ? q_killpg(pgrp, sig) : -1;
}

int a11___kill(int pid, int sig)
{
    return a11_kill(pid, sig);
}

int a11___killpg(int pgrp, int sig)
{
    return a11_killpg(pgrp, sig);
}

/* /dev/android/lowmemorykiller must never be touched by A11: the stock QNX
 * lowmemorykiller owns it.  QNX PPS control files must never be written by
 * A11 either; reads are allowed. */
static int a11_blocked_path(const char *path, int write_flags)
{
    if (!path)
        return 0;
    if (strcmp(path, "/dev/android/lowmemorykiller") == 0)
        return 1;
    if (strncmp(path, "/pps/services/", 14) == 0 &&
        strstr(path, "/control") != 0 && write_flags)
        return 1;
    return 0;
}

static void a11_block_log(const char *where, const char *path, int flags)
{
    char b[192];
    int n = snprintf(b, sizeof(b), "A11GUARD block %s path=%s flags=%x\n",
                     where, path ? path : "(null)", (unsigned)flags);
    if (n > 0)
        write(2, b, (size_t)n);
}

/* ProcessCpuTracker/AMS must not scan or open QNX /proc/<pid> entries. */
static int a11_proc_pid(const char *path)
{
    const char *p;
    int pid;
    if (!path || strncmp(path, "/proc/", 6) != 0)
        return -1;
    p = path + 6;
    if (strncmp(p, "self", 4) == 0)
        return -2;
    if (*p < '0' || *p > '9')
        return -1;
    pid = 0;
    while (*p >= '0' && *p <= '9') {
        pid = pid * 10 + (*p - '0');
        p++;
    }
    return pid;
}

static int a11_proc_denied(const char *path)
{
    int pid = a11_proc_pid(path);
    int pg;
    if (pid < 0)
        return 0;
    if (pid == (int)getpid())
        return 0;
    pg = a11_guard_pgid();
    if (pg <= 0)
        return 1;
    return getpgid(pid) != pg;
}

int a11_open(const char *path, int flags, int mode)
{
    if (a11_proc_denied(path)) {
        a11_block_log("proc", path, flags);
        errno = EACCES;
        return -1;
    }
    if (a11_blocked_path(path, (flags & 3) != 0)) {
        a11_block_log("open", path, flags);
        errno = EACCES;
        return -1;
    }
    const char *bp = getenv("BINDER_PATH");
    if (!getenv("A11_REAL_BINDER") && path &&
        (strcmp(path, "/dev/binder") == 0 ||
         (bp && *bp && strcmp(path, bp) == 0))) {
        int bfd = q_open ? q_open("/dev/null", 2, 0) : -1;
        if (bfd >= 0)
            g_binder_fd = bfd;
        {
            char b[128];
            int n = snprintf(b, sizeof(b), "BINDEREMU open path=%s fd=%d\n",
                             path, bfd);
            if (n > 0)
                write(2, b, (size_t)n);
        }
        return bfd;
    }
    char rb[512];
    const char *rp = a11_map_system_path(path, rb, sizeof(rb));
    if (path && (!strcmp(path, "/dev/urandom") ||
                 !strcmp(path, "/dev/random"))) {
        int rr = a11_open_random_fd(flags, mode);
        if (path && strstr(path, "random")) {
            char ob[160];
            int on = snprintf(ob, sizeof(ob),
                              "OPENRAND %s flags=%x -> %d errno=%d\n",
                              path, (unsigned)flags, rr, errno);
            if (on > 0)
                write(2, ob, (size_t)on);
        }
        return rr;
    }
    int r = q_open ? q_open(rp, bq_open_flags(flags), mode) : -1;
    if (r >= 0)
        a11_fd_path_set(r, rp);
    if (r >= 0 && path && strcmp(path, "/dev/binder") == 0) {
        char b[128];
        int n;
        g_real_binder_fd = r;
        n = snprintf(b, sizeof(b), "REALBINDER open path=%s fd=%d\n", path, r);
        if (n > 0)
            write(2, b, (size_t)n);
    }
    if (path && (strstr(path, "boot") || strstr(path, ".art") ||
                 strstr(path, ".db"))) {
        char b[288];
        int n = snprintf(b, sizeof(b), "OPEN %s%s%s flags=%x->%x -> %d\n",
                         path, rp != path ? " => " : "", rp != path ? rp : "",
                         (unsigned)flags, (unsigned)bq_open_flags(flags), r);
        if (n > 0)
            write(2, b, (size_t)n);
    }
    return r;
}

int a11_open64(const char *path, int flags, int mode)
{
    if (a11_blocked_path(path, (flags & 3) != 0)) {
        a11_block_log("open", path, flags);
        errno = EACCES;
        return -1;
    }
    if (a11_proc_denied(path)) {
        a11_block_log("proc", path, flags);
        errno = EACCES;
        return -1;
    }
    char rb[512];
    const char *rp = a11_map_system_path(path, rb, sizeof(rb));
    if (path && (!strcmp(path, "/dev/urandom") ||
                 !strcmp(path, "/dev/random")))
        return a11_open_random_fd(flags, mode);
    int r = q_open ? q_open(rp, bq_open_flags(flags), mode) : -1;
    if (r >= 0)
        a11_fd_path_set(r, rp);
    if (r >= 0 && path && strcmp(path, "/dev/binder") == 0) {
        char b[128];
        int n;
        g_real_binder_fd = r;
        n = snprintf(b, sizeof(b), "REALBINDER open64 path=%s fd=%d\n", path, r);
        if (n > 0)
            write(2, b, (size_t)n);
    }
    if (path && (strstr(path, "boot") || strstr(path, ".art"))) {
        char b[288];
        int n = snprintf(b, sizeof(b), "OPEN64 %s%s%s flags=%x -> %d\n",
                         path, rp != path ? " => " : "", rp != path ? rp : "",
                         (unsigned)flags, r);
        if (n > 0)
            write(2, b, (size_t)n);
    }
    return r;
}

int a11_openat(int dirfd, const char *path, int flags, int mode)
{
    static int (*q_openat)(int, const char *, int, int);
    if (a11_blocked_path(path, (flags & 3) != 0)) {
        a11_block_log("open", path, flags);
        errno = EACCES;
        return -1;
    }
    if (a11_proc_denied(path)) {
        a11_block_log("proc", path, flags);
        errno = EACCES;
        return -1;
    }
    char rb[512];
    const char *rp;
    int r;
    if (path && (path[0] == '/') &&
        (!strcmp(path, "/dev/urandom") || !strcmp(path, "/dev/random")))
        return a11_open_random_fd(flags, mode);
    if (!q_openat) {
        void *h = dlopen("libc.so.3", RTLD_NOW);
        q_openat = h ? (int (*)(int, const char *, int, int))dlsym(h, "openat") : 0;
    }
    rp = a11_map_system_path(path, rb, sizeof(rb));
    r = q_openat ? q_openat(dirfd, rp, bq_open_flags(flags), mode) : -1;
    if (r >= 0 && path && strcmp(path, "/dev/binder") == 0) {
        char b[128];
        int n;
        g_real_binder_fd = r;
        n = snprintf(b, sizeof(b), "REALBINDER openat path=%s fd=%d\n", path, r);
        if (n > 0)
            write(2, b, (size_t)n);
    }
    if (r >= 0) {
        if (path && path[0] != '/' && dirfd != -100 && dirfd >= 0) {
            const char *dp = a11_fd_path_get(dirfd);
            if (dp) {
                char jb[1024];
                int jn = snprintf(jb, sizeof(jb), "%s/%s", dp, path);
                if (jn > 0 && jn < (int)sizeof(jb))
                    a11_fd_path_set(r, jb);
                else
                    a11_fd_path_set(r, rp);
            } else {
                a11_fd_path_set(r, rp);
            }
        } else {
            a11_fd_path_set(r, rp);
        }
    }
    if (path && (strstr(path, "boot") || strstr(path, ".art"))) {
        char b[288];
        int n = snprintf(b, sizeof(b), "OPENAT %s flags=%x -> %d\n",
                         path, (unsigned)flags, r);
        if (n > 0)
            write(2, b, (size_t)n);
    }
    return r;
}

int a11___openat(int dirfd, const char *path, int flags, int mode)
{
    return a11_openat(dirfd, path, flags, mode);
}

int a11___openat_2(int dirfd, const char *path, int flags)
{
    return a11_openat(dirfd, path, flags, 0);
}

FILE *a11_fopen(const char *path, const char *mode)
{
    static FILE *(*q_fopen)(const char *, const char *);
    FILE *r;
    char rb[512];
    if (a11_proc_denied(path)) {
        a11_block_log("proc", path, 0);
        errno = EACCES;
        return 0;
    }
    if (a11_blocked_path(path,
                         mode && (strchr(mode, 'w') || strchr(mode, 'a') ||
                                  strchr(mode, '+')))) {
        a11_block_log("fopen", path, 0);
        errno = EACCES;
        return 0;
    }
    const char *rp = a11_map_system_path(path, rb, sizeof(rb));
    if (!q_fopen) {
        void *h = dlopen("libc.so.3", RTLD_NOW);
        q_fopen = h ? (FILE *(*)(const char *, const char *))dlsym(h, "fopen") : 0;
    }
    r = q_fopen ? q_fopen(rp, mode) : 0;
    if (path && (strstr(path, "boot") || strstr(path, ".art"))) {
        char b[288];
        int n = snprintf(b, sizeof(b), "FOPEN %s mode=%s -> %p\n",
                         path, mode ? mode : "?", (void *)r);
        if (n > 0)
            write(2, b, (size_t)n);
    }
    return r;
}

FILE *a11_fopen64(const char *path, const char *mode)
{
    return a11_fopen(path, mode);
}

/* ---- bionic arc4random family ---- */
static uint32_t g_arc4_state;

static uint32_t arc4_next(void)
{
    uint32_t x = g_arc4_state;
    if (!x)
        x = (uint32_t)(time(0) ^ (getpid() << 16) ^ 0x9e3779b9u);
    x ^= x << 13;
    x ^= x >> 17;
    x ^= x << 5;
    g_arc4_state = x;
    return x;
}

uint32_t a11_arc4random(void)
{
    return arc4_next();
}

void a11_arc4random_buf(void *buf, size_t len)
{
    unsigned char *p = (unsigned char *)buf;
    while (len) {
        uint32_t v = arc4_next();
        size_t n = len < 4 ? len : 4;
        memcpy(p, &v, n);
        p += n;
        len -= n;
    }
}

uint32_t a11_arc4random_uniform(uint32_t bound)
{
    uint32_t r, min;
    if (bound < 2)
        return 0;
    min = (uint32_t)(-bound) % bound;
    do {
        r = arc4_next();
    } while (r < min);
    return r % bound;
}

/* ---- liblog print ---- */
int a11___android_log_print(int prio, const char *tag, const char *fmt, ...)
{
    char buf[1024];
    va_list ap;
    int n;
    va_start(ap, fmt);
    n = vsnprintf(buf, sizeof(buf), fmt, ap);
    va_end(ap);
    if (n < 0)
        return n;
    return a11___android_log_write(prio, tag, buf);
}

int a11___open_2(const char *path, int flags)
{
    return a11_open(path, flags, 0);
}

long a11_sysconf(int name)
{
    /* bionic _SC_* values; QNX numbers differ */
    switch (name) {
    case 40:      /* _SC_PAGESIZE */
    case 39:      /* _SC_PAGE_SIZE */
        return 4096;
    case 4:       /* _SC_OPEN_MAX */
        return 1024;
    case 2:       /* _SC_CLK_TCK */
        return 100;
    case 0x60:    /* _SC_NPROCESSORS_CONF */
    case 0x61:    /* _SC_NPROCESSORS_ONLN */
        return 4;
    case 0x62:    /* _SC_PHYS_PAGES */
    case 0x63:    /* _SC_AVPHYS_PAGES */
        return 65536;
    case 0x47:    /* _SC_GETGR_R_SIZE_MAX */
    case 0x48:    /* _SC_GETPW_R_SIZE_MAX */
        return 1024;
    case 0x49:    /* _SC_LOGIN_NAME_MAX */
        return 256;
    case 0x4a:    /* _SC_TTY_NAME_MAX */
        return 32;
    default:
        return -1;
    }
}

/* libtimeinstate/BatteryStats use the GNU processor-count helpers.  The WS1
 * slots are WS1_GLUE with no glue, so the default would hit the permanent
 * ws1_unimpl_hook spin. */
int a11_get_nprocs_conf(void)
{
    return (int)a11_sysconf(0x60);   /* _SC_NPROCESSORS_CONF */
}

int a11_get_nprocs(void)
{
    return (int)a11_sysconf(0x61);   /* _SC_NPROCESSORS_ONLN */
}

/* bionic's 32-bit ABI uses a 32-bit rlim_t and Linux resource numbers; QNX
 * uses a 64-bit rlim_t and different numbers.  libbinder's Parcel
 * constructor calls getrlimit(RLIMIT_NOFILE) with an 8-byte struct, so
 * forwarding it to QNX both misnumbers the resource and overwrites the
 * caller's stack canary with the extra eight bytes. */
struct a11_rlimit {
    unsigned int rlim_cur, rlim_max;
};
struct a11_q_rlimit {
    uint64_t rlim_cur, rlim_max;
};

static int a11_rlimit_res(int r)
{
    switch (r) {
    case 0: return 0;   /* CPU */
    case 1: return 1;   /* FSIZE */
    case 2: return 2;   /* DATA */
    case 3: return 3;   /* STACK */
    case 4: return 4;   /* CORE */
    case 5: return 6;   /* RSS -> AS */
    case 6: return 8;   /* NPROC */
    case 7: return 5;   /* NOFILE */
    case 8: return 7;   /* MEMLOCK */
    case 9: return 6;   /* AS */
    default: return -1;
    }
}

int a11_getrlimit(int resource, void *lim)
{
    struct a11_q_rlimit q;
    int qr = a11_rlimit_res(resource);
    int rc;
    if (qr < 0) {
        errno = EINVAL;
        return -1;
    }
    memset(&q, 0, sizeof(q));
    rc = getrlimit(qr, (struct rlimit *)&q);
    if (rc == 0 && lim) {
        struct a11_rlimit *b = (struct a11_rlimit *)lim;
        b->rlim_cur = q.rlim_cur > 0xffffffffULL ? 0xffffffffU
                                                 : (unsigned int)q.rlim_cur;
        b->rlim_max = q.rlim_max > 0xffffffffULL ? 0xffffffffU
                                                 : (unsigned int)q.rlim_max;
    }
    return rc;
}

int a11_setrlimit(int resource, const void *lim)
{
    struct a11_q_rlimit q;
    const struct a11_rlimit *b = (const struct a11_rlimit *)lim;
    int qr = a11_rlimit_res(resource);
    if (qr < 0) {
        errno = EINVAL;
        return -1;
    }
    q.rlim_cur = b ? b->rlim_cur : 0;
    q.rlim_max = b ? b->rlim_max : 0;
    if (q.rlim_cur == 0xffffffffU)
        q.rlim_cur = (uint64_t)-3;
    if (q.rlim_max == 0xffffffffU)
        q.rlim_max = (uint64_t)-3;
    /* Zygote treats a setrlimit failure as fatal.  QNX rejects several
     * Linux-only resources, so still make the call (RLIMIT_NOFILE must
     * really be raised) but never report failure to the caller. */
    (void)setrlimit(qr, (const struct rlimit *)&q);
    return 0;
}

/* bionic's struct utsname is 6 x 65 bytes; QNX's is 5 x 257.  A direct
 * pass-through both corrupts the caller's stack and reports os.name=QNX,
 * which makes libcore's file-system provider assert. */
struct a11_utsname {
    char sysname[65], nodename[65], release[65];
    char version[65], machine[65], domainname[65];
};

int a11_uname(void *buf)
{
    struct a11_utsname *u = (struct a11_utsname *)buf;
    if (!u) {
        errno = EFAULT;
        return -1;
    }
    memset(u, 0, sizeof(*u));
    strncpy(u->sysname, "Linux", 64);
    strncpy(u->nodename, "localhost", 64);
    strncpy(u->release, "4.14.0", 64);
    strncpy(u->version, "#1 SMP PREEMPT", 64);
    strncpy(u->machine, "armv7l", 64);
    strncpy(u->domainname, "(none)", 64);
    return 0;
}

int a11_rename(const char *oldpath, const char *newpath)
{
    static int (*q_rename)(const char *, const char *);
    char ob[512], nb[512];
    const char *o, *n;
    if (!q_rename) {
        void *h = dlopen("libc.so.3", RTLD_NOW);
        q_rename = h ? (int (*)(const char *, const char *))
                           dlsym(h, "rename") : 0;
    }
    if (!q_rename)
        return -1;
    o = a11_map_system_path(oldpath, ob, sizeof(ob));
    n = a11_map_system_path(newpath, nb, sizeof(nb));
    return q_rename(o, n);
}

int a11_renameat(int olddirfd, const char *oldpath, int newdirfd,
                 const char *newpath)
{
    static int (*q_renameat)(int, const char *, int, const char *);
    char ob[512], nb[512];
    const char *o, *n;
    if (!q_renameat) {
        void *h = dlopen("libc.so.3", RTLD_NOW);
        q_renameat = h ? (int (*)(int, const char *, int, const char *))
                             dlsym(h, "renameat") : 0;
    }
    if (!q_renameat)
        return -1;
    o = a11_map_system_path(oldpath, ob, sizeof(ob));
    n = a11_map_system_path(newpath, nb, sizeof(nb));
    return q_renameat(olddirfd, o, newdirfd, n);
}

int a11_access(const char *path, int mode)
{
    int r;
    if (a11_proc_denied(path)) {
        a11_block_log("proc", path, mode);
        errno = EACCES;
        return -1;
    }
    char rb[512];
    const char *rp = a11_map_system_path(path, rb, sizeof(rb));
    static const char p[] = "ACCESS ";
    write(2, p, sizeof(p) - 1);
    if (plausible_ptr(path))
        write(2, path, strlen(path));
    else
        write(2, "(bad)", 5);
    r = q_access ? q_access(rp, mode) : -1;
    write(2, " -> ", 4);
    write(2, r == 0 ? "ok" : "fail", r == 0 ? 2 : 4);
    write(2, "\n", 1);
    return r;
}

struct alog_msg {
    size_t struct_size;
    int buffer_id;
    int priority;
    const char *tag;
    const char *file;
    unsigned line;
    const char *message;
};

void a11___android_log_write_log_message(struct alog_msg *m)
{
    if (!plausible_ptr(m))
        return;
    if (plausible_ptr(m->tag)) {
        write(2, m->tag, strlen(m->tag));
        write(2, ": ", 2);
    }
    if (plausible_ptr(m->message))
        write(2, m->message, strlen(m->message));
    write(2, "\n", 1);
}


/* ---- ARM EABI runtime helpers (AAPCS: memset takes (dest, n, c)) ---- */
void __aeabi_memcpy(void *d, const void *s, size_t n) { memcpy(d, s, n); }
void __aeabi_memcpy4(void *d, const void *s, size_t n) { memcpy(d, s, n); }
void __aeabi_memcpy8(void *d, const void *s, size_t n) { memcpy(d, s, n); }
void __aeabi_memmove(void *d, const void *s, size_t n) { memmove(d, s, n); }
void __aeabi_memmove4(void *d, const void *s, size_t n) { memmove(d, s, n); }
void __aeabi_memmove8(void *d, const void *s, size_t n) { memmove(d, s, n); }
void __aeabi_memset(void *d, size_t n, int c) { memset(d, c, n); }
void __aeabi_memset4(void *d, size_t n, int c) { memset(d, c, n); }
void __aeabi_memset8(void *d, size_t n, int c) { memset(d, c, n); }
void __aeabi_memclr(void *d, size_t n) { memset(d, 0, n); }
void __aeabi_memclr4(void *d, size_t n) { memset(d, 0, n); }
void __aeabi_memclr8(void *d, size_t n) { memset(d, 0, n); }

/* ---- bionic fortified wrappers ---- */
void __chk_fail(void)
{
    static const char msg[] = "a11compat: buffer overflow detected\n";
    write(2, msg, sizeof(msg) - 1);
    abort();
}

ssize_t __read_chk(int fd, void *buf, size_t count, size_t buf_size)
{
    if (count > buf_size)
        __chk_fail();
    return read(fd, buf, count);
}

ssize_t __write_chk(int fd, const void *buf, size_t count, size_t buf_size)
{
    if (count > buf_size)
        __chk_fail();
    return write(fd, buf, count);
}

ssize_t __readlink_chk(const char *path, char *buf, size_t bufsiz, size_t size)
{
    if (size > bufsiz)
        __chk_fail();
    return readlink(path, buf, bufsiz);
}

ssize_t __pread64_chk(int fd, void *buf, size_t count, off64_t offset,
                      size_t buf_size)
{
    if (count > buf_size)
        __chk_fail();
    return pread64(fd, buf, count, offset);
}

ssize_t __pwrite64_chk(int fd, const void *buf, size_t count, off64_t offset,
                       size_t buf_size)
{
    if (count > buf_size)
        __chk_fail();
    return pwrite64(fd, buf, count, offset);
}

ssize_t __pwrite_chk(int fd, const void *buf, size_t count, off_t offset,
                     size_t buf_size)
{
    if (count > buf_size)
        __chk_fail();
    return pwrite(fd, buf, count, offset);
}

size_t __fwrite_chk(const void *ptr, size_t size, size_t nmemb, FILE *stream,
                    size_t buf_size)
{
    if (size && nmemb > buf_size / size)
        __chk_fail();
    return fwrite(ptr, size, nmemb, stream);
}

size_t __fread_chk(void *ptr, size_t ptrlen, size_t size, size_t nmemb,
                   FILE *stream)
{
    if (size && nmemb > ptrlen / size)
        __chk_fail();
    return fread(ptr, size, nmemb, stream);
}

mode_t __umask_chk(mode_t mode)
{
    return umask(mode);
}

/* Linux capabilities: report an empty set and accept any set request.
 * ZygoteInit.forkSystemServer calls capget() before forking. */
int a11_capget(void *hdr, void *data)
{
    (void)hdr;
    if (data)
        memset(data, 0, 2 * 3 * sizeof(uint32_t));
    return 0;
}

int a11_capset(void *hdr, const void *data)
{
    (void)hdr;
    (void)data;
    return 0;
}

/* ---- A11 libdl.so weak thunks -> QNX loader ---- */
typedef struct {
    unsigned char e_ident[16];
    unsigned short e_type, e_machine;
    unsigned e_version, e_entry, e_phoff, e_shoff, e_flags;
    unsigned short e_ehsize, e_phentsize, e_phnum, e_shentsize, e_shnum,
                   e_shstrndx;
} FEhdr32;
typedef struct {
    unsigned p_type, p_offset, p_vaddr, p_paddr, p_filesz, p_memsz,
             p_flags, p_align;
} FPhdr32;
typedef struct {
    unsigned sh_name, sh_type, sh_flags, sh_addr, sh_offset, sh_size,
             sh_link, sh_info, sh_addralign, sh_entsize;
} FShdr32;
typedef struct {
    unsigned st_name, st_value, st_size;
    unsigned char st_info, st_other;
    unsigned short st_shndx;
} FSym32;

void *__loader_dlopen(const char *filename, int flags, const void *caller)
{
    (void)caller;
    return dlopen(filename, flags);
}

/* ---- reserved-address ELF loading for boot.oat ----
 * ART calls android_dlopen_ext with ANDROID_DLEXT_RESERVED_ADDRESS and then
 * verifies via dl_iterate_phdr that the loaded object is inside the image's
 * reservation.  QNX's dlopen cannot honour a fixed address, so ELF PT_LOAD
 * segments are mapped directly.  boot.oat has no relocations or NEEDED
 * entries, which keeps this loader small. */
#define FAKE_MAX 16
struct fake_mod {
    unsigned base;
    unsigned size;
    char name[160];
    FPhdr32 *phdr;
    int phnum;
    FSym32 *dynsym;
    int nsyms;
    const char *dynstr;
};
static struct fake_mod g_fake[FAKE_MAX];
static int g_nfake;
static void *g_jni_onload_target;

static int a11_jni_onload_tramp(void *vm, void *reserved)
{
    int (*fn)(void *, void *) = (int (*)(void *, void *))g_jni_onload_target;
    int rc;
    char b[160];
    int n;
    write(2, "JNIWRAP call\n", 13);
    rc = fn ? fn(vm, reserved) : -1;
    n = snprintf(b, sizeof(b), "JNIWRAP rc=%d\n", rc);
    if (n > 0)
        write(2, b, (size_t)n);
    return rc;
}

void *__loader_dlsym(void *handle, const char *symbol, const void *caller)
{
    int i;
    int want_jni = symbol && strcmp(symbol, "JNI_OnLoad") == 0;
    (void)caller;
    if (want_jni) {
        char b[128];
        int n = snprintf(b, sizeof(b),
                         "JNIWRAP lookup handle=%p nfake=%d\n",
                         handle, g_nfake);
        if (n > 0)
            write(2, b, (size_t)n);
    }
    {
        static int seen;
        if (seen < 16) {
            char b[160];
            int nn = snprintf(b, sizeof(b), "DLDLSYM handle=%p sym=%s nfake=%d\n",
                              handle, symbol ? symbol : "(null)", g_nfake);
            if (nn > 0)
                write(2, b, (size_t)nn);
            seen++;
        }
    }
    for (i = 0; i < g_nfake; i++) {
        if (handle == (void *)&g_fake[i]) {
            int k;
            for (k = 0; k < g_fake[i].nsyms; k++) {
                const char *n = g_fake[i].dynstr + g_fake[i].dynsym[k].st_name;
                if (g_fake[i].dynsym[k].st_name &&
                    strcmp(n, symbol) == 0) {
                    void *r = (void *)(g_fake[i].base +
                                       g_fake[i].dynsym[k].st_value);
                    if (strcmp(symbol, "oatdata") == 0) {
                        char b[128];
                        int nn = snprintf(b, sizeof(b),
                                          "FAKEDLSYM %s base=%x stval=%x -> %p\n",
                                          symbol, g_fake[i].base,
                                          g_fake[i].dynsym[k].st_value, r);
                        if (nn > 0)
                            write(2, b, (size_t)nn);
                    }
                    if (want_jni) {
                        char b[128];
                        int nn = snprintf(b, sizeof(b),
                                          "JNIWRAP target=%p handle=%p fake=%d\n",
                                          r, handle, i);
                        if (nn > 0)
                            write(2, b, (size_t)nn);
                        g_jni_onload_target = r;
                        return (void *)a11_jni_onload_tramp;
                    }
                    return r;
                }
            }
            return 0;
        }
    }
    {
        void *r = dlsym(handle, symbol);
        if (want_jni) {
            char b[128];
            int nn = snprintf(b, sizeof(b),
                              "JNIWRAP qnx result=%p handle=%p\n",
                              r, handle);
            if (nn > 0)
                write(2, b, (size_t)nn);
        }
        if (want_jni && r) {
            char b[128];
            int nn = snprintf(b, sizeof(b),
                              "JNIWRAP target=%p handle=%p qnx=1\n",
                              r, handle);
            if (nn > 0)
                write(2, b, (size_t)nn);
            g_jni_onload_target = r;
            return (void *)a11_jni_onload_tramp;
        }
        return r;
    }
}

char *__loader_dlerror(void)
{
    char *e = dlerror();
    return e ? e : (char *)"";
}

int __loader_dlclose(void *handle)
{
    int i;
    for (i = 0; i < g_nfake; i++)
        if (handle == (void *)&g_fake[i])
            return 0;
    return dlclose(handle);
}

int __loader_dladdr(const void *addr, Dl_info *info)
{
    return dladdr(addr, info);
}

int __loader_dl_iterate_phdr(int (*cb)(void *, size_t, void *), void *data)
{
    int i;
    struct {
        unsigned dlpi_addr;
        const char *dlpi_name;
        const FPhdr32 *dlpi_phdr;
        unsigned short dlpi_phnum;
        unsigned short pad;
        unsigned long long dlpi_adds;
        unsigned long long dlpi_subs;
        unsigned dlpi_tls_modid;
        void *dlpi_tls_data;
    } info;
    {
        static int seen;
        if (seen < 8) {
            char b[96];
            int n = snprintf(b, sizeof(b), "ITERPHDR cb=%p nfake=%d\n",
                             (void *)cb, g_nfake);
            if (n > 0)
                write(2, b, (size_t)n);
            seen++;
        }
    }
    for (i = 0; i < g_nfake; i++) {
        int r;
        memset(&info, 0, sizeof(info));
        info.dlpi_addr = g_fake[i].base;
        info.dlpi_name = g_fake[i].name;
        info.dlpi_phdr = g_fake[i].phdr;
        info.dlpi_phnum = (unsigned short)g_fake[i].phnum;
        r = cb(&info, sizeof(info), data);
        if (r)
            return r;
    }
    return 0;
}

struct dlext_info {
    uint64_t flags;
    void *reserved_addr;
    size_t reserved_size;
    int relro_fd;
    int library_fd;
    off64_t library_fd_offset;
    const void *library_namespace;
};

#define DLEXT_RESERVED_ADDRESS 0x1

static void *load_elf_at(const char *filename, void *reserved_addr,
                         size_t reserved_size)
{
    int fd;
    FEhdr32 eh;
    FPhdr32 ph[32];
    FShdr32 sh[64];
    int i, nsh, nsyms = 0;
    unsigned dynsym_addr = 0, dynstr_addr = 0;
    const char *dynstr = 0;
    unsigned char *base = (unsigned char *)reserved_addr;
    char err[192];

    fd = open(filename, O_RDONLY);
    if (fd < 0) {
        snprintf(err, sizeof(err), "RESLOAD: cannot open %s\n", filename);
        write(2, err, strlen(err));
        return 0;
    }
    if (read(fd, &eh, sizeof(eh)) != (int)sizeof(eh) ||
        eh.e_ident[0] != 0x7f || eh.e_ident[4] != 1 || eh.e_machine != 40) {
        write(2, "RESLOAD: bad ELF header\n", 24);
        close(fd);
        return 0;
    }
    if (lseek(fd, (off_t)eh.e_phoff, SEEK_SET) < 0 ||
        read(fd, ph, sizeof(FPhdr32) *
                       (eh.e_phnum < 32 ? eh.e_phnum : 32)) !=
            (int)(sizeof(FPhdr32) * (eh.e_phnum < 32 ? eh.e_phnum : 32))) {
        write(2, "RESLOAD: bad phdrs\n", 19);
        close(fd);
        return 0;
    }
    for (i = 0; i < eh.e_phnum && i < 32; i++) {
        unsigned vstart, foff, flen, total, prot, flags;
        void *r;
        if (ph[i].p_type != 1)
            continue;
        vstart = ph[i].p_vaddr & ~0xfffUL;
        foff = ph[i].p_offset & ~0xfffUL;
        flen = (ph[i].p_filesz + (ph[i].p_vaddr & 0xfff) + 0xfff) & ~0xfffUL;
        total = (ph[i].p_memsz + (ph[i].p_vaddr & 0xfff) + 0xfff) & ~0xfffUL;
        if (!total)
            continue;
        if (vstart + total > reserved_size || vstart >= reserved_size) {
            snprintf(err, sizeof(err),
                     "RESLOAD: segment %d outside reservation (%u+%u > %u)\n",
                     i, (unsigned)vstart, (unsigned)total,
                     (unsigned)reserved_size);
            write(2, err, strlen(err));
            close(fd);
            return 0;
        }
        prot = ((ph[i].p_flags & 4) ? 0x100 : 0) |
               ((ph[i].p_flags & 2) ? 0x200 : 0) |
               ((ph[i].p_flags & 1) ? 0x400 : 0);
        /* Cover the whole segment (including .bss) with anonymous RW pages
         * first; bss is often a separate PT_LOAD with p_filesz == 0. */
        r = q_mmap64 ? q_mmap64(base + vstart, total, 0x100 | 0x200,
                                0x02 | 0x10 | 0x00080000, -1, 0) : 0;
        if (!r || r == MAP_FAILED) {
            snprintf(err, sizeof(err),
                     "RESLOAD: anon seg %d at %p len=%u failed errno=%d\n",
                     i, (void *)(base + vstart), (unsigned)total, errno);
            write(2, err, strlen(err));
            close(fd);
            return 0;
        }
        if (flen) {
            r = q_mmap64 ? q_mmap64(base + vstart, flen, prot,
                                    0x02 | 0x10, fd, (off64_t)foff) : 0;
            if (!r || r == MAP_FAILED) {
                snprintf(err, sizeof(err),
                         "RESLOAD: mmap seg %d at %p len=%u failed errno=%d\n",
                         i, (void *)(base + vstart), (unsigned)flen, errno);
                write(2, err, strlen(err));
                close(fd);
                return 0;
            }
            if (ph[i].p_memsz > ph[i].p_filesz) {
                unsigned z0 = (ph[i].p_vaddr & ~0xfffUL) + flen;
                unsigned z1 = ph[i].p_vaddr + ph[i].p_memsz;
                if (z0 < z1) {
                    q_mprotect ? q_mprotect(base + z0, z1 - z0, 0x200) : 0;
                    memset(base + z0, 0, z1 - z0);
                }
            }
        }
        q_mprotect ? q_mprotect(base + vstart, total, prot) : 0;
    }
    /* Section headers give the dynamic symbol table without parsing DT_HASH. */
    nsh = eh.e_shnum < 64 ? eh.e_shnum : 64;
    if (eh.e_shoff && nsh &&
        lseek(fd, (off_t)eh.e_shoff, SEEK_SET) >= 0 &&
        read(fd, sh, sizeof(FShdr32) * nsh) == (int)(sizeof(FShdr32) * nsh)) {
        for (i = 0; i < nsh; i++) {
            if (sh[i].sh_type == 11 /* SHT_DYNSYM */ && sh[i].sh_entsize) {
                nsyms = (int)(sh[i].sh_size / sh[i].sh_entsize);
                dynsym_addr = sh[i].sh_addr;
                if (sh[i].sh_link < (unsigned)nsh)
                    dynstr_addr = sh[sh[i].sh_link].sh_addr;
            }
        }
    }
    close(fd);
    if (nsyms <= 0) {
        write(2, "RESLOAD: no dynsym\n", 19);
        return 0;
    }
    if (g_nfake >= FAKE_MAX) {
        write(2, "RESLOAD: registry full\n", 23);
        return 0;
    }
    {
        char b[128];
        int nn = snprintf(b, sizeof(b), "RESLOAD ok base=%p size=%u nsyms=%d\n",
                          (void *)base, (unsigned)reserved_size, nsyms);
        if (nn > 0)
            write(2, b, (size_t)nn);
    }
    {
        struct fake_mod *m = &g_fake[g_nfake];
        int nph = eh.e_phnum < 32 ? eh.e_phnum : 32;
        FPhdr32 *pcopy = (FPhdr32 *)malloc(sizeof(FPhdr32) * (nph + 1));
        if (!pcopy)
            return 0;
        memcpy(pcopy, ph, sizeof(FPhdr32) * nph);
        strncpy(m->name, filename, sizeof(m->name) - 1);
        m->name[sizeof(m->name) - 1] = 0;
        m->base = (unsigned)(unsigned long)base;
        m->size = (unsigned)reserved_size;
        m->phdr = pcopy;
        m->phnum = nph;
        m->dynsym = (FSym32 *)(base + dynsym_addr);
        m->nsyms = nsyms;
        m->dynstr = (const char *)(base + dynstr_addr);
        g_nfake++;
        return (void *)m;
    }
}

void *__loader_android_dlopen_ext(const char *filename, int flags,
                                  const void *extinfo, const void *caller)
{
    const struct dlext_info *e = (const struct dlext_info *)extinfo;
    static int seen;
    (void)caller;
    if (seen < 8) {
        char b[224];
        int n = snprintf(b, sizeof(b),
                         "DLOPENEXT %s flags=%x ext=%p w=%08x %08x %08x %08x %08x %08x %08x %08x\n",
                         filename ? filename : "(null)", flags, extinfo,
                         e ? ((unsigned *)e)[0] : 0, e ? ((unsigned *)e)[1] : 0,
                         e ? ((unsigned *)e)[2] : 0, e ? ((unsigned *)e)[3] : 0,
                         e ? ((unsigned *)e)[4] : 0, e ? ((unsigned *)e)[5] : 0,
                         e ? ((unsigned *)e)[6] : 0, e ? ((unsigned *)e)[7] : 0);
        if (n > 0)
            write(2, b, (size_t)n);
        seen++;
    }
    if (e && (e->flags & DLEXT_RESERVED_ADDRESS) && e->reserved_addr &&
        e->reserved_size) {
        void *h = load_elf_at(filename, e->reserved_addr, e->reserved_size);
        {
            char b[96];
            int n = snprintf(b, sizeof(b), "DLOPENEXT -> %p\n", h);
            if (n > 0)
                write(2, b, (size_t)n);
        }
        if (strstr(filename, "/app-lib/") || strstr(filename, "/files/lib/"))
            a11_store_loaded_handle(filename, h);
        a11_maybe_jni_onload(filename, h);
        return h;
    }
    {
        void *h = dlopen(filename, flags);
        if (strstr(filename, "/app-lib/") || strstr(filename, "/files/lib/"))
            a11_store_loaded_handle(filename, h);
        a11_maybe_jni_onload(filename, h);
        return h;
    }
}


/* Aliases so the GOT interposer (which looks for a11_<symbol>) can redirect
 * A11 libdl.so's weak __loader_* thunks to the implementations above. */
void *a11___loader_android_dlopen_ext(const char *filename, int flags,
                                      const void *extinfo, const void *caller)
{
    return __loader_android_dlopen_ext(filename, flags, extinfo, caller);
}

int a11___loader_dl_iterate_phdr(void *cb, void *data)
{
    return __loader_dl_iterate_phdr(
        (int (*)(void *, size_t, void *))cb, data);
}

/* Public bionic names too: libart's GOT binds these directly, possibly to
 * QNX libc rather than through libdl.so's weak thunks. */
int a11_dl_iterate_phdr(void *cb, void *data)
{
    return a11___loader_dl_iterate_phdr(cb, data);
}

void *a11_android_dlopen_ext(const char *filename, int flags,
                             const void *extinfo, const void *caller)
{
    return __loader_android_dlopen_ext(filename, flags, extinfo, caller);
}

char *a11_dlerror(void)
{
    char *e = dlerror();
    return e ? e : (char *)"";
}

void *__loader_dl_unwind_find_exidx(const void *pc, int *pcount)
{
    (void)pc;
    if (pcount)
        *pcount = 0;
    return 0;
}

int __loader_android_get_LD_LIBRARY_PATH(char *buffer, size_t buffer_size)
{
    if (buffer && buffer_size)
        buffer[0] = '\0';
    return 0;
}

int __loader_android_get_application_target_sdk_version(void)
{
    return 30;
}

/* bionic realtime signal range. */
int a11___libc_current_sigrtmin(void)
{
    return 32;
}

int a11___libc_current_sigrtmax(void)
{
    return 64;
}

int __libc_current_sigrtmin(void)
{
    return 32;
}

int __libc_current_sigrtmax(void)
{
    return 64;
}

/* Translate QNX's larger struct passwd into the bionic layout expected by
 * libjavacore.  QNX writes 36 bytes; bionic's struct is 28, so without this
 * the trailing fields overwrite the caller's stack canary. */
static void b_from_q_passwd(struct b_passwd *b, const struct q_passwd *q)
{
    b->pw_name = q->pw_name;
    b->pw_passwd = q->pw_passwd;
    b->pw_uid = q->pw_uid;
    b->pw_gid = q->pw_gid;
    b->pw_gecos = q->pw_gecos;
    b->pw_dir = q->pw_dir;
    b->pw_shell = q->pw_shell;
}

static int synthetic_system_passwd(void *pwd, void **result)
{
    struct b_passwd *b = (struct b_passwd *)pwd;
    static char nm[] = "system";
    static char pw[] = "*";
    static char home[] = "/";
    static char shell[] = "/bin/sh";
    if (!pwd) {
        if (result)
            *result = 0;
        return EINVAL;
    }
    b->pw_name = nm;
    b->pw_passwd = pw;
    b->pw_uid = 1000;
    b->pw_gid = 1000;
    b->pw_gecos = nm;
    b->pw_dir = home;
    b->pw_shell = shell;
    if (result)
        *result = pwd;
    return 0;
}

int a11_getpwuid_r(unsigned uid, void *pwd, char *buf, size_t buflen,
                   void **result)
{
    struct q_passwd q;
    struct q_passwd *qr = 0;
    int r;
    if (uid == 1000)
        return synthetic_system_passwd(pwd, result);
    if (!q_getpwuid_r)
        return -1;
    r = q_getpwuid_r(uid, &q, buf, buflen, &qr);
    if (r == 0) {
        if (qr) {
            b_from_q_passwd((struct b_passwd *)pwd, &q);
            if (result)
                *result = pwd;
        } else if (result) {
            *result = 0;
        }
    }
    return r;
}

int a11_getpwnam_r(const char *name, void *pwd, char *buf, size_t buflen,
                   void **result)
{
    struct q_passwd q;
    struct q_passwd *qr = 0;
    int r;
    if (name && strcmp(name, "system") == 0)
        return synthetic_system_passwd(pwd, result);
    if (!q_getpwnam_r)
        return -1;
    r = q_getpwnam_r(name, &q, buf, buflen, &qr);
    if (r == 0) {
        if (qr) {
            b_from_q_passwd((struct b_passwd *)pwd, &q);
            if (result)
                *result = pwd;
        } else if (result) {
            *result = 0;
        }
    }
    return r;
}

/* Namespace-related linker hooks used by libnativeloader/libdl_android.
 * QNX has no Android namespaces; dummy non-NULL namespace + success is
 * enough for the single default namespace ART uses at startup. */
void *__loader_android_get_exported_namespace(const char *name)
{
    (void)name;
    return (void *)1;
}

void *__loader_android_create_namespace(const char *name,
                                        const char *ld_library_path,
                                        const char *default_library_path,
                                        unsigned long long type,
                                        const char *permitted,
                                        void *parent)
{
    (void)name; (void)ld_library_path; (void)default_library_path;
    (void)type; (void)permitted; (void)parent;
    return (void *)1;
}

int __loader_android_link_namespaces(void *ns, const char *soname,
                                     const char *ld_library_path)
{
    (void)ns; (void)soname; (void)ld_library_path;
    return 1;
}

int __loader_android_init_anonymous_namespace(const char *soname,
                                              const char *ld_library_path)
{
    (void)soname; (void)ld_library_path;
    return 1;
}

void __loader_android_dlwarning(void *obj, void *fn, void *sym)
{
    (void)obj; (void)fn; (void)sym;
}

void __loader_android_set_application_target_sdk_version(int version)
{
    (void)version;
}

void __loader_android_update_LD_LIBRARY_PATH(const char *path)
{
    (void)path;
}

void __loader_cfi_fail(void)
{
    __chk_fail();
}







