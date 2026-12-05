/* inputprobe.c - inspect QNX /dev/input pointer packets.
 *
 * Read-only probe.  It does not grab or consume the input device; it is used
 * to determine whether the Passport's touch controller is readable directly.
 */
#include <sys/dcmd_input.h>
#include <devctl.h>
#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <string.h>
#include <sys/select.h>
#include <sys/time.h>
#include <time.h>
#include <unistd.h>

static void dump(const unsigned char *p, int n)
{
    int i;
    for (i = 0; i < n; i++)
        printf("%02x ", p[i]);
    printf("\n");
}

int main(int argc, char **argv)
{
    const char *path = argc > 1 ? argv[1] : "/dev/input";
    struct _pointer_info info;
    fd_set rfds;
    struct timeval tv;
    int fd, rc, loops = 30;

    fd = open(path, O_RDONLY | O_NONBLOCK);
    printf("open %s fd=%d errno=%d (%s)\n", path, fd, errno, strerror(errno));
    if (fd < 0)
        return 1;

    memset(&info, 0, sizeof(info));
    errno = 0;
    rc = devctl(fd, _POINTERGETINFO, &info, sizeof(info), NULL);
    printf("POINTERGETINFO rc=%d errno=%d (%s) type=%d flags=%lx "
           "num_coord=%d num_pressure=%d mode=%d buttons=%lx\n",
           rc, errno, strerror(errno), info.type, info.flags,
           info.num_coord, info.num_pressure, info.mode, info.buttons);
    {
        int i;
        for (i = 0; i < _POINTER_IOCTL_MAX_POINTS; i++) {
            printf("range[%d] min=%ld max=%ld units=%lx\n", i,
                   info.range[i].min, info.range[i].max,
                   info.range[i].units);
        }
    }
    fflush(stdout);

    while (loops-- > 0) {
        FD_ZERO(&rfds);
        FD_SET(fd, &rfds);
        tv.tv_sec = 1;
        tv.tv_usec = 0;
        rc = select(fd + 1, &rfds, NULL, NULL, &tv);
        if (rc <= 0)
            continue;
        {
            unsigned char buf[256];
            ssize_t n = read(fd, buf, sizeof(buf));
            printf("read n=%d errno=%d (%s): ", (int)n, errno,
                   strerror(errno));
            if (n > 0)
                dump(buf, (int)n);
            else
                printf("\n");
            fflush(stdout);
        }
    }
    close(fd);
    return 0;
}
