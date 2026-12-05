#include <sys/pathmgr.h>
#include <sys/procmgr.h>
#include <stdio.h>
#include <errno.h>
#include <string.h>

int main(int argc, char **argv)
{
    int rc;
    if (argc < 3) {
        printf("usage: %s <link> <target>\n", argv[0]);
        return 2;
    }
    rc = procmgr_ability(0, PROCMGR_ADN_ROOT | PROCMGR_AOP_ALLOW |
                         PROCMGR_AOP_INHERIT_YES,
                         PROCMGR_AID_PATHSPACE, PROCMGR_AID_EOL);
    printf("procmgr_ability(PATHSPACE) = %d errno=%d (%s)\n",
           rc, errno, strerror(errno));
    pathmgr_unlink(argv[1]);
    errno = 0;
    rc = pathmgr_symlink(argv[1], argv[2]);
    printf("pathmgr_symlink(%s, %s) = %d errno=%d (%s)\n",
           argv[1], argv[2], rc, errno, strerror(errno));
    return rc;
}
