/*
 * phase3_min - Phase 3b: ring0 call into an identity-mapped trampoline that
 * turns the MMU off and back on, then returns.
 *
 *   1. MEM_PHYS + allocate a page below 16 MB (MAP_BELOW16M)
 *   2. identity-map it (VA == PA) with MAP_FIXED, PROT_EXEC
 *   3. write the MMU toggle trampoline there
 *   4. arm kernel call-table slot #105 at payload()
 *   5. payload writes 0x11111111, calls the identity trampoline (MMU off/on),
 *      writes 0x22222222, returns
 *   6. restore slot #105 and verify the cell
 *
 * If the device is alive and the cell is 0x22222222, the identity page +
 * MMU-off/on path works; the next step is a no-return jump to Linux.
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
extern int  mprotect(void *addr, unsigned int len, int prot);
extern int  mem_offset64(const void *addr, int fd, unsigned int len, long long *off, unsigned int *contig);
extern int  msync(void *addr, unsigned int len, int flags);
extern int  munmap(void *addr, unsigned int len);
extern int  pread64(int fd, void *buf, unsigned int n, long long off);
extern int  pwrite64(int fd, const void *buf, unsigned int n, long long off);

#define PROCMGR_AID_MEM_PHYS    16u
#define PROCMGR_AOP_ALLOW       0x00020000u
#define PROCMGR_AOP_SUBRANGE    0x00040000u
#define PROCMGR_AOP_INHERIT_YES 0x00400000u
#define PROCMGR_ADN_ROOT        0x10000000u
#define PROCMGR_AID_EOL         0xffffu

#define O_RDWR       2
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
#define CELL_VA      0xfe218000UL
#define MAGIC_ARMED  0x11111111UL
#define MAGIC_DONE   0x22222222UL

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

static int r32(u64 a, u32 *v) { return pread64(kfd, v, 4, (long long)a) == 4 ? 0 : -1; }
static int w32(u64 a, u32 v) { return pwrite64(kfd, &v, 4, (long long)a) == 4 ? 0 : -1; }

__attribute__((noinline, used))
static void payload(void)
{
    *(volatile u32 *)CELL_VA = MAGIC_ARMED;
    if (g_tramp)
        ((void (*)(void))(unsigned long)g_tramp)();
    *(volatile u32 *)CELL_VA = MAGIC_DONE;
}

static void trigger_ring0(void)
{
    register unsigned int r12 __asm__("r12") = 105;
    __asm__ __volatile__("svc #0x51" : "+r"(r12) : : "memory", "cc");
}

/* mrc p15,0,r0,c1,c0,0 ; bic r1,r0,#1 ; mcr p15,0,r1,c1,c0,0 ; isb ;
   nop ; nop ; mcr p15,0,r0,c1,c0,0 ; isb ; bx lr */
static const u32 tramp_code[] = {
    0xee110f10u, /* mrc  p15,0,r0,c1,c0,0  (SCTLR) */
    0xe3c01001u, /* bic  r1,r0,#1           (clear M) */
    0xee011f10u, /* mcr  p15,0,r1,c1,c0,0   (MMU off) */
    0xf57ff06fu, /* isb sy                  (correct ARMv7 ISB) */
    0xe1a00000u, /* nop (mov r0,r0) */
    0xe1a00000u, /* nop (mov r0,r0) */
    0xee010f10u, /* mcr  p15,0,r0,c1,c0,0   (restore, MMU on) */
    0xf57ff06fu, /* isb sy */
    0xe12fff1eu  /* bx   lr */
};

