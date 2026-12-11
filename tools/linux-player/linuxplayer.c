/*
 * linuxplayer - silent BB10 backend for the Passport Linux player.
 *
 * Installed as a hidden system .bar (run_native,permanent,hidden), like the
 * stock 4.3 player.  It owns the VM process and the shared framebuffer; the
 * visible Store card maps /dev/shmem/linuxfb and renders it.
 *
 * TinyEMU and the firmware are bundled in native/sbin and native/share.
 * The writable VM image and 9P share live in
 * /accounts/1000/shared/misc/linux-player so they survive app updates.
 */
#include <errno.h>
#include <fcntl.h>
#include <limits.h>
#include <signal.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

#define RUNTIME "/accounts/1000/shared/misc/linux-player"
#define LOGFILE RUNTIME "/player.log"
#define PIDFILE RUNTIME "/player.pid"
#define CONFIG RUNTIME "/tinyemu-alpine.cfg"
#define IMAGE RUNTIME "/alpine.img"
#define SHARE RUNTIME "/linux-share"
#define FALLBACK_RUNTIME "/accounts/devuser/haret/linux-player"
#define FALLBACK_SHARE "/accounts/devuser/haret/linux-share"

static volatile sig_atomic_t stop_requested;

static void on_stop(int sig)
{
    (void)sig;
    stop_requested = 1;
}

static void logmsg(const char *fmt, ...)
{
    va_list ap;
    FILE *f = fopen(LOGFILE, "a");
    if (!f)
        return;
    va_start(ap, fmt);
    vfprintf(f, fmt, ap);
    va_end(ap);
    fputc('\n', f);
    fclose(f);
}

static int already_running(void)
{
    FILE *f = fopen(PIDFILE, "r");
    long pid = 0;
    if (!f)
        return 0;
    if (fscanf(f, "%ld", &pid) != 1 || pid <= 1) {
        fclose(f);
        return 0;
    }
    fclose(f);
    if (kill((pid_t)pid, 0) == 0) {
        logmsg("player already running pid=%ld", pid);
        return 1;
    }
    return 0;
}

static int write_pid(pid_t pid)
{
    FILE *f = fopen(PIDFILE, "w");
    if (!f)
        return -1;
    fprintf(f, "%ld\n", (long)pid);
    fclose(f);
    return 0;
}

static int write_config(const char *bindir, const char *fwdir)
{
    const char *image = IMAGE;
    const char *share = SHARE;
    FILE *f;

    if (access(image, R_OK | W_OK) != 0) {
        image = FALLBACK_RUNTIME "/alpine.img";
        share = FALLBACK_SHARE;
        if (access(image, R_OK | W_OK) != 0) {
            logmsg("no writable VM image at %s", IMAGE);
            return -1;
        }
    }

    f = fopen(CONFIG, "w");
    if (!f) {
        logmsg("cannot write %s: %s", CONFIG, strerror(errno));
        return -1;
    }
    fprintf(f,
            "{\n"
            "    \"version\": 1,\n"
            "    \"machine\": \"riscv64\",\n"
            "    \"memory_size\": 384,\n"
            "    \"bios\": \"%s/share/bbl64.bin\",\n"
            "    \"kernel\": \"%s/share/kernel-riscv64.bin\",\n"
            "    \"cmdline\": \"console=hvc0 root=/dev/vda rw init=/start.sh\",\n"
            "    \"drive0\": { \"file\": \"%s\" },\n"
            "    \"drive1\": { \"file\": \"" RUNTIME "/apps.img\" },\n"
            "    \"fs0\": { \"file\": \"%s\" },\n"
            "    \"eth0\": { \"driver\": \"user\" },\n"
            "    \"display0\": { \"device\": \"simplefb\", \"width\": 720, \"height\": 720 }\n"
            "}\n",
            fwdir, fwdir, image, share);
    fclose(f);
    (void)bindir;
    return 0;
}

int main(int argc, char **argv)
{
    char self[PATH_MAX];
    char bindir[PATH_MAX];
    char fwdir[PATH_MAX];
    char temubin[PATH_MAX];
    int pipefd[2];
    pid_t child;
    int status;
    int i;
    struct sigaction sa;

    (void)argc;

    mkdir(RUNTIME, 0775);
    if (already_running())
        return 0;

    if (argv[0] && realpath(argv[0], self)) {
        char *slash;
        snprintf(bindir, sizeof(bindir), "%s", self);
        slash = strrchr(bindir, '/');
        if (slash)
            *slash = 0;
        snprintf(fwdir, sizeof(fwdir), "%s", bindir);
        slash = strrchr(fwdir, '/');
        if (slash)
            *slash = 0;
    } else {
        snprintf(bindir, sizeof(bindir), "%s", FALLBACK_RUNTIME);
        snprintf(fwdir, sizeof(fwdir), "%s", FALLBACK_RUNTIME);
    }

    snprintf(temubin, sizeof(temubin), "%s/temu", bindir);
    if (access(temubin, X_OK) != 0) {
        snprintf(bindir, sizeof(bindir), "%s", FALLBACK_RUNTIME);
        snprintf(fwdir, sizeof(fwdir), "%s", FALLBACK_RUNTIME);
        snprintf(temubin, sizeof(temubin), "%s/temu", bindir);
    }
    if (access(temubin, X_OK) != 0) {
        logmsg("temu not found (tried %s/temu)", bindir);
        return 1;
    }

    if (write_config(bindir, fwdir) != 0)
        return 1;

    /* Keep the backend alive while the guest runs. */
    memset(&sa, 0, sizeof(sa));
    sa.sa_handler = on_stop;
    sigaction(SIGTERM, &sa, NULL);
    sigaction(SIGINT, &sa, NULL);
    sigaction(SIGHUP, &sa, NULL);

    if (pipe(pipefd) != 0) {
        logmsg("pipe: %s", strerror(errno));
        return 1;
    }

    child = fork();
    if (child < 0) {
        logmsg("fork: %s", strerror(errno));
        return 1;
    }
    if (child == 0) {
        int logfd;
        close(pipefd[1]);
        dup2(pipefd[0], 0);
        close(pipefd[0]);
        logfd = open(LOGFILE, O_WRONLY | O_CREAT | O_APPEND, 0666);
        if (logfd >= 0) {
            dup2(logfd, 1);
            dup2(logfd, 2);
            close(logfd);
        }
        chdir(RUNTIME);
        execl(temubin, "temu", "-rw", CONFIG, (char *)NULL);
        _exit(127);
    }

    close(pipefd[0]);
    write_pid(getpid());

    while (!stop_requested) {
        pid_t r = waitpid(child, &status, WNOHANG);
        if (r == child) {
            child = 0;
            break;
        }
        usleep(200000);
    }

    if (stop_requested && child > 0) {
        /* Ask the guest to sync and power off cleanly before we exit. */
        const char *cmd = "sync\npoweroff -f\n";
        write(pipefd[1], cmd, strlen(cmd));
        for (i = 0; i < 50; i++) {
            if (waitpid(child, &status, WNOHANG) == child) {
                child = 0;
                break;
            }
            usleep(200000);
        }
        if (child > 0)
            kill(child, SIGKILL);
    }

    unlink(PIDFILE);
    logmsg("player stopped");
    return 0;
}
