/*
 * handoff_min - Phase 4: load zImage/ramdisk/DTB at fixed high physical
 * addresses and hand off from ring0 (no return).
 *
 * Layout (fixed):
 *   zImage   0x68000000  (patched ZRELADDR = 0x70000000)
 *   kernel   0x70000000  (zImage decompressor destination)
 *   ramdisk  0x72000000  (size 0x000d466e)
 *   DTB      0x72400000
 *
 * Files (device): /accounts/devuser/zImage, ramdisk.gz, handoff.dtb
 *
 * Usage: handoff [--dry]     dry = copy images + build trampoline, no jump
 *                            otherwise arms call #105 and jumps
 */
typedef unsigned int   u32;
typedef unsigned long long u64;

extern int  open(const char *path, int flags, ...);
extern int  close(int fd);
extern int  read(int fd, void *buf, unsigned int n);
extern int  write(int fd, const void *buf, unsigned int n);
extern void exit(int code);
extern int  errno;

extern int  procmgr_ability(int pid, unsigned flags, ...);
extern void *mmap64(void *addr, unsigned int len, int prot, int flags, int fd, long long off);
extern void *mmap_device_memory(void *addr, unsigned int len, int prot, int flags, u64 phys);
extern int  mem_offset64(const void *addr, int fd, unsigned int len, long long *off, unsigned int *contig);
extern int  mprotect(void *addr, unsigned int len, int prot);
extern int  msync(void *addr, unsigned int len, int flags);
extern int  munmap(void *addr, unsigned int len);
extern int  pread64(int fd, void *buf, unsigned int n, long long off);
extern int  pwrite64(int fd, const void *buf, unsigned int n, long long off);

#define O_RDONLY     0
#define O_RDWR       2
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

#define ZIMAGE_PHYS  0x68000000u
#define ZIMAGE_SIZE  0x00600000u
#define RANDISK_PHYS 0x72000000u
#define RANDISK_SIZE 0x00100000u
#define DTB_PHYS     0x72400000u
#define DTB_SIZE     0x00040000u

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

static int load_file(const char *path, void *dst, unsigned int max, unsigned int *out_len)
{
    int fd = open(path, O_RDONLY);
    unsigned int total = 0;
    if (fd < 0) { outs("open failed: "); outs(path); nl(); return -1; }
    while (total < max) {
        int n = read(fd, (char *)dst + total, max - total);
        if (n <= 0) break;
        total += (unsigned int)n;
    }
    close(fd);
    *out_len = total;
    return total ? 0 : -1;
}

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

/* assembled from hand-tramp.s: cpsid if, cache clean/invalidate, MMU off,
 * r0=0, r1=0, r2=DTB, r6=zImage, mov pc,r6. Literals at +0x40/+0x44. */
static const u32 tramp_code[] = {
    0xf10c00c0u, 0xe3a00000u, 0xee070f9au, 0xee070f15u, 0xee070f16u,
    0xee114f10u, 0xe3c45001u, 0xe3c55004u, 0xe3c55a01u, 0xee015f10u,
    0xf57ff06fu, 0xe3a00000u, 0xe3a01000u, 0xe59f2008u, 0xe59f6008u,
    0xe1a0f006u, 0xe1a00000u, DTB_PHYS,     ZIMAGE_PHYS
};

int main(int argc, char **argv)
{
    int dry = 0, i, rc;
    void *z, *r, *dt, *id;
    unsigned int zlen = 0, rlen = 0, dtlen = 0;
    long long iphys = -1;
    unsigned int contig = 0;
    u32 slot = 0, pip;

    for (i = 1; i < argc; i++) if (streq(argv[i], "--dry")) dry = 1;

    kfd = open("/proc/1/as", O_RDWR);
    if (kfd < 0) { outs("open /proc/1/as failed\n"); return 1; }

    rc = procmgr_ability(0, PROCMGR_ADN_ROOT | PROCMGR_AOP_ALLOW |
                         PROCMGR_AOP_SUBRANGE | PROCMGR_AOP_INHERIT_YES,
                         PROCMGR_AID_MEM_PHYS, 0ULL, ~0ULL, PROCMGR_AID_EOL);
    outs("procmgr_ability rc="); out_u32x((u32)rc, 0); nl();

    z = mmap_device_memory(0, ZIMAGE_SIZE, PROT_READ | PROT_WRITE, MAP_PHYS | MAP_SHARED, ZIMAGE_PHYS);
    r = mmap_device_memory(0, RANDISK_SIZE, PROT_READ | PROT_WRITE, MAP_PHYS | MAP_SHARED, RANDISK_PHYS);
    dt = mmap_device_memory(0, DTB_SIZE, PROT_READ | PROT_WRITE, MAP_PHYS | MAP_SHARED, DTB_PHYS);
    if (z == MAP_FAILED || r == MAP_FAILED || dt == MAP_FAILED) {
        outs("phys map failed z/r/dt errno="); out_u32x((u32)errno, 0); nl(); return 1;
    }
    kv("zImage va", (u64)(unsigned long)z);
    kv("ramdisk va", (u64)(unsigned long)r);
    kv("dtb va", (u64)(unsigned long)dt);
    kv("zImage phys", ZIMAGE_PHYS);
    kv("ramdisk phys", RANDISK_PHYS);
    kv("dtb phys", DTB_PHYS);

    if (load_file("/accounts/devuser/zImage", z, ZIMAGE_SIZE, &zlen) ||
        load_file("/accounts/devuser/ramdisk.gz", r, RANDISK_SIZE, &rlen) ||
        load_file("/accounts/devuser/handoff.dtb", dt, DTB_SIZE, &dtlen)) {
        outs("image load failed\n"); return 1;
    }
    outs("loaded zImage="); out_u32x(zlen, 0); outs(" ramdisk="); out_u32x(rlen, 0);
    outs(" dtb="); out_u32x(dtlen, 0); nl();

    /* make sure the image bytes are in RAM before the caches are turned off */
    msync(z, ZIMAGE_SIZE, 0);
    msync(r, RANDISK_SIZE, 0);
    msync(dt, DTB_SIZE, 0);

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
    for (i = 0; i < (int)(sizeof(tramp_code) / sizeof(tramp_code[0])); i++)
        ((volatile u32 *)id)[i] = tramp_code[i];
    msync(id, 4096, MS_INVALIDATE_ICACHE);

    if (pread64(kfd, &slot, 4, (long long)SLOT_VA) != 4) { outs("slot read failed\n"); return 1; }
    outs("slot105 = 0x"); out_u32x(slot, 8); outs(" (expect 0x"); out_u32x(SLOT_EXPECT, 8); outs(")\n");
    if (slot != SLOT_EXPECT) { outs("slot mismatch\n"); return 3; }
    pip = (u32)(unsigned long)&payload;
    g_tramp = (u32)(unsigned long)id;
    outs("payload = 0x"); out_u32x(pip, 8); nl();

    if (dry) { outs("dry run: images + trampoline ready, not jumping\n"); return 0; }

    if (pwrite64(kfd, &pip, 4, (long long)SLOT_VA) != 4) { outs("slot write failed\n"); return 1; }
    outs("jumping: ring0 -> trampoline -> zImage (no return)\n");
    trigger_ring0();
    outs("unexpected return\n");
    return 1;
}
