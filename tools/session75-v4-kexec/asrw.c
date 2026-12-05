/*
 * asrw - read/write /proc/1/as (procnto) from a QNX/BB10 root context.
 *
 *   asrw rd  <addr> [len]        hexdump len bytes at VA addr
 *   asrw wr32 <addr> <value>     write a little-endian u32
 *   asrw wr  <addr> <hexbytes>   write raw hex bytes (spaces/0x allowed)
 *
 * Addresses are the kernel virtual addresses (the /proc/1/as file offset).
 * Requires uid 0 (use: echo "<cmd>" | /base/bin/__root on BB10).
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <errno.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/types.h>

static int hexval(int c)
{
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    return -1;
}

static size_t parse_hex(int argc, char **argv, int first, unsigned char *out, size_t max)
{
    size_t n = 0;
    int hi = -1;
    for (int i = first; i < argc; i++) {
        const char *s = argv[i];
        hi = -1;
        for (; *s; s++) {
            if (*s == ' ' || *s == '\t' || *s == ',' || *s == ':')
                continue;
            if (*s == '0' && (s[1] == 'x' || s[1] == 'X')) {
                s++;
                continue;
            }
            int v = hexval((unsigned char)*s);
            if (v < 0) {
                fprintf(stderr, "bad hex digit '%c'\n", *s);
                exit(2);
            }
            if (hi < 0) {
                hi = v;
            } else {
                if (n >= max) {
                    fprintf(stderr, "too many bytes (max %zu)\n", max);
                    exit(2);
                }
                out[n++] = (unsigned char)((hi << 4) | v);
                hi = -1;
            }
        }
    }
    if (hi >= 0) {
        fprintf(stderr, "odd number of hex digits\n");
        exit(2);
    }
    return n;
}

static void hexdump(const unsigned char *b, size_t n, uint64_t base)
{
    for (size_t i = 0; i < n; i += 16) {
        printf("%08llx  ", (unsigned long long)(base + i));
        for (size_t j = 0; j < 16; j++) {
            if (i + j < n) printf("%02x ", b[i + j]);
            else printf("   ");
            if (j == 7) printf(" ");
        }
        printf(" |");
        for (size_t j = 0; j < 16 && i + j < n; j++) {
            unsigned char c = b[i + j];
            printf("%c", (c >= 0x20 && c < 0x7f) ? c : '.');
        }
        printf("|\n");
    }
}

int main(int argc, char **argv)
{
    if (argc < 3) {
        fprintf(stderr,
            "usage: %s rd <addr> [len]\n"
            "       %s wr32 <addr> <value>\n"
            "       %s wr <addr> <hexbytes>\n",
            argv[0], argv[0], argv[0]);
        return 2;
    }

    const char *mode = argv[1];
    uint64_t addr = strtoull(argv[2], NULL, 0);

    int fd = open("/proc/1/as", O_RDWR);
    if (fd < 0) {
        fprintf(stderr, "open /proc/1/as: %s (errno=%d)\n", strerror(errno), errno);
        return 1;
    }

    if (!strcmp(mode, "rd")) {
        size_t len = (argc > 3) ? (size_t)strtoul(argv[3], NULL, 0) : 64;
        if (len == 0 || len > (1u << 20)) {
            fprintf(stderr, "bad length\n");
            return 2;
        }
        unsigned char *buf = malloc(len);
        if (!buf) return 1;
        ssize_t got = pread64(fd, buf, len, (off64_t)addr);
        if (got < 0) {
            fprintf(stderr, "pread64: %s (errno=%d)\n", strerror(errno), errno);
            return 1;
        }
        hexdump(buf, (size_t)got, addr);
        free(buf);
    } else if (!strcmp(mode, "wr32")) {
        if (argc < 4) return 2;
        uint32_t v = (uint32_t)strtoull(argv[3], NULL, 0);
        unsigned char b[4];
        b[0] = (unsigned char)(v);
        b[1] = (unsigned char)(v >> 8);
        b[2] = (unsigned char)(v >> 16);
        b[3] = (unsigned char)(v >> 24);
        ssize_t put = pwrite64(fd, b, 4, (off64_t)addr);
        if (put != 4) {
            fprintf(stderr, "pwrite64: %s (errno=%d)\n", strerror(errno), errno);
            return 1;
        }
        printf("wrote %08x at %08llx\n", v, (unsigned long long)addr);
    } else if (!strcmp(mode, "wr")) {
        unsigned char buf[256];
        size_t n = parse_hex(argc, argv, 3, buf, sizeof(buf));
        if (!n) return 2;
        ssize_t put = pwrite64(fd, buf, n, (off64_t)addr);
        if (put != (ssize_t)n) {
            fprintf(stderr, "pwrite64: %s (errno=%d)\n", strerror(errno), errno);
            return 1;
        }
        printf("wrote %zu bytes at %08llx\n", n, (unsigned long long)addr);
    } else {
        fprintf(stderr, "unknown mode %s\n", mode);
        return 2;
    }

    close(fd);
    return 0;
}
