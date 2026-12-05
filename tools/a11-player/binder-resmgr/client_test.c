/* client_test.c - minimal QNX-side BINDER_VERSION client.
 *
 * Opens the binder resmgr at argv[1] (default /dev/binder) and issues the
 * A11 BINDER_VERSION dcmd, which must return protocol 8.
 */
#include <fcntl.h>
#include <unistd.h>
#include <stdio.h>
#include <string.h>
#include <errno.h>
#include <devctl.h>

#include "binder_abi.h"

static void out(const char *s)
{
    write(1, s, strlen(s));
}

int main(int argc, char **argv)
{
    const char *path = (argc > 1 && argv[1] && argv[1][0]) ? argv[1]
                                                           : "/dev/binder";
    struct binder_version v;
    char msg[160];
    int fd, r, n;

    memset(&v, 0, sizeof(v));
    fd = open(path, O_RDWR);
    if (fd < 0) {
        n = snprintf(msg, sizeof(msg), "CLIENT open %s failed errno=%d\n",
                     path, errno);
        if (n > 0) write(1, msg, (size_t)n);
        return 1;
    }
    errno = 0;
    r = devctl(fd, BINDER_VERSION, &v, sizeof(v), NULL);
    n = snprintf(msg, sizeof(msg),
                 "CLIENT path=%s devctl=%d errno=%d protocol=%d\n",
                 path, r, errno, v.protocol_version);
    if (n > 0) write(1, msg, (size_t)n);
    close(fd);
    if (r != 0)
        return 2;
    return (v.protocol_version == BINDER_CURRENT_PROTOCOL_VERSION) ? 0 : 3;
}
