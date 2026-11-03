/* a11dispd.c - privileged QNX screen window for the Android 11 frame.
 *
 * Runs as root via /base/bin/__root.  A window created from a normal
 * application context stays invisible (SCREEN_PROPERTY_VISIBLE=0) because the
 * BB10 window manager keeps the SSH/dev session in the background.  A
 * window-manager context window is composited above the stock UI.
 *
 * The daemon listens on 127.0.0.1:4470 and accepts frames:
 *   struct { uint32_t magic; uint32_t w; uint32_t h; uint32_t len; }
 *   magic = 0x41313144 ("A11D")
 *   followed by w*h ARGB8888 pixels.
 */
#include <screen/screen.h>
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

#define A11D_W 1280
#define A11D_H 720
#define A11D_PORT 4470
#define A11D_MAGIC 0x41313144u

static screen_context_t g_ctx;
static screen_window_t g_win;

static void fill_argb(screen_buffer_t buf, const int *pixels, int w, int h)
{
    char *ptr = NULL;
    int stride = 0;
    int x, y;
    if (screen_get_buffer_property_pv(buf, SCREEN_PROPERTY_POINTER,
                                      (void **)&ptr) != 0 || !ptr)
        return;
    if (screen_get_buffer_property_iv(buf, SCREEN_PROPERTY_STRIDE,
                                      &stride) != 0 || stride <= 0)
        return;
    for (y = 0; y < h; y++) {
        uint32_t *dst = (uint32_t *)(ptr + (size_t)y * (size_t)stride);
        const int *src = pixels + (size_t)y * (size_t)w;
        for (x = 0; x < w; x++) {
            uint32_t v = (uint32_t)src[x];
            dst[x] = (v & 0xFF00FF00u) |
                     ((v & 0x00FF0000u) >> 16) |
                     ((v & 0x000000FFu) << 16);
        }
    }
}

static int post_current(const int *pixels, int w, int h)
{
    screen_buffer_t buf = NULL;
    int rect[4];
    int rc;
    if (!g_win)
        return -1;
    if (screen_get_window_property_pv(g_win, SCREEN_PROPERTY_RENDER_BUFFERS,
                                      (void **)&buf) != 0 || !buf)
        return -2;
    fill_argb(buf, pixels, w, h);
    rect[0] = 0;
    rect[1] = 0;
    rect[2] = w;
    rect[3] = h;
    rc = screen_post_window(g_win, buf, 1, rect, 0);
    {
        int vis = -1;
        screen_get_window_property_iv(g_win, SCREEN_PROPERTY_VISIBLE, &vis);
        printf("posted %dx%d rc=%d vis=%d\n", w, h, rc, vis);
        fflush(stdout);
    }
    return rc;
}

static int read_all(int fd, void *buf, size_t len)
{
    char *p = (char *)buf;
    while (len > 0) {
        ssize_t n = read(fd, p, len);
        if (n <= 0)
            return -1;
        p += n;
        len -= (size_t)n;
    }
    return 0;
}

int main(void)
{
    int rc, size[2] = {A11D_W, A11D_H};
    int fmt = SCREEN_FORMAT_RGBA8888;
    int usage = SCREEN_USAGE_WRITE | SCREEN_USAGE_READ;
    int vis = 1, z = 1000;
    int lfd, one = 1;
    struct sockaddr_in addr;
    int *pixels;
    int i;

    pixels = (int *)malloc((size_t)A11D_W * A11D_H * sizeof(int));
    if (!pixels)
        return 1;
    for (i = 0; i < A11D_W * A11D_H; i++)
        pixels[i] = (int)0xFF204060u; /* dark blue */

    rc = screen_create_context(&g_ctx, SCREEN_WINDOW_MANAGER_CONTEXT);
    printf("wm context rc=%d\n", rc);
    if (rc != 0) {
        rc = screen_create_context(&g_ctx, SCREEN_APPLICATION_CONTEXT);
        printf("app context rc=%d\n", rc);
        if (rc != 0)
            return 2;
    }
    rc = screen_create_window(&g_win, g_ctx);
    printf("window rc=%d\n", rc);
    if (rc != 0)
        return 3;
    screen_set_window_property_iv(g_win, SCREEN_PROPERTY_SIZE, size);
    screen_set_window_property_iv(g_win, SCREEN_PROPERTY_FORMAT, &fmt);
    screen_set_window_property_iv(g_win, SCREEN_PROPERTY_USAGE, &usage);
    rc = screen_create_window_buffers(g_win, 2);
    printf("buffers rc=%d\n", rc);
    if (rc != 0)
        return 4;
    printf("set visible rc=%d\n",
           screen_set_window_property_iv(g_win, SCREEN_PROPERTY_VISIBLE, &vis));
    printf("set zorder rc=%d\n",
           screen_set_window_property_iv(g_win, SCREEN_PROPERTY_ZORDER, &z));
    post_current(pixels, A11D_W, A11D_H);
    {
        int v = -1, f = -1, p[2] = {-1, -1}, s[2] = {-1, -1}, zz = -1;
        screen_get_window_property_iv(g_win, SCREEN_PROPERTY_VISIBLE, &v);
        screen_get_window_property_iv(g_win, 84, &f);
        screen_get_window_property_iv(g_win, SCREEN_PROPERTY_POSITION, p);
        screen_get_window_property_iv(g_win, SCREEN_PROPERTY_SIZE, s);
        screen_get_window_property_iv(g_win, SCREEN_PROPERTY_ZORDER, &zz);
        printf("win vis=%d focus=%d pos=%d,%d size=%d,%d z=%d\n",
               v, f, p[0], p[1], s[0], s[1], zz);
        fflush(stdout);
    }

    lfd = socket(AF_INET, SOCK_STREAM, 0);
    if (lfd < 0) {
        perror("socket");
        return 5;
    }
    setsockopt(lfd, SOL_SOCKET, SO_REUSEADDR, &one, sizeof(one));
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_port = htons(A11D_PORT);
    addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    if (bind(lfd, (struct sockaddr *)&addr, sizeof(addr)) != 0) {
        perror("bind");
        return 6;
    }
    listen(lfd, 4);
    printf("listening on 127.0.0.1:%d\n", A11D_PORT);
    fflush(stdout);

    for (;;) {
        int fd = accept(lfd, NULL, NULL);
        uint32_t hdr[4];
        if (fd < 0) {
            if (errno == EINTR)
                continue;
            perror("accept");
            return 7;
        }
        printf("client connected fd=%d\n", fd);
        fflush(stdout);
        while (read_all(fd, hdr, sizeof(hdr)) == 0) {
            uint32_t w = hdr[1], h = hdr[2], len = hdr[3];
            if (hdr[0] != A11D_MAGIC || w == 0 || h == 0 ||
                w > A11D_W || h > A11D_H ||
                len != w * h * 4) {
                printf("bad header magic=%08x w=%u h=%u len=%u\n",
                       hdr[0], w, h, len);
                fflush(stdout);
                break;
            }
            printf("frame header %ux%u len=%u\n", w, h, len);
            fflush(stdout);
            if (read_all(fd, pixels, len) != 0) {
                printf("short frame\n");
                fflush(stdout);
                break;
            }
            post_current(pixels, (int)w, (int)h);
        }
        close(fd);
        printf("client disconnected\n");
        fflush(stdout);
    }
}
