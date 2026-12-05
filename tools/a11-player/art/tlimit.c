/* tlimit: probe QNX per-process thread limits from the device (no stdio). */
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <pthread.h>
#include <sys/resource.h>

static void put(const char *s) { write(2, s, strlen(s)); }
static void putu(unsigned long v)
{
    char b[24];
    int i = sizeof(b) - 1;
    b[i] = 0;
    if (!v) { put("0"); return; }
    while (v && i > 0) { b[--i] = (char)('0' + (v % 10)); v /= 10; }
    put(b + i);
}
static void putsg(const char *k, long v)
{
    put(k);
    if (v < 0) { put("-"); putu((unsigned long)(-v)); }
    else putu((unsigned long)v);
    put("\n");
}

static void *idle(void *a)
{
    struct timespec ts;
    (void)a;
    ts.tv_sec = 60;
    ts.tv_nsec = 0;
    nanosleep(&ts, 0);
    return 0;
}

int main(void)
{
    pthread_attr_t at;
    pthread_t t;
    int i, rc;
    struct rlimit rl;
    int j;

    memset(&rl, 0, sizeof(rl));
    rc = getrlimit(RLIMIT_NTHR, &rl);
    putsg("getrlimit NTHR rc=", rc);
    putsg("  cur=", (long)rl.rlim_cur);
    putsg("  max=", (long)rl.rlim_max);
    putsg("  sizeof=", (long)sizeof(struct rlimit));
    {
        unsigned long *w = (unsigned long *)&rl;
        for (j = 0; j < 4; j++) {
            putsg("  raw=", (long)w[j]);
        }
    }

    rl.rlim_cur = rl.rlim_max = 0x7fffffffUL;
    rc = setrlimit(RLIMIT_NTHR, &rl);
    putsg("setrlimit NTHR rc=", rc);
    putsg("  errno=", errno);

    pthread_attr_init(&at);
    pthread_attr_setstacksize(&at, 512 * 1024);
    for (i = 0; i < 400; i++) {
        rc = pthread_create(&t, &at, idle, 0);
        if (rc) {
            putsg("FAIL at ", i);
            putsg("  rc=", rc);
            break;
        }
    }
    putsg("created=", i);
    sleep(10);
    return 0;
}
