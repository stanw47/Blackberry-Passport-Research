/* a11core.c - A11 player core launched by the stock start script.
 *
 * Runs in the player app domain as uid 800 (android_root) when executed as
 * /system/bin/init by android_launcher.  It creates the stock Android PPS
 * objects early (control + status) so the shell's waitForAP handoff does not
 * stall, then starts the control relay and installer registrar from the A11
 * payload and stays alive as "init" for the stock supervisor.
 */
#include <errno.h>
#include <fcntl.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

#define PAYLOAD "/accounts/devuser/a11art"
#define LOG "/dev/shmem/a11_core.log"
#define STATUS "/pps/services/android/status"
#define CONTROL "/pps/services/android/control"

static const char *env_or(const char *name, const char *def)
{
    const char *v = getenv(name);
    return (v && *v) ? v : def;
}

static void logf_(int fd, const char *fmt, ...)
{
    char b[512];
    va_list ap;
    int n;
    if (fd < 0)
        return;
    va_start(ap, fmt);
    n = vsnprintf(b, sizeof(b), fmt, ap);
    va_end(ap);
    if (n > 0)
        write(fd, b, (size_t)n);
}

/* The stock init/launcher creates these objects as android_root/system.  When
 * a11core runs as init it runs after android_launcher's setuid(800), so it is
 * the creator.  Retry is kept for the early-boot window. */
static int open_retry(const char *path, int flags, int mode, int log,
                      const char *what)
{
    int i, fd;
    for (i = 0; i < 120; i++) {
        fd = open(path, flags, mode);
        if (fd >= 0)
            return fd;
        if ((i % 10) == 0)
            logf_(log, "%s open retry %d errno=%d (%s)\n",
                  what, i, errno, strerror(errno));
        sleep(1);
    }
    logf_(log, "%s open failed errno=%d (%s)\n", what, errno, strerror(errno));
    return -1;
}

static void publish_status(int log, const char *path)
{
    static const char st[] =
        "@status\n"
        "state::running\n"
        "initializing:b:false\n"
        "mode::normal\n"
        "fullscreen:b:false\n"
        "wakelock:b:false\n";
    int fd = open_retry(path, O_WRONLY | O_CREAT, 0664, log, "status");
    if (fd < 0)
        return;
    if (write(fd, st, strlen(st)) < 0)
        logf_(log, "status write errno=%d (%s)\n", errno, strerror(errno));
    else
        logf_(log, "status published %s\n", path);
    close(fd);
}

static void create_control(int log, const char *path)
{
    int fd = open_retry(path, O_WRONLY | O_CREAT, 0666, log, "control");
    if (fd < 0)
        return;
    if (write(fd, "@control\n", 9) < 0)
        logf_(log, "control write errno=%d (%s)\n", errno, strerror(errno));
    else
        logf_(log, "control object ready %s\n", path);
    close(fd);
    /* PPS honors the creating process umask (usually 022), so explicitly
     * open the control object to the card shell (apps uid). */
    chmod(path, 0666);
}

int main(int argc, char **argv)
{
    int log;
    pid_t p;
    const char *payload = env_or("A11_PAYLOAD", PAYLOAD);
    const char *status = env_or("A11_STATUS_PATH", STATUS);
    const char *control = env_or("A11_CONTROL_PATH", CONTROL);
    char root[512], relay[512], registrar[512];

    log = open(LOG, O_WRONLY | O_CREAT | O_APPEND, 0666);
    logf_(log, "a11core start pid=%d uid=%d gid=%d payload=%s\n",
          (int)getpid(), (int)getuid(), (int)getgid(), payload);

    /* The stock shell launches the player app (android_launcher) which may
     * hand us the A11 app uid instead of android_root.  The PPS control and
     * status objects require android_root (800).  Re-exec ourselves as 800
     * through the trusted AutoRoot __root wrapper, keeping the same PID and
     * the "init" process name. */
    if (getuid() != 800) {
        int p[2];
        pid_t c;
        const char *script =
            "exec /apps/a11payload/a11run 800 800 /system/bin/init\n";
        logf_(log, "uid=%d != 800; re-exec via __root\n", (int)getuid());
        if (pipe(p) != 0) {
            logf_(log, "pipe failed errno=%d (%s)\n", errno, strerror(errno));
            return 1;
        }
        c = fork();
        if (c == 0) {
            close(p[0]);
            if (write(p[1], script, strlen(script)) < 0)
                _exit(1);
            close(p[1]);
            _exit(0);
        }
        if (c < 0) {
            logf_(log, "fork failed errno=%d (%s)\n", errno, strerror(errno));
            return 1;
        }
        close(p[1]);
        if (dup2(p[0], 0) < 0) {
            logf_(log, "dup2 failed errno=%d (%s)\n", errno, strerror(errno));
            return 1;
        }
        close(p[0]);
        execl("/base/bin/__root", "/system/bin/init", (char *)0);
        logf_(log, "__root exec failed errno=%d (%s)\n",
              errno, strerror(errno));
        return 1;
    }

    snprintf(root, sizeof(root), "%s/root", payload);
    setenv("ANDROID_DATA", "/data", 1);
    setenv("ANDROID_ROOT", root, 1);
    setenv("A11_PAYLOAD", payload, 1);
    setenv("A11BIN", payload, 1);

    /* The shell waits for control and status; create both before any other
     * work so the card does not stall at 80%. */
    create_control(log, control);
    publish_status(log, status);

    if (argc > 1 && strcmp(argv[1], "--status-only") == 0) {
        logf_(log, "status-only done\n");
        return 0;
    }

    snprintf(relay, sizeof(relay), "%s/a11_control_relay.sh", payload);
    snprintf(registrar, sizeof(registrar), "%s/a11_registrar.sh", payload);

    p = fork();
    if (p == 0) {
        execl("/bin/sh", "sh", relay, (char *)0);
        logf_(log, "relay exec errno=%d (%s)\n", errno, strerror(errno));
        _exit(127);
    }
    logf_(log, "relay pid=%d %s\n", (int)p, relay);

    p = fork();
    if (p == 0) {
        execl("/bin/sh", "sh", registrar, (char *)0);
        logf_(log, "registrar exec errno=%d (%s)\n", errno, strerror(errno));
        _exit(127);
    }
    logf_(log, "registrar pid=%d %s\n", (int)p, registrar);

    for (;;)
        sleep(3600);
    return 0;
}
