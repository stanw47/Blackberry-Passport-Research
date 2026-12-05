/*
 * asrw_min - freestanding /proc/1/as reader/writer for BB10 (session-29 toolchain
 * recipe: arm-none-eabi + stub libc + minimal _start, soft-float ABI).
 *
 *   asrw rd   <addr> [len]
 *   asrw wr32 <addr> <value>
 *   asrw wr   <addr> <hexbytes...>
 */
typedef unsigned int   u32;
typedef unsigned long long u64;

extern int  open(const char *path, int flags, ...);
extern int  close(int fd);
extern int  pread64(int fd, void *buf, unsigned int n, long long off);
extern int  pwrite64(int fd, const void *buf, unsigned int n, long long off);
extern int  write(int fd, const void *buf, unsigned int n);
extern void exit(int code);
extern int  errno;

#define O_RDWR 2

static unsigned int slen(const char *s)
{
    unsigned int n = 0;
    while (s[n]) n++;
    return n;
}

static void outs(const char *s) { write(1, s, slen(s)); }

static char *put_u32(char *p, u32 v, int min)
{
    char t[16];
    int n = 0;
    if (!v) t[n++] = '0';
    while (v) { int d = (int)(v & 15); t[n++] = (char)(d < 10 ? '0' + d : 'a' + d - 10); v >>= 4; }
    while (n < min) t[n++] = '0';
    while (n) *p++ = t[--n];
    return p;
}

static void out_u32(u32 v) { char b[16]; char *p = put_u32(b, v, 0); write(1, b, (unsigned int)(p - b)); }
static void out_u32x(u32 v, int w) { char b[16]; char *p = put_u32(b, v, w); write(1, b, (unsigned int)(p - b)); }
static void out_u64x(u64 v)
{
    out_u32x((u32)(v >> 32), 8);
    out_u32x((u32)v, 8);
}

static int hd(int c)
{
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    return -1;
}

static u64 parse_u64(const char *s)
{
    u64 v = 0;
    int base = 10;
    if (s[0] == '0' && (s[1] == 'x' || s[1] == 'X')) { base = 16; s += 2; }
    while (*s) {
        int d = (base == 16) ? hd(*s) : (*s >= '0' && *s <= '9' ? *s - '0' : -1);
        if (d < 0 || d >= base) break;
        v = v * (u64)base + (u64)d;
        s++;
    }
    return v;
}

static int streq(const char *a, const char *b)
{
    while (*a && *a == *b) { a++; b++; }
    return *a == *b;
}

static unsigned int parse_hex(int argc, char **argv, int first, unsigned char *out, unsigned int max)
{
    unsigned int n = 0;
    int hi = -1;
    int i;
    for (i = first; i < argc; i++) {
        const char *s = argv[i];
        hi = -1;
        for (; *s; s++) {
            int v;
            if (*s == ' ' || *s == '\t' || *s == ',' || *s == ':') continue;
            if (*s == '0' && (s[1] == 'x' || s[1] == 'X')) { s++; continue; }
            v = hd(*s);
            if (v < 0) return 0;
            if (hi < 0) hi = v;
            else {
                if (n >= max) return 0;
                out[n++] = (unsigned char)((hi << 4) | v);
                hi = -1;
            }
        }
    }
    return (hi < 0) ? n : 0;
}

static void die(const char *msg)
{
    outs(msg);
    outs(" errno=");
    out_u32((u32)errno);
    outs("\n");
    exit(1);
}

int main(int argc, char **argv)
{
    static unsigned char buf[4096];
    int fd;
    u64 addr;
    const char *mode;

    if (argc < 3) {
        outs("usage: asrw rd <addr> [len] | wr32 <addr> <val> | wr <addr> <hex>\n");
        return 2;
    }
    mode = argv[1];
    addr = parse_u64(argv[2]);

    fd = open("/proc/1/as", O_RDWR);
    if (fd < 0) die("open /proc/1/as failed");

    if (streq(mode, "rd")) {
        unsigned int len = (argc > 3) ? (unsigned int)parse_u64(argv[3]) : 64;
        int got, i, j;
        if (len == 0 || len > sizeof(buf)) len = sizeof(buf);
        got = pread64(fd, buf, len, (long long)addr);
        if (got < 0) die("pread64 failed");
        for (i = 0; i < got; i += 16) {
            out_u64x(addr + (u64)(unsigned int)i);
            outs("  ");
            for (j = 0; j < 16; j++) {
                if (i + j < got) { out_u32x(buf[i + j], 2); outs(" "); }
                else outs("   ");
                if (j == 7) outs(" ");
            }
            outs(" |");
            for (j = 0; j < 16 && i + j < got; j++) {
                unsigned char c = buf[i + j];
                char ch = (c >= 0x20 && c < 0x7f) ? (char)c : '.';
                write(1, &ch, 1);
            }
            outs("|\n");
        }
    } else if (streq(mode, "wr32")) {
        u32 v;
        unsigned char b[4];
        if (argc < 4) return 2;
        v = (u32)parse_u64(argv[3]);
        b[0] = (unsigned char)v; b[1] = (unsigned char)(v >> 8);
        b[2] = (unsigned char)(v >> 16); b[3] = (unsigned char)(v >> 24);
        if (pwrite64(fd, b, 4, (long long)addr) != 4) die("pwrite64 failed");
        outs("wrote "); out_u32x(v, 8); outs(" at "); out_u64x(addr); outs("\n");
    } else if (streq(mode, "wr")) {
        unsigned int n = parse_hex(argc, argv, 3, buf, sizeof(buf));
        if (!n) { outs("bad hex\n"); return 2; }
        if (pwrite64(fd, buf, n, (long long)addr) != (int)n) die("pwrite64 failed");
        outs("wrote "); out_u32(n); outs(" bytes at "); out_u64x(addr); outs("\n");
    } else {
        outs("unknown mode\n");
        return 2;
    }

    close(fd);
    return 0;
}
