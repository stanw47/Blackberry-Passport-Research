/*
 * loop_min - no-return isolation test.
 *
 * Allocates a real physical page from the QNX allocator, writes `b .` there,
 * builds an MMU-off-only trampoline at an identity page, and jumps. If the
 * device goes black and stays black (watchdog disabled), the no-return path and
 * the allocator-provided physical address are good. If it resets, the path is
 * the problem, not the Linux image.
 *
 * Usage: loop [--dry]
 */
typedef unsigned int u32;
typedef unsigned long long u64;

extern int  open(const char *path, int flags, ...);
extern int  close(int fd);
extern int  write(int fd, const void *buf, unsigned int n);
extern void exit(int code);
extern int  errno;
extern int  procmgr_ability(int pid, unsigned flags, ...);
extern void *mmap64(void *addr, unsigned int len, int prot, int flags, int fd, long long off);
extern int  mem_offset64(const void *addr, int fd, unsigned int len, long long *off, unsigned int *contig);
extern int  msync(void *addr, unsigned int len, int flags);
extern int  pread64(int fd, void *buf, unsigned int n, long long off);
extern int  pwrite64(int fd, const void *buf, unsigned int n, long long off);

#define O_RDWR 2
#define PROCMGR_AID_MEM_PHYS    16u
#define PROCMGR_AOP_ALLOW       0x00020000u
#define PROCMGR_AOP_SUBRANGE    0x00040000u
#define PROCMGR_AOP_INHERIT_YES 0x00400000u
#define PROCMGR_ADN_ROOT        0x10000000u
#define PROCMGR_AID_EOL         0xffffu
#define MAP_SHARED   0x00000001
#define MAP_FIXED    0x00000010
#define MAP_PHYS     0x00010000
#define MAP_ANON     0x00080000
#define MAP_BELOW16M 0x00040000
#define PROT_READ    0x00000100
#define PROT_WRITE   0x00000200
#define PROT_EXEC    0x00000400
#define MS_INVALIDATE_ICACHE 0x1000000
#define NOFD         (-1)
#define MAP_FAILED   ((void *)-1)
#define SLOT_VA      0xfe21151cUL
#define SLOT_EXPECT  0xfe1e057cUL

static int kfd = -1;
static volatile u32 g_tramp;

static unsigned int slen(const char *s) { unsigned int n = 0; while (s[n]) n++; return n; }
static void outs(const char *s) { write(1, s, slen(s)); }
static char *put_u32(char *p, u32 v, int min)
{
    char t[16]; int n = 0;
    if (!v) t[n++] = '0';
    while (v) { int d = (int)(v & 15); t[n++] = (char)(d < 10 ? '0' + d : 'a' + d - 10); v >>= 4; }
    while (n < min) t[n++] = '0';
    while (n) *p++ = t[--n];
    return p;
}
static void out_u32x(u32 v, int w) { char b[16]; char *p = put_u32(b, v, w); write(1, b, (unsigned int)(p - b)); }
static void out_u64x(u64 v) { out_u32x((u32)(v >> 32), 8); out_u32x((u32)v, 8); }
static void nl(void) { outs("\n"); }
static void kv(const char *k, u64 v) { outs(k); outs(" = 0x"); out_u64x(v); nl(); }
static int streq(const char *a, const char *b) { while (*a && *a == *b) { a++; b++; } return *a == *b; }

__attribute__((noinline, used))
static void payload(void)
{
    ((void (*)(void))(unsigned long)g_tramp)();
    for (;;) { }
}

static void trigger_ring0(void)
{
    register unsigned int r12 __asm__("r12") = 105;
    __asm__ __volatile__("svc #0x51" : "+r"(r12) : : "memory", "cc");
}

/* MMU off only (caches left as-is), then r0=0 r1=0 r2=0 r6=target pc=target.
 * Literals at +0x2c (r2) and +0x30 (r6), patched at runtime. */
