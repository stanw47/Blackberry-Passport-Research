/*
 * handoff2_min - allocator-based Linux handoff.
 *
 * All physical regions come from the QNX allocator (MAP_PHYS|MAP_ANON), so we
 * never touch a reserved/fixed address. Runtime patches:
 *   - zImage word at 0x82c (ZRELADDR) -> aligned kernel destination phys
 *   - DTB /chosen/linux,initrd-start/end -> ramdisk phys / end
 *   - trampoline literals -> DTB phys, zImage phys
 *
 * The trampoline is the MMU-off-only variant proven by loop_min.
 *
 * Usage: handoff2 [--dry]
 */
typedef unsigned int u32;
typedef unsigned long long u64;
typedef unsigned char u8;

extern int  open(const char *path, int flags, ...);
extern int  close(int fd);
extern int  read(int fd, void *buf, unsigned int n);
extern int  write(int fd, const void *buf, unsigned int n);
extern void exit(int code);
extern int  errno;
extern int  procmgr_ability(int pid, unsigned flags, ...);
extern void *mmap64(void *addr, unsigned int len, int prot, int flags, int fd, long long off);
extern int  mem_offset64(const void *addr, int fd, unsigned int len, long long *off, unsigned int *contig);
extern int  msync(void *addr, unsigned int len, int flags);
extern int  pread64(int fd, void *buf, unsigned int n, long long off);
extern int  pwrite64(int fd, const void *buf, unsigned int n, long long off);

#define O_RDONLY 0
#define O_RDWR   2
#define PROCMGR_AID_MEM_PHYS    16u
#define PROCMGR_AOP_ALLOW       0x00020000u
#define PROCMGR_AOP_SUBRANGE    0x00040000u
#define PROCMGR_AOP_INHERIT_YES 0x00400000u
#define PROCMGR_ADN_ROOT        0x10000000u
#define PROCMGR_AID_EOL         0xffffu
#define MAP_SHARED   0x00000001
#define MAP_FIXED    0x00000010
#define MAP_BELOW    0x00002000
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

#define ZIMAGE_SIZE  0x00800000u
#define KERN_SIZE    0x02200000u   /* 32 MB + 2 MB alignment slack */
#define RANDISK_SIZE 0x00100000u
#define DTB_SIZE     0x00040000u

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

static u32 be32(const u8 *p) { return ((u32)p[0] << 24) | ((u32)p[1] << 16) | ((u32)p[2] << 8) | p[3]; }
static void wbe32(u8 *p, u32 v) { p[0] = (u8)(v >> 24); p[1] = (u8)(v >> 16); p[2] = (u8)(v >> 8); p[3] = (u8)v; }
static u32 le32(const u8 *p) { return (u32)p[0] | ((u32)p[1] << 8) | ((u32)p[2] << 16) | ((u32)p[3] << 24); }
static void wle32(u8 *p, u32 v) { p[0] = (u8)v; p[1] = (u8)(v >> 8); p[2] = (u8)(v >> 16); p[3] = (u8)(v >> 24); }

/* Patch /chosen/linux,initrd-start/end in a DTB that already has the props. */
static int fdt_patch_initrd(u8 *dtb, u32 start, u32 end)
{
    u32 off_struct, off_strings, size_struct, i, stop;
    int depth = 0, chosen_depth = -1;
    if (be32(dtb) != 0xd00dfeedu) return -1;
    off_struct  = be32(dtb + 8);
    off_strings = be32(dtb + 12);
    size_struct = be32(dtb + 36);
    i = off_struct; stop = off_struct + size_struct;
    while (i + 4 <= stop) {
        u32 tok = be32(dtb + i); i += 4;
        if (tok == 1) { /* BEGIN_NODE */
            u32 j = i;
            while (j < stop && dtb[j]) j++;
            if (j - i == 6 && dtb[i] == 'c' && dtb[i+1] == 'h' && dtb[i+2] == 'o' &&
                dtb[i+3] == 's' && dtb[i+4] == 'e' && dtb[i+5] == 'n')
                chosen_depth = depth + 1;
            depth++;
            i = (j + 4) & ~3u;
        } else if (tok == 2) { /* END_NODE */
            if (depth == chosen_depth) chosen_depth = -1;
            depth--;
        } else if (tok == 3) { /* PROP */
            u32 len = be32(dtb + i), noff = be32(dtb + i + 4);
            u8 *val = dtb + i + 8;
            const char *nm = (const char *)(dtb + off_strings + noff);
            if (depth == chosen_depth) {
                if (streq(nm, "linux,initrd-start") && len >= 4) wbe32(val, start);
                else if (streq(nm, "linux,initrd-end") && len >= 4) wbe32(val, end);
            }
            i = (i + 8 + len + 3) & ~3u;
        } else if (tok == 4) {
            /* NOP */
        } else if (tok == 9) {
            break;
        } else {
            return -1;
        }
    }
    return 0;
}

