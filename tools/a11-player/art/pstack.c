/* pstack.c - QNX thread sampler: reads /proc/<pid>/as thread status and
 * registers via DCMD_PROC_TIDSTATUS / DCMD_PROC_CURTHREAD / DCMD_PROC_GETGREG.
 * Built against QNX libc only.
 */
#include <fcntl.h>
#include <dlfcn.h>
#include <unistd.h>
#include <stdio.h>
#include <string.h>
#include <sys/types.h>
#include <sys/debug.h>
#include <sys/procfs.h>

static int (*p_devctl)(int, int, void *, size_t, void *);
static ssize_t (*p_pread)(int, void *, size_t, off_t);

static int atoi_simple(const char *s)
{
    int n = 0;
    while (s && *s >= '0' && *s <= '9')
        n = n * 10 + (*s++ - '0');
    return n;
}

static void put(const char *s)
{
    write(1, s, strlen(s));
}

int main(int argc, char **argv)
{
    void *h;
    int fd, tid, lo, hi;
    char b[256];
    int n;
    if (argc < 2)
        return 2;
    h = dlopen("libc.so.3", RTLD_NOW);
    if (h) {
        p_devctl = (int (*)(int, int, void *, size_t, void *))
            dlsym(h, "devctl");
        p_pread = (ssize_t (*)(int, void *, size_t, off_t))
            dlsym(h, "pread");
    }
    if (!p_devctl)
        return 3;
    fd = open(argv[1], O_RDWR);
    if (fd < 0) {
        put("pstack: open failed\n");
        return 4;
    }
    if (argc >= 3) {
        lo = hi = atoi_simple(argv[2]);
    } else {
        lo = 1;
        hi = 64;
    }
    for (tid = lo; tid <= hi; tid++) {
        debug_thread_t st;
        debug_greg_t gr;
        int rc;
        memset(&st, 0, sizeof(st));
        st.tid = tid;
        rc = p_devctl(fd, DCMD_PROC_TIDSTATUS, &st, sizeof(st), 0);
        if (rc != 0)
            continue;
        memset(&gr, 0, sizeof(gr));
        p_devctl(fd, DCMD_PROC_CURTHREAD, &tid, sizeof(tid), 0);
        p_devctl(fd, DCMD_PROC_GETGREG, &gr, sizeof(gr), 0);
        n = snprintf(b, sizeof(b),
                     "T %d state=%u ip=%08lx sp=%08lx lr=%08lx "
                     "syncid=%d sync=%08lx why=%u what=%u\n",
                     tid, (unsigned)st.state, (unsigned long)st.ip,
                     (unsigned long)st.sp, (unsigned long)gr.arm.gpr[14],
                     (int)st.blocked.sync.id,
                     (unsigned long)st.blocked.sync.sync,
                     (unsigned)st.why, (unsigned)st.what);
        if (n > 0)
            write(1, b, (size_t)n);
        if (p_pread && st.blocked.sync.sync) {
            unsigned long sw[2];
            ssize_t got = p_pread(fd, sw, sizeof(sw),
                                  (off_t)st.blocked.sync.sync);
            if (got == (ssize_t)sizeof(sw)) {
                char s3[160];
                int m = snprintf(s3, sizeof(s3),
                                 "  syncmem %08lx %08lx\n", sw[0], sw[1]);
                write(1, s3, (size_t)m);
            }
        }
        if (p_pread && st.sp) {
            unsigned long words[8];
            ssize_t got = p_pread(fd, words, sizeof(words), (off_t)st.sp);
            if (got > 0) {
                int k;
                char s2[160];
                int m = snprintf(s2, sizeof(s2), "  stk");
                for (k = 0; k < (int)(got / 4) && k < 8; k++) {
                    m += snprintf(s2 + m, sizeof(s2) - m, " %08lx",
                                  words[k]);
                }
                m += snprintf(s2 + m, sizeof(s2) - m, "\n");
                write(1, s2, (size_t)m);
            }
        }
    }
    close(fd);
    return 0;
}
