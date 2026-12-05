/* a11framecap - read the latest A11 frame from a11dispd and write a PPM.
 *
 * Runs on QNX beside a11dispd.  The display client protocol on 127.0.0.1:4471
 * is: uint32 magic (0x41313144), width, height, byte length, then RGBA8888.
 * Keeping this on the device means frame verification does not depend on SSH
 * staying responsive while A11 is running.
 */
#include <arpa/inet.h>
#include <errno.h>
#include <fcntl.h>
#include <netinet/in.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

#define MAGIC 0x41313144u
#define OUT "/accounts/devuser/a11frame.ppm"

static int read_all(int fd, void *buf, size_t len)
{
    char *p = (char *)buf;
    while (len) {
        ssize_t n = read(fd, p, len);
        if (n <= 0)
            return -1;
        p += n;
        len -= (size_t)n;
    }
    return 0;
}

static int connect_server(void)
{
    struct sockaddr_in sa;
    int fd = socket(AF_INET, SOCK_STREAM, 0);
    if (fd < 0)
        return -1;
    memset(&sa, 0, sizeof(sa));
    sa.sin_family = AF_INET;
    sa.sin_port = htons(4471);
    sa.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    if (connect(fd, (struct sockaddr *)&sa, sizeof(sa)) != 0) {
        close(fd);
        return -1;
    }
    return fd;
}

int main(void)
{
    unsigned char *buf = 0;
    size_t buf_size = 0;
    for (;;) {
        uint32_t hdr[4];
        uint32_t w, h, len;
        int fd = connect_server();
        if (fd >= 0) {
            if (read_all(fd, hdr, sizeof(hdr)) == 0) {
                w = hdr[1];
                h = hdr[2];
                len = hdr[3];
                if (hdr[0] == MAGIC && w > 0 && h > 0 &&
                    len == (uint64_t)w * h * 4 && len < 32u * 1024u * 1024u) {
                    if (len > buf_size) {
                        unsigned char *nb = (unsigned char *)realloc(buf, len);
                        if (nb) {
                            buf = nb;
                            buf_size = len;
                        }
                    }
                    if (buf && read_all(fd, buf, len) == 0) {
                        char path[256];
                        snprintf(path, sizeof(path), "%s.tmp", OUT);
                        FILE *f = fopen(path, "wb");
                        if (f) {
                            uint32_t x, y;
                            fprintf(f, "P6\n%u %u\n255\n", w, h);
                            for (y = 0; y < h; y++) {
                                const unsigned char *row =
                                    buf + (size_t)y * w * 4;
                                for (x = 0; x < w; x++) {
                                    fputc(row[x * 4 + 0], f);
                                    fputc(row[x * 4 + 1], f);
                                    fputc(row[x * 4 + 2], f);
                                }
                            }
                            fclose(f);
                            rename(path, OUT);
                            close(fd);
                            return 0;
                        }
                    }
                }
            }
            close(fd);
        }
        sleep(2);
    }
    return 0;
}
