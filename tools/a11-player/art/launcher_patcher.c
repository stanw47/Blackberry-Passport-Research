/* launcher_patcher - bypass the launcher's Trustpoint signer verification.
 *
 * The stock launcher imports the libtp CMS/X509 chain and rejects our
 * self-signed sys.android BAR.  Patch the running launcher's GOT entry for
 * tp_CmsSignedDecodeValidateSignerV2 (and ...ByKey) to a "mov r0,#0; bx lr"
 * gadget in the launcher's own .text, so the signer validation returns
 * success.  This is the AutoRoot v4 launcher_patcher equivalent.
 */
#include <errno.h>
#include <fcntl.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>

#define LOG "/tmp/launcher_patcher.log"

/* launcher.bin facts (QNX ARM ELF, base-relative) */
#define GOT_VALIDATE_V2      0x996dcUL
#define GOT_VALIDATE_V2_KEY  0x99714UL
#define GADGET_MOV0_BXLR     0x23360UL

static void logmsg(const char *fmt, ...)
{
    char b[512];
    va_list ap;
    int n, fd;
    va_start(ap, fmt);
    n = vsnprintf(b, sizeof(b), fmt, ap);
    va_end(ap);
    if (n <= 0)
        return;
    write(2, b, (size_t)n);
    fd = open(LOG, O_WRONLY | O_CREAT | O_APPEND, 0666);
    if (fd >= 0) {
        write(fd, b, (size_t)n);
        close(fd);
    }
}

static int find_pid(void)
{
    FILE *p = popen("pidin ar 2>/dev/null", "r");
    char line[512];
    int pid = -1;
    if (!p)
        return -1;
    while (fgets(line, sizeof(line), p)) {
        if (strstr(line, "/base/sbin/launcher")) {
            pid = atoi(line);
            break;
        }
    }
    pclose(p);
    return pid;
}

static unsigned long find_base(int pid)
{
    char path[64], line[1024];
    FILE *f;
    snprintf(path, sizeof(path), "/proc/%d/mappings", pid);
    f = fopen(path, "r");
    if (!f)
        return 0;
    while (fgets(line, sizeof(line), f)) {
        if (strstr(line, "/base/sbin/launcher")) {
            unsigned long base = strtoul(line + 2, 0, 16);
            fclose(f);
            return base;
        }
    }
    fclose(f);
    return 0;
}

static int patch_slot(int pid, unsigned long base, unsigned long got_off,
                      const char *what)
{
    char path[64];
    unsigned long got = base + got_off;
    unsigned long gadget = base + GADGET_MOV0_BXLR;
    unsigned long page = got & ~0xfffUL;
    void *m;
    int fd;

    snprintf(path, sizeof(path), "/proc/%d/as", pid);
    fd = open(path, O_RDWR);
    if (fd < 0) {
        logmsg("PATCH %s: open %s failed errno=%d (%s)\n", what, path,
               errno, strerror(errno));
        return -1;
    }
    m = mmap(0, 0x1000, PROT_READ | PROT_WRITE, MAP_SHARED, fd,
             (off_t)page);
    if (m == MAP_FAILED) {
        logmsg("PATCH %s: mmap %lx failed errno=%d (%s)\n", what, page,
               errno, strerror(errno));
        close(fd);
        return -1;
    }
    logmsg("PATCH %s: pid=%d base=%lx got=%lx old=%08lx -> %08lx\n",
           what, pid, base, got, *(unsigned long *)((char *)m +
           (got - page)), gadget);
    *(unsigned long *)((char *)m + (got - page)) = gadget;
    msync(m, 0x1000, MS_SYNC);
    munmap(m, 0x1000);
    close(fd);
    return 0;
}

int main(void)
{
    int pid;
    unsigned long base;

    logmsg("=== launcher_patcher start ===\n");
    pid = find_pid();
    if (pid < 0) {
        logmsg("launcher not found\n");
        return 1;
    }
    base = find_base(pid);
    if (!base) {
        logmsg("launcher base not found\n");
        return 1;
    }
    logmsg("launcher pid=%d base=%lx\n", pid, base);
    patch_slot(pid, base, GOT_VALIDATE_V2, "ValidateSignerV2");
    patch_slot(pid, base, GOT_VALIDATE_V2_KEY, "ValidateSignerV2ByKey");
    logmsg("=== launcher_patcher done ===\n");
    return 0;
}
