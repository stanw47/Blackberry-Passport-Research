/* alrm.c - minimal QNX helper: SignalKill(node,pid,tid,sig,0,0).
 * Built against QNX libc only (no shim / liba11compat), so it can be run
 * while the A11 player is stuck.
 */
#include <dlfcn.h>
#include <unistd.h>

static int num(const char *s)
{
    int n = 0;
    while (s && *s >= '0' && *s <= '9')
        n = n * 10 + (*s++ - '0');
    return n;
}

int main(int argc, char **argv)
{
    void *h;
    int (*sk)(unsigned, int, int, int, int, int);
    if (argc < 4)
        return 2;
    h = dlopen("libc.so.3", RTLD_NOW);
    sk = h ? (int (*)(unsigned, int, int, int, int, int))
        dlsym(h, "SignalKill") : 0;
    if (!sk)
        return 3;
    return sk(0, num(argv[1]), num(argv[2]), num(argv[3]), 0, 0);
}
