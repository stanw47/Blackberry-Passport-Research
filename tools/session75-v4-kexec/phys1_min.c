/*
 * phys1_min - Phase 3a: MEM_PHYS + physical allocation + identity map + exec.
 *
 * 1. grant PROCMGR_AID_MEM_PHYS to this process (ADN_ROOT)
 * 2. allocate a physically contiguous page (MAP_PHYS|MAP_ANON)
 * 3. ask mem_offset64() for its physical address
 * 4. identity-map that physical address (VA == PA) with PROT_EXEC
 * 5. copy a tiny ARM stub ("mov r0,#42; bx lr") there and call it
 * 6. prove the two mappings alias (write through one, read through the other)
 *
 * Freestanding, session-29 recipe (soft-float ABI, stub libc, minimal _start).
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
extern void *mmap_device_memory(void *addr, unsigned int len, int prot, int flags, u64 phys);
extern int  mprotect(void *addr, unsigned int len, int prot);
extern int  mem_offset64(const void *addr, int fd, unsigned int len, long long *off, unsigned int *contig);
extern int  msync(void *addr, unsigned int len, int flags);
extern int  munmap(void *addr, unsigned int len);
extern int  munmap_device_memory(void *addr, unsigned int len);

#define PROCMGR_AID_MEM_PHYS   16u
#define PROCMGR_AOP_ALLOW      0x00020000u
#define PROCMGR_AOP_SUBRANGE   0x00040000u
#define PROCMGR_AOP_INHERIT_YES 0x00400000u
#define PROCMGR_ADN_ROOT       0x10000000u
#define PROCMGR_AID_EOL        0xffffu

#define MAP_SHARED   0x00000001
#define MAP_PHYS     0x00010000
#define MAP_ANON     0x00080000
#define MAP_FIXED    0x00000010
#define MAP_BELOW    0x00002000
#define MAP_BELOW16M 0x00040000
#define PROT_READ    0x00000100
#define PROT_WRITE   0x00000200
#define PROT_EXEC    0x00000400
#define MS_INVALIDATE_ICACHE 0x1000000
#define NOFD         (-1)
#define MAP_FAILED   ((void *)-1)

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
static void out_u32(u32 v) { out_u32x(v, 0); }
static void nl(void) { outs("\n"); }
static void kv(const char *k, u64 v) { outs(k); outs(" = 0x"); out_u64x(v); nl(); }

int main(void)
{
    int rc;
    void *p, *id;
    long long phys = -1;
    unsigned int contig = 0;
    u32 v;
    int (*fn)(void);

    rc = procmgr_ability(0,
            PROCMGR_ADN_ROOT | PROCMGR_AOP_ALLOW | PROCMGR_AOP_SUBRANGE | PROCMGR_AOP_INHERIT_YES,
            PROCMGR_AID_MEM_PHYS, 0ULL, ~0ULL, PROCMGR_AID_EOL);
    outs("procmgr_ability rc="); out_u32((u32)rc);
    outs(" errno="); out_u32((u32)errno); nl();

    p = mmap64(0, 4096, PROT_READ | PROT_WRITE | PROT_EXEC,
               MAP_PHYS | MAP_ANON | MAP_SHARED | MAP_BELOW16M, NOFD, 0);
    if (p == MAP_FAILED) {
        outs("below16M RWX failed, retry below16M RW\n");
        p = mmap64(0, 4096, PROT_READ | PROT_WRITE,
                   MAP_PHYS | MAP_ANON | MAP_SHARED | MAP_BELOW16M, NOFD, 0);
    }
    if (p == MAP_FAILED) { outs("mmap64 phys failed errno="); out_u32((u32)errno); nl(); return 1; }
    kv("p", (u64)(unsigned long)p);

    rc = mem_offset64(p, NOFD, 4096, &phys, &contig);
    outs("mem_offset64 rc="); out_u32((u32)rc);
    outs(" errno="); out_u32((u32)errno); nl();
    kv("phys", (u64)phys);
    kv("contig", (u64)contig);
    if (rc || phys <= 0) return 1;
    if (phys >= 0x80000000LL) {
        outs("phys is above the user/kernel split; cannot identity-map\n");
        return 5;
    }

    id = mmap64((void *)(unsigned long)phys, 4096, PROT_READ | PROT_WRITE | PROT_EXEC,
                MAP_PHYS | MAP_SHARED | MAP_FIXED, NOFD, (long long)phys);
    if (id == MAP_FAILED) {
        outs("identity RWX failed, retry RW\n");
        id = mmap64((void *)(unsigned long)phys, 4096, PROT_READ | PROT_WRITE,
                    MAP_PHYS | MAP_SHARED | MAP_FIXED, NOFD, (long long)phys);
        if (id != MAP_FAILED) {
            rc = mprotect(id, 4096, PROT_READ | PROT_EXEC);
            outs("mprotect(RX) rc="); out_u32((u32)rc); outs(" errno="); out_u32((u32)errno); nl();
        }
    }
    if (id == MAP_FAILED) { outs("identity map failed errno="); out_u32((u32)errno); nl(); return 1; }
    kv("id", (u64)(unsigned long)id);
    if ((u64)(unsigned long)id != (u64)phys) {
        outs("NOT IDENTITY (id != phys)\n");
        return 5;
    }

    /* mov r0,#42 ; bx lr */
    ((volatile u32 *)id)[0] = 0xe3a0002au;
    ((volatile u32 *)id)[1] = 0xe12fff1eu;
    rc = msync(id, 4096, MS_INVALIDATE_ICACHE);
    outs("msync rc="); out_u32((u32)rc); nl();

    fn = (int (*)(void))id;
    rc = fn();
    outs("call(id) = "); out_u32((u32)rc); nl();

    /* alias test: write via identity map, read via the anon mapping */
    *(volatile u32 *)((char *)id + 0x100) = 0xCAFEBABEu;
    v = *(volatile u32 *)((char *)p + 0x100);
    outs("alias read = 0x"); out_u32x(v, 8); nl();

    munmap_device_memory(id, 4096);
    munmap(p, 4096);
    return (rc == 42 && v == 0xCAFEBABEu) ? 0 : 4;
}