int main(int argc, char **argv)
{
    int dry = 0, i, rc;
    void *p, *id;
    long long phys = -1;
    unsigned int contig = 0;
    u32 slot = 0, cell = 0, pip;

    for (i = 1; i < argc; i++)
        if (streq(argv[i], "--dry")) dry = 1;

    kfd = open("/proc/1/as", O_RDWR);
    if (kfd < 0) { outs("open /proc/1/as failed\n"); return 1; }

    rc = procmgr_ability(0,
            PROCMGR_ADN_ROOT | PROCMGR_AOP_ALLOW | PROCMGR_AOP_SUBRANGE | PROCMGR_AOP_INHERIT_YES,
            PROCMGR_AID_MEM_PHYS, 0ULL, ~0ULL, PROCMGR_AID_EOL);
    outs("procmgr_ability rc="); out_u32x((u32)rc, 0); outs(" errno="); out_u32x((u32)errno, 0); nl();

    p = mmap64(0, 4096, PROT_READ | PROT_WRITE | PROT_EXEC,
               MAP_PHYS | MAP_ANON | MAP_SHARED | MAP_BELOW16M, NOFD, 0);
    if (p == MAP_FAILED)
        p = mmap64(0, 4096, PROT_READ | PROT_WRITE,
                   MAP_PHYS | MAP_ANON | MAP_SHARED | MAP_BELOW16M, NOFD, 0);
    if (p == MAP_FAILED) { outs("phys alloc failed\n"); return 1; }

    if (mem_offset64(p, NOFD, 4096, &phys, &contig) || phys <= 0) { outs("mem_offset failed\n"); return 1; }
    kv("p", (u64)(unsigned long)p);
    kv("phys", (u64)phys);
    if (phys >= 0x80000000LL) { outs("phys above user/kernel split\n"); return 5; }

    id = mmap64((void *)(unsigned long)phys, 4096, PROT_READ | PROT_WRITE | PROT_EXEC,
                MAP_PHYS | MAP_SHARED | MAP_FIXED, NOFD, (long long)phys);
    if (id == MAP_FAILED) {
        id = mmap64((void *)(unsigned long)phys, 4096, PROT_READ | PROT_WRITE,
                    MAP_PHYS | MAP_SHARED | MAP_FIXED, NOFD, (long long)phys);
        if (id != MAP_FAILED) mprotect(id, 4096, PROT_READ | PROT_EXEC);
    }
    if (id == MAP_FAILED) { outs("identity map failed\n"); return 1; }
    kv("id", (u64)(unsigned long)id);
    if ((u64)(unsigned long)id != (u64)phys) { outs("NOT IDENTITY\n"); return 5; }

    for (i = 0; i < (int)(sizeof(tramp_code) / sizeof(tramp_code[0])); i++)
        ((volatile u32 *)id)[i] = tramp_code[i];
    msync(id, 4096, MS_INVALIDATE_ICACHE);

    if (r32(SLOT_VA, &slot) || r32(CELL_VA, &cell)) return 1;
    outs("slot105   = 0x"); out_u32x(slot, 8); outs(" (expect 0x"); out_u32x(SLOT_EXPECT, 8); outs(")\n");
    outs("cell      = 0x"); out_u32x(cell, 8); nl();
    if (slot != SLOT_EXPECT) { outs("slot mismatch\n"); return 3; }

    g_tramp = (u32)(unsigned long)id;
    pip = (u32)(unsigned long)&payload;
    outs("payload   = 0x"); out_u32x(pip, 8); nl();
    if (pip & 1u) { outs("payload is Thumb\n"); return 3; }
    if (dry) { outs("dry run: trampoline written, no ring0\n"); return 0; }

    if (w32(SLOT_VA, pip)) return 1;
    outs("entering ring0: payload -> identity trampoline (MMU off/on) ...\n");
    trigger_ring0();

    if (r32(CELL_VA, &cell)) rc = 1;
    outs("returned: cell = 0x"); out_u32x(cell, 8); nl();
    if (w32(SLOT_VA, SLOT_EXPECT)) rc = 1;
    if (r32(SLOT_VA, &slot)) rc = 1;
    outs("restored: slot105 = 0x"); out_u32x(slot, 8); nl();

    if (cell == MAGIC_DONE) { outs("PHASE3 OK: MMU off/on from identity page, returned\n"); }
    else { outs("PHASE3 FAILED\n"); rc = 4; }

    close(kfd);
    return rc;
}
