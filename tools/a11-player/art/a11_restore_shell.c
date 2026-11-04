#include <fcntl.h>
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

#define DIR   "/apps/sys.android.shell.gYABgCWpLq.7ipa6NFYT0JaLpt8/native"
#define REAL  DIR "/navigatorshell.real"
#define TMP   DIR "/navigatorshell.tmp"
#define SHELL DIR "/navigatorshell"
#define LOG   "/dev/shmem/a11_shell_restore.log"

static void note(const char *msg)
{
    int fd = open(LOG, O_WRONLY | O_CREAT | O_APPEND, 0666);
    if (fd >= 0) {
        write(fd, msg, strlen(msg));
        close(fd);
    }
}

int main(int argc, char **argv)
{
    char b[256];
    char buf[8192];
    int in, out;
    ssize_t n;
    int copied = 0;
    snprintf(b, sizeof(b), "restore shim pid=%d argc=%d argv0=%s\n",
             (int)getpid(), argc, argc > 0 && argv[0] ? argv[0] : "?");
    note(b);
    in = open(REAL, O_RDONLY);
    out = in >= 0 ? open(TMP, O_WRONLY | O_CREAT | O_TRUNC, 0555) : -1;
    if (in >= 0 && out >= 0) {
        copied = 1;
        while ((n = read(in, buf, sizeof(buf))) > 0) {
            if (write(out, buf, (size_t)n) != n) {
                copied = 0;
                break;
            }
        }
    }
    if (in >= 0)
        close(in);
    if (out >= 0)
        close(out);
    if (copied) {
        chmod(TMP, 0555);
        if (rename(TMP, SHELL) == 0) {
            note("restore shim: installed stock shell\n");
            execv(SHELL, argv);
        }
        note("restore shim: rename failed, exec .real\n");
    } else {
        note("restore shim: copy failed, exec .real\n");
    }
    execv(REAL, argv);
    note("restore shim: execv failed\n");
    return 127;
}
