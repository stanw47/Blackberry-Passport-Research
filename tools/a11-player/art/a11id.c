#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>

int main(void)
{
    gid_t groups[32];
    int n = getgroups(32, groups);
    int i;
    printf("uid=%d euid=%d gid=%d egid=%d ngroups=%d",
           (int)getuid(), (int)geteuid(), (int)getgid(), (int)getegid(), n);
    for (i = 0; i < n; i++)
        printf(" g%d", (int)groups[i]);
    printf("\n");
    fflush(stdout);
    return 0;
}
