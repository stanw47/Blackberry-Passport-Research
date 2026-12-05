#include <errno.h>
#include <fcntl.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

#define LOG "/dev/shmem/ppsmon.log"

static int logfd = -1;

static void note(const char *fmt, ...)
{
    char buf[8192];
    va_list ap;
    int n;
    va_start(ap, fmt);
    n = vsnprintf(buf, sizeof(buf), fmt, ap);
    va_end(ap);
    if (n > 0 && logfd >= 0) {
        if (n > (int)sizeof(buf))
            n = (int)sizeof(buf);
        write(logfd, buf, (size_t)n);
    }
}

static void monitor(const char *path)
{
    int fd = open(path, O_RDONLY);
    char buf[8192];
    if (fd < 0) {
        note("open %s failed errno=%d\n", path, errno);
        return;
    }
    note("monitor %s fd=%d\n", path, fd);
    for (;;) {
        ssize_t n = read(fd, buf, sizeof(buf) - 1);
        if (n <= 0) {
            note("read %s n=%d errno=%d\n", path, (int)n, errno);
            sleep(1);
            continue;
        }
        buf[n] = 0;
        note("%s <<< %s\n", path, buf);
    }
}

int main(int argc, char **argv)
{
    pid_t p;
    (void)argc;
    (void)argv;
    logfd = open(LOG, O_WRONLY | O_CREAT | O_APPEND, 0666);
    if (logfd < 0)
        return 1;
    note("ppsmon start pid=%d\n", (int)getpid());
    p = fork();
    if (p == 0) {
        monitor("/pps/services/android/control?wait,delta");
        _exit(0);
    }
    p = fork();
    if (p == 0) {
        monitor("/pps/services/android/status?wait,delta");
        _exit(0);
    }
    p = fork();
    if (p == 0) {
        monitor("/pps/services/navigator/control?wait,delta");
        _exit(0);
    }
    sleep(300);
    note("ppsmon parent exit\n");
    return 0;
}
