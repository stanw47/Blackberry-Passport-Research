/* navigatorshell_shim.c - reversible logging shim for BB10's Android shell.
 *
 * Installed as sys.android.shell's native/navigatorshell.  It records the
 * launch handoff (argv, environment, ANDROID_URI) and then execs the original
 * binary (renamed navigatorshell.real), so the stock 4.3 runtime keeps working.
 *
 * A11_SHELL_LOG overrides the log path; A11_SHELL_REAL overrides the real
 * binary (used for a harmless local chain test).
 */
#include <errno.h>
#include <fcntl.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define DEFAULT_LOG "/dev/shmem/a11_navigatorshell.log"
#define DEFAULT_REAL \
    "/apps/sys.android.shell.gYABgCWpLq.7ipa6NFYT0JaLpt8/native/navigatorshell.real"

static int g_fd = -1;

static void shim_log(const char *fmt, ...)
{
    char buf[1024];
    va_list ap;
    int n;
    if (g_fd < 0)
        return;
    va_start(ap, fmt);
    n = vsnprintf(buf, sizeof(buf), fmt, ap);
    va_end(ap);
    if (n > 0) {
        if (n > (int)sizeof(buf))
            n = (int)sizeof(buf);
        (void)write(g_fd, buf, (size_t)n);
    }
}

int main(int argc, char **argv, char **envp)
{
    const char *logpath = getenv("A11_SHELL_LOG");
    const char *real = getenv("A11_SHELL_REAL");
    char cwd[512];
    char **e;
    int i;

    if (!logpath || !*logpath)
        logpath = DEFAULT_LOG;
    g_fd = open(logpath, O_WRONLY | O_CREAT | O_APPEND, 0666);
    if (g_fd >= 0) {
        shim_log("=== a11 navigatorshell shim pid=%d uid=%d gid=%d ===\n",
                 (int)getpid(), (int)getuid(), (int)getgid());
        shim_log("cwd=%s\n", getcwd(cwd, sizeof(cwd)) ? cwd : "(null)");
        for (i = 0; i < argc; i++)
            shim_log("argv[%d]=%s\n", i, argv[i] ? argv[i] : "(null)");
        for (e = envp; e && *e; e++)
            shim_log("env %s\n", *e);
        shim_log("ANDROID_URI=%s\n",
                 getenv("ANDROID_URI") ? getenv("ANDROID_URI") : "(null)");
        shim_log("A11_SHELL_REAL=%s\n", real ? real : "(default)");
        fsync(g_fd);
        close(g_fd);
        g_fd = -1;
    }

    if (!real || !*real)
        real = DEFAULT_REAL;
    execv(real, argv);
    execv("navigatorshell.real", argv);
    execv("./navigatorshell.real", argv);

    g_fd = open(logpath, O_WRONLY | O_CREAT | O_APPEND, 0666);
    if (g_fd >= 0) {
        shim_log("a11 shim: exec %s failed: %s\n", real, strerror(errno));
        close(g_fd);
    }
    return 127;
}
