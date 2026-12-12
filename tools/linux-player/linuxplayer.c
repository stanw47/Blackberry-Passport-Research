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
#include "linuxscreen.h"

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

#define GUEST_CMD SHARE "/guest.cmd"
#define APP_LAUNCH SHARE "/app.launch"
#define INPUT_LINE SHARE "/input.line"
#define STORE_CMD SHARE "/store.cmd"

static void write_file_line(const char *path, const char *line)
{
    int fd = open(path, O_WRONLY | O_CREAT | O_TRUNC, 0666);
    if (fd >= 0) {
        write(fd, line, strlen(line));
        write(fd, "\n", 1);
        close(fd);
    }
}

static void guest_send(int fd, const char *s)
{
    if (fd >= 0)
        write(fd, s, strlen(s));
}

static void handle_guest_line(char *line, int outfd)
{
    int x, y, dx, dy;

    if (!line || !*line)
        return;
    logmsg("ctl: %s", line);
    if (!strncmp(line, "launch ", 7)) {
        write_file_line(STORE_CMD, "hide");
        write_file_line(APP_LAUNCH, line);
        guest_send(outfd, "sh /mnt/app-launch.sh\n");
    } else if (!strcmp(line, "show-store")) {
        write_file_line(STORE_CMD, "show");
    } else if (sscanf(line, "tap %d %d", &x, &y) == 2) {
        (void)x;
        (void)y;
        write_file_line(INPUT_LINE, line);
        guest_send(outfd, "sh /mnt/input-once.sh\n");
    } else if (!strncmp(line, "key ", 4)) {
        write_file_line(INPUT_LINE, line);
        guest_send(outfd, "sh /mnt/input-once.sh\n");
    } else if (sscanf(line, "move %d %d", &x, &y) == 2) {
        write_file_line(INPUT_LINE, line);
        guest_send(outfd, "sh /mnt/input-once.sh\n");
    } else if (sscanf(line, "scroll %d %d %d", &x, &y, &dy) == 3) {
        write_file_line(INPUT_LINE, line);
        guest_send(outfd, "sh /mnt/input-once.sh\n");
    } else if (sscanf(line, "scroll %d %d", &dx, &dy) == 2) {
        (void)dx;
        (void)dy;
        write_file_line(INPUT_LINE, line);
        guest_send(outfd, "sh /mnt/input-once.sh\n");
    } else if (!strncmp(line, "raw ", 4)) {
        guest_send(outfd, line + 4);
        guest_send(outfd, "\n");
    }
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
            "    \"memory_size\": 256,\n"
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
    int ctl_fd = -1;
    off_t ctl_off = 0;
    struct stat ctl_st;
    static char pending[4096];
    size_t pending_len = 0;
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
    {
        int fl = fcntl(pipefd[1], F_GETFL, 0);
        if (fl >= 0)
            fcntl(pipefd[1], F_SETFL, fl | O_NONBLOCK);
    }
    write_pid(getpid());
    /* Never auto-open last session's guest app before a card asks for one. */
    unlink(SHARE "/app.cmd");
    screen_start();

    ctl_fd = open(GUEST_CMD, O_RDONLY);
    if (ctl_fd >= 0 && fstat(ctl_fd, &ctl_st) == 0)
        ctl_off = ctl_st.st_size;
    write_file_line(STORE_CMD, "show");

    {
        int slow = 0;
        while (!stop_requested) {
            if (++slow >= 6) {
                pid_t r;
                slow = 0;
                r = waitpid(child, &status, WNOHANG);
                if (r == child) {
                    child = 0;
                    break;
                }

                if (ctl_fd < 0) {
                    /* guest.cmd may be removed by install/clean and created
                     * again later; open it from the start when it reappears. */
                    ctl_fd = open(GUEST_CMD, O_RDONLY);
                    ctl_off = 0;
                }
                if (ctl_fd >= 0 && fstat(ctl_fd, &ctl_st) == 0 &&
                    ctl_st.st_size < ctl_off)
                    ctl_off = 0;
                if (ctl_fd >= 0 && fstat(ctl_fd, &ctl_st) == 0 &&
                    ctl_st.st_size > ctl_off) {
                    size_t room = sizeof(pending) - pending_len - 1;
                    ssize_t n = pread(ctl_fd, pending + pending_len, room,
                                      ctl_off);
                    if (n > 0) {
                        char *p, *nl;
                        pending_len += (size_t)n;
                        ctl_off += n;
                        pending[pending_len] = 0;
                        p = pending;
                        while ((nl = strchr(p, '\n')) != NULL) {
                            *nl = 0;
                            handle_guest_line(p, pipefd[1]);
                            p = nl + 1;
                        }
                        {
                            size_t rem = pending_len -
                                         (size_t)(p - pending);
                            memmove(pending, p, rem);
                            pending_len = rem;
                        }
                    }
                }
            }
            screen_tick(pipefd[1]);
            usleep(16000);
        }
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