static int load_file(const char *path, void *dst, unsigned int max, unsigned int *out)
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
    *out = total;
    return total ? 0 : -1;
}

/* Allocate physically contiguous memory below 2 GB, optionally aligned. */
static int alloc_phys(unsigned int size, unsigned int align, void **va_out, u32 *pa_out)
{
    void *va;
    long long pa = -1;
    unsigned int contig = 0;
    u32 aligned;
    va = mmap64((void *)0x80000000u, size + align,
                PROT_READ | PROT_WRITE,
                MAP_PHYS | MAP_ANON | MAP_SHARED | MAP_BELOW, NOFD, 0);
    if (va == MAP_FAILED) {
        va = mmap64(0, size + align, PROT_READ | PROT_WRITE,
                    MAP_PHYS | MAP_ANON | MAP_SHARED, NOFD, 0);
    }
    if (va == MAP_FAILED) return -1;
    if (mem_offset64(va, NOFD, size + align, &pa, &contig) || pa <= 0) return -1;
    if (contig < size + align) { outs("contig too small\n"); return -1; }
    aligned = ((u32)pa + align - 1) & ~(align - 1);
    if (aligned + size > (u32)pa + contig) return -1;
    *va_out = (char *)va + (aligned - (u32)pa);
    *pa_out = aligned;
    return 0;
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

/* ARM boot state: clean/invalidate caches, MMU off, C/I off.
 * Literals at +0x44 (r2/DTB) and +0x48 (r6/zImage). */
static u32 tramp_code[] = {
    0xf10c00c0u, 0xe3a00000u, 0xee070f9au, 0xee070f15u, 0xee070f16u,
    0xee114f10u, 0xe3c45001u, 0xe3c55004u, 0xe3c55a01u, 0xee015f10u,
    0xf57ff06fu, 0xe3a00000u, 0xe3a01000u, 0xe59f2008u, 0xe59f6008u,
    0xe1a0f006u, 0xe1a00000u, 0x00000000u, 0x00000000u
};

int main(int argc, char **argv)
{
    int dry = 0, i, rc;
    void *zva, *kva, *rva, *dva, *id;
    u32 zpa = 0, kpa = 0, rpa = 0, dpa = 0;
    unsigned int zlen = 0, rlen = 0, dlen = 0;
    long long ipa = -1;
    unsigned int contig = 0;
    u32 slot = 0, pip;

    for (i = 1; i < argc; i++) if (streq(argv[i], "--dry")) dry = 1;

    kfd = open("/proc/1/as", O_RDWR);
    if (kfd < 0) { outs("open /proc/1/as failed\n"); return 1; }

    rc = procmgr_ability(0, PROCMGR_ADN_ROOT | PROCMGR_AOP_ALLOW |
                         PROCMGR_AOP_SUBRANGE | PROCMGR_AOP_INHERIT_YES,
                         PROCMGR_AID_MEM_PHYS, 0ULL, ~0ULL, PROCMGR_AID_EOL);
    outs("procmgr_ability rc="); out_u32x((u32)rc, 0); nl();

    if (alloc_phys(ZIMAGE_SIZE, 0x1000, &zva, &zpa)) { outs("zImage alloc failed\n"); return 1; }
    if (alloc_phys(KERN_SIZE, 0x200000, &kva, &kpa))   { outs("kernel alloc failed\n"); return 1; }
    if (alloc_phys(RANDISK_SIZE, 0x1000, &rva, &rpa))  { outs("ramdisk alloc failed\n"); return 1; }
    if (alloc_phys(DTB_SIZE, 0x1000, &dva, &dpa))      { outs("dtb alloc failed\n"); return 1; }

    kv("zImage phys", zpa);
    kv("kernel phys", kpa);
    kv("ramdisk phys", rpa);
    kv("dtb phys", dpa);

    if (load_file("/accounts/devuser/zImage", zva, ZIMAGE_SIZE, &zlen) ||
        load_file("/accounts/devuser/ramdisk.gz", rva, RANDISK_SIZE, &rlen) ||
        load_file("/accounts/devuser/handoff.dtb", dva, DTB_SIZE, &dlen)) {
        outs("image load failed\n"); return 1;
    }
    outs("loaded zImage="); out_u32x(zlen, 0); outs(" ramdisk="); out_u32x(rlen, 0);
    outs(" dtb="); out_u32x(dlen, 0); nl();

    /* runtime patches */
    wle32((u8 *)zva + 0x82c, kpa);                  /* ZRELADDR */
    if (fdt_patch_initrd((u8 *)dva, rpa, rpa + rlen)) {
        outs("dtb initrd patch failed\n"); return 1;
    }
    outs("patched ZRELADDR="); out_u32x(kpa, 8);
    outs(" initrd="); out_u32x(rpa, 8); outs(".."); out_u32x(rpa + rlen, 8); nl();

    msync(zva, ZIMAGE_SIZE, 0);
    msync(kva, KERN_SIZE, 0);
    msync(rva, RANDISK_SIZE, 0);
    msync(dva, DTB_SIZE, 0);

    /* identity trampoline page */
    id = mmap64(0, 4096, PROT_READ | PROT_WRITE | PROT_EXEC,
                MAP_PHYS | MAP_ANON | MAP_SHARED | MAP_BELOW16M, NOFD, 0);
    if (id == MAP_FAILED) { outs("tramp alloc failed\n"); return 1; }
    if (mem_offset64(id, NOFD, 4096, &ipa, &contig) || ipa <= 0 || ipa >= 0x80000000LL) {
        outs("tramp mem_offset failed\n"); return 1;
    }
    {
        void *id2 = mmap64((void *)(unsigned long)ipa, 4096,
                           PROT_READ | PROT_WRITE | PROT_EXEC,
                           MAP_PHYS | MAP_SHARED | MAP_FIXED, NOFD, ipa);
        if (id2 == MAP_FAILED || (u64)(unsigned long)id2 != (u64)ipa) {
            outs("tramp identity map failed\n"); return 1;
        }
        id = id2;
    }
    kv("tramp id/phys", (u64)(unsigned long)id);
    tramp_code[17] = dpa;
    tramp_code[18] = zpa;
    for (i = 0; i < (int)(sizeof(tramp_code) / sizeof(tramp_code[0])); i++)
        ((volatile u32 *)id)[i] = tramp_code[i];
    msync(id, 4096, MS_INVALIDATE_ICACHE);

    if (pread64(kfd, &slot, 4, (long long)SLOT_VA) != 4) { outs("slot read failed\n"); return 1; }
    outs("slot105 = 0x"); out_u32x(slot, 8); outs(" (expect 0x"); out_u32x(SLOT_EXPECT, 8); outs(")\n");
    if (slot != SLOT_EXPECT) { outs("slot mismatch\n"); return 3; }
    pip = (u32)(unsigned long)&payload;
    g_tramp = (u32)(unsigned long)id;
    outs("payload = 0x"); out_u32x(pip, 8); nl();

    if (dry) { outs("dry run: allocator layout + patches ready\n"); return 0; }

    if (pwrite64(kfd, &pip, 4, (long long)SLOT_VA) != 4) { outs("slot write failed\n"); return 1; }
    outs("jumping: ring0 -> trampoline -> zImage (no return)\n");
    trigger_ring0();
    outs("unexpected return\n");
    return 1;
}