static u32 tramp_code[] = {
    0xf10c00c0u, 0xee114f10u, 0xe3c45001u, 0xee015f10u,
    0xf57ff06fu, 0xe3a00000u, 0xe3a01000u, 0xe59f2008u,
    0xe59f6008u, 0xe1a0f006u, 0xe1a00000u, 0x00000000u,
    0x00000000u
};

int main(int argc, char **argv)
{
    int dry = 0, i, rc;
    void *p, *id;
    long long phys = -1, iphys = -1;
    unsigned int contig = 0;
    u32 slot = 0, pip;

    for (i = 1; i < argc; i++) if (streq(argv[i], "--dry")) dry = 1;

    kfd = open("/proc/1/as", O_RDWR);
    if (kfd < 0) { outs("open /proc/1/as failed\n"); return 1; }

    rc = procmgr_ability(0, PROCMGR_ADN_ROOT | PROCMGR_AOP_ALLOW |
                         PROCMGR_AOP_SUBRANGE | PROCMGR_AOP_INHERIT_YES,
                         PROCMGR_AID_MEM_PHYS, 0ULL, ~0ULL, PROCMGR_AID_EOL);
    outs("procmgr_ability rc="); out_u32x((u32)rc, 0); nl();

    /* target: allocator-provided physical page with `b .` */
    p = mmap64(0, 4096, PROT_READ | PROT_WRITE | PROT_EXEC,
               MAP_PHYS | MAP_ANON | MAP_SHARED, NOFD, 0);
    if (p == MAP_FAILED) { outs("target alloc failed\n"); return 1; }
    if (mem_offset64(p, NOFD, 4096, &phys, &contig) || phys <= 0) { outs("target mem_offset failed\n"); return 1; }
    ((volatile u32 *)p)[0] = 0xeafffffeu;   /* b . */
    msync(p, 4096, MS_INVALIDATE_ICACHE);
    kv("target phys", (u64)phys);

    /* identity trampoline page */
    id = mmap64(0, 4096, PROT_READ | PROT_WRITE | PROT_EXEC,
                MAP_PHYS | MAP_ANON | MAP_SHARED | MAP_BELOW16M, NOFD, 0);
    if (id == MAP_FAILED) { outs("tramp alloc failed\n"); return 1; }
    if (mem_offset64(id, NOFD, 4096, &iphys, &contig) || iphys <= 0 || iphys >= 0x80000000LL) {
        outs("tramp mem_offset failed\n"); return 1;
    }
    {
        void *id2 = mmap64((void *)(unsigned long)iphys, 4096,
                           PROT_READ | PROT_WRITE | PROT_EXEC,
                           MAP_PHYS | MAP_SHARED | MAP_FIXED, NOFD, iphys);
        if (id2 == MAP_FAILED || (u64)(unsigned long)id2 != (u64)iphys) {
            outs("tramp identity map failed\n"); return 1;
        }
        id = id2;
    }
    kv("tramp id/phys", (u64)(unsigned long)id);
    tramp_code[12] = (u32)phys;              /* r6 = target */
    for (i = 0; i < (int)(sizeof(tramp_code) / sizeof(tramp_code[0])); i++)
        ((volatile u32 *)id)[i] = tramp_code[i];
    msync(id, 4096, MS_INVALIDATE_ICACHE);

    if (pread64(kfd, &slot, 4, (long long)SLOT_VA) != 4) { outs("slot read failed\n"); return 1; }
    outs("slot105 = 0x"); out_u32x(slot, 8); outs(" (expect 0x"); out_u32x(SLOT_EXPECT, 8); outs(")\n");
    if (slot != SLOT_EXPECT) { outs("slot mismatch\n"); return 3; }
    pip = (u32)(unsigned long)&payload;
    g_tramp = (u32)(unsigned long)id;
    outs("payload = 0x"); out_u32x(pip, 8); nl();

    if (dry) { outs("dry run: loop page + trampoline ready\n"); return 0; }

    if (pwrite64(kfd, &pip, 4, (long long)SLOT_VA) != 4) { outs("slot write failed\n"); return 1; }
    outs("jumping to loop page (no return)\n");
    trigger_ring0();
    outs("unexpected return\n");
    return 1;
}
