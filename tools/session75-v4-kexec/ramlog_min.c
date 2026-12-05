/*
 * ramlog_min - read the kernel ram_console region (0x3F000000, 2 MB) from QNX
 * after a failed handoff and print printable strings.
 *
 * Usage: ramlog
 */
typedef unsigned int u32;
typedef unsigned long long u64;
typedef unsigned char u8;

extern int  write(int fd, const void *buf, unsigned int n);
extern void exit(int code);
extern int  errno;
extern int  procmgr_ability(int pid, unsigned flags, ...);
extern int  msync(void *addr, unsigned int len, int flags);
extern void *mmap_device_memory(void *addr, unsigned int len, int prot, int flags, u64 phys);

#define PROCMGR_AID_MEM_PHYS    16u
#define PROCMGR_AOP_ALLOW       0x00020000u
#define PROCMGR_AOP_SUBRANGE    0x00040000u
#define PROCMGR_AOP_INHERIT_YES 0x00400000u
#define PROCMGR_ADN_ROOT        0x10000000u
#define PROCMGR_AID_EOL         0xffffu
#define MAP_SHARED 0x00000001
#define MAP_PHYS   0x00010000
#define PROT_READ  0x00000100
#define PROT_WRITE 0x00000200
#define MAP_FAILED ((void *)-1)
#define RC_PHYS    0x50000000u
#define RC_SIZE    0x00100000u

static unsigned int slen(const char *s) { unsigned int n = 0; while (s[n]) n++; return n; }
static void outs(const char *s) { write(1, s, slen(s)); }
static int streq(const char *a, const char *b) { while (*a && *a == *b) { a++; b++; } return *a == *b; }

int main(int argc, char **argv)
{
    int rc;
    unsigned char *b;
    unsigned int i, run = 0, out = 0;
    unsigned char *start;

    rc = procmgr_ability(0, PROCMGR_ADN_ROOT | PROCMGR_AOP_ALLOW |
                         PROCMGR_AOP_SUBRANGE | PROCMGR_AOP_INHERIT_YES,
                         PROCMGR_AID_MEM_PHYS, 0ULL, ~0ULL, PROCMGR_AID_EOL);
    outs("procmgr_ability rc=");
    {
        char r[12];
        int n = 0, v = (int)rc;
        if (!v) r[n++] = '0';
        while (v) { r[n++] = (char)('0' + v % 10); v /= 10; }
        while (n) { n--; write(1, &r[n], 1); }
    }
    outs("\n");

    b = mmap_device_memory(0, RC_SIZE, PROT_READ | PROT_WRITE, MAP_PHYS | MAP_SHARED, (u64)RC_PHYS);
    if (b == MAP_FAILED) { outs("map ram_console failed\n"); return 1; }
    if (argc > 1 && streq(argv[1], "mark")) {
        const char *m = "RAMLOG-MARK-0123456789ABCDEF";
        unsigned int k;
        for (k = 0; k < 32; k++) { b[0x100 + k] = (unsigned char)m[k % 27]; b[0x1000 + k] = (unsigned char)m[k % 27]; }
        msync(b, 4096, 0);
        outs("marker written at 0x50000100/0x50001000\n");
        return 0;
    }
    outs("ram_console @0x50000000\n");

    start = b;
    for (i = 0; i < RC_SIZE; i++) {
        unsigned char c = b[i];
        if ((c >= 0x20 && c < 0x7f) || c == '\n' || c == '\r' || c == '\t') {
            if (!run) start = b + i;
            run++;
        } else {
            if (run >= 4 && out < 500000) {
                write(1, start, run);
                write(1, "\n", 1);
                out += run + 1;
            }
            run = 0;
        }
    }
    if (run >= 4 && out < 500000) { write(1, start, run); write(1, "\n", 1); }
    outs("--- end ---\n");
    return 0;
}



