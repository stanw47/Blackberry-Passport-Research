/* a11run.c - set gid/uid (and supplementary group) then exec a command.
 *
 * Started by the A11 player core/relay, which runs as android_root in the
 * stock player domain.  Like zygote, it has the QNX ability to switch to the
 * app runtime uid.  The runtime then writes the real /data/data/<pkg> tree,
 * not a private fake root.
 */
#include <errno.h>
#include <grp.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <unistd.h>

int main(int argc, char **argv)
{
    unsigned long uid, gid;
    gid_t g[1];

    if (argc < 4) {
        fprintf(stderr, "usage: a11run <uid> <gid> <cmd> [args...]\n");
        return 2;
    }
    uid = strtoul(argv[1], 0, 10);
    gid = strtoul(argv[2], 0, 10);
    g[0] = (gid_t)gid;
    if (setgroups(1, g) != 0)
        fprintf(stderr, "a11run: setgroups(%lu) errno=%d (%s)\n",
                gid, errno, strerror(errno));
    if (setgid((gid_t)gid) != 0) {
        fprintf(stderr, "a11run: setgid(%lu) errno=%d (%s)\n",
                gid, errno, strerror(errno));
        return 126;
    }
    if (setuid((uid_t)uid) != 0) {
        fprintf(stderr, "a11run: setuid(%lu) errno=%d (%s)\n",
                uid, errno, strerror(errno));
        return 126;
    }
    execv(argv[3], &argv[3]);
    fprintf(stderr, "a11run: execv(%s) errno=%d (%s)\n",
            argv[3], errno, strerror(errno));
    return 127;
}
