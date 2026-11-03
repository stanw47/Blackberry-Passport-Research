/* a11shell.c - minimal BB10 runtime shell prototype for Android 11.
 *
 * Installed as sys.android.shell/native/navigatorshell.  It receives the same
 * ANDROID_URI handoff as the stock 4.3 shell, creates a BB10 screen window,
 * and (for this first test) paints a solid diagnostic color so we can verify
 * that the navigator manages the shell window.  The next iteration replaces
 * the solid fill with A11 frames and input forwarding.
 */
#include <arpa/inet.h>
#include <errno.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <fcntl.h>
#include <screen/screen.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define LOG_PATH "/dev/shmem/a11_shell.log"
#define W 1440
#define H 1440

static int g_log = -1;

static void logmsg(const char *fmt, ...)
{
    char buf[1024];
    va_list ap;
    int n;
    if (g_log < 0)
        return;
    va_start(ap, fmt);
    n = vsnprintf(buf, sizeof(buf), fmt, ap);
    va_end(ap);
    if (n > 0) {
        if (n > (int)sizeof(buf))
            n = (int)sizeof(buf);
        (void)write(g_log, buf, (size_t)n);
    }
}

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

static int frame_connect(void)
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

static void draw_frame(screen_window_t win, const uint32_t *src, int sw, int sh)
{
    screen_buffer_t buf = 0;
    void *ptr = 0;
    int stride = 0;
    int rect[4] = {0, 0, W, H};
    int dstW, dstH, offX, offY, x, y;
    if (!win || !src || sw <= 0 || sh <= 0)
        return;
    if (screen_get_window_property_pv(win, SCREEN_PROPERTY_RENDER_BUFFERS,
                                      (void **)&buf) != 0 || !buf)
        return;
    if (screen_get_buffer_property_pv(buf, SCREEN_PROPERTY_POINTER,
                                      &ptr) != 0 || !ptr)
        return;
    if (screen_get_buffer_property_iv(buf, SCREEN_PROPERTY_STRIDE,
                                      &stride) != 0 || stride <= 0)
        return;
    dstW = W;
    dstH = sh * W / sw;
    if (dstH > H) {
        dstH = H;
        dstW = sw * H / sh;
    }
    offX = (W - dstW) / 2;
    offY = (H - dstH) / 2;
    for (y = 0; y < H; y++) {
        uint32_t *dst = (uint32_t *)((char *)ptr + (size_t)y * stride);
        if (y < offY || y >= offY + dstH) {
            for (x = 0; x < W; x++)
                dst[x] = 0xFF000000u;
            continue;
        }
        {
            int sy = (y - offY) * sh / dstH;
            for (x = 0; x < W; x++) {
                if (x < offX || x >= offX + dstW) {
                    dst[x] = 0xFF000000u;
                } else {
                    int sx = (x - offX) * sw / dstW;
                    uint32_t v = src[(size_t)sy * sw + sx];
                    dst[x] = (v & 0xFF00FF00u) |
                             ((v & 0x00FF0000u) >> 16) |
                             ((v & 0x000000FFu) << 16);
                }
            }
        }
    }
    screen_post_window(win, buf, 1, rect, 0);
}

int main(int argc, char **argv)
{
    screen_context_t ctx = 0;
    screen_window_t win = 0;
    screen_buffer_t buf = 0;
    int size[2] = {W, H};
    int fmt = SCREEN_FORMAT_RGBA8888;
    int usage = SCREEN_USAGE_WRITE | SCREEN_USAGE_READ;
    int vis = 1;
    int z = 1000;
    int rect[4] = {0, 0, W, H};
    int i, rc;
    char group[256];
    const char *uri = getenv("ANDROID_URI");
    const char *dname = "";
    char appid[192];

    appid[0] = 0;
    if (uri) {
        /* The dname is the BB10 application id; use it for the group name. */
        const char *p = strstr(uri, "dname%3D");
        if (!p)
            p = strstr(uri, "dname=");
        if (p) {
            p += (p[5] == '%') ? 8 : 6;
            i = 0;
            while (*p && *p != '%' && *p != '&' && i < (int)sizeof(appid) - 1)
                appid[i++] = *p++;
            appid[i] = 0;
            dname = appid;
        }
    }
    g_log = open(LOG_PATH, O_WRONLY | O_CREAT | O_APPEND, 0666);
    logmsg("=== a11shell pid=%d uid=%d gid=%d ===\n",
           (int)getpid(), (int)getuid(), (int)getgid());
    logmsg("cwd=");
    {
        char cwd[512];
        logmsg("%s\n", getcwd(cwd, sizeof(cwd)) ? cwd : "(null)");
    }
    for (i = 0; i < argc; i++)
        logmsg("argv[%d]=%s\n", i, argv[i] ? argv[i] : "(null)");
    logmsg("ANDROID_URI=%s\n", uri ? uri : "(null)");
    logmsg("dname=%s\n", dname[0] ? dname : "(none)");

    snprintf(group, sizeof(group), "%d%s", (int)getpid(), dname);
    logmsg("group=%s\n", group);

    errno = 0;
    rc = screen_create_context(&ctx, SCREEN_APPLICATION_CONTEXT);
    logmsg("ctx rc=%d errno=%d\n", rc, errno);
    if (rc != 0)
        return 2;
    rc = screen_create_window(&win, ctx);
    logmsg("window rc=%d errno=%d\n", rc, errno);
    if (rc != 0)
        return 3;
    errno = 0;
    rc = screen_create_window_group(win, group);
    logmsg("group rc=%d errno=%d\n", rc, errno);
    errno = 0;
    rc = screen_set_window_property_iv(win, SCREEN_PROPERTY_SIZE, size);
    logmsg("size rc=%d errno=%d\n", rc, errno);
    errno = 0;
    rc = screen_set_window_property_iv(win, SCREEN_PROPERTY_FORMAT, &fmt);
    logmsg("format rc=%d errno=%d\n", rc, errno);
    errno = 0;
    rc = screen_set_window_property_iv(win, SCREEN_PROPERTY_USAGE, &usage);
    logmsg("usage rc=%d errno=%d\n", rc, errno);
    errno = 0;
    rc = screen_create_window_buffers(win, 2);
    logmsg("buffers rc=%d errno=%d\n", rc, errno);
    errno = 0;
    rc = screen_set_window_property_iv(win, SCREEN_PROPERTY_VISIBLE, &vis);
    logmsg("visible rc=%d errno=%d\n", rc, errno);
    errno = 0;
    rc = screen_set_window_property_iv(win, SCREEN_PROPERTY_ZORDER, &z);
    logmsg("zorder rc=%d errno=%d\n", rc, errno);

    errno = 0;
    rc = screen_get_window_property_pv(win, SCREEN_PROPERTY_RENDER_BUFFERS,
                                       (void **)&buf);
    logmsg("render buffers rc=%d errno=%d buf=%p\n", rc, errno, buf);
    if (rc == 0 && buf) {
        void *ptr = 0;
        int stride = 0;
        errno = 0;
        rc = screen_get_buffer_property_pv(buf, SCREEN_PROPERTY_POINTER,
                                           &ptr);
        logmsg("pointer rc=%d errno=%d ptr=%p\n", rc, errno, ptr);
        errno = 0;
        rc = screen_get_buffer_property_iv(buf, SCREEN_PROPERTY_STRIDE,
                                           &stride);
        logmsg("stride rc=%d errno=%d stride=%d\n", rc, errno, stride);
        if (ptr && stride > 0) {
            int x, y;
            for (y = 0; y < H; y++) {
                uint32_t *dst = (uint32_t *)((char *)ptr + (size_t)y * stride);
                for (x = 0; x < W; x++)
                    dst[x] = 0xFF20C060u; /* green-blue diagnostic fill */
            }
            errno = 0;
            rc = screen_post_window(win, buf, 1, rect, 0);
            logmsg("post rc=%d errno=%d\n", rc, errno);
        }
    }

    /* Stay alive and display frames from the headless A11 daemon. */
    {
        uint32_t *src = (uint32_t *)malloc((size_t)1280 * 720 * 4);
        int fd = -1;
        int frames = 0;
        if (!src)
            return 4;
        logmsg("frame loop start\n");
        for (;;) {
            uint32_t hdr[4];
            uint32_t w, h, len;
            if (fd < 0) {
                fd = frame_connect();
                if (fd < 0) {
                    sleep(1);
                    continue;
                }
                logmsg("frame connected\n");
            }
            if (read_all(fd, hdr, sizeof(hdr)) != 0) {
                close(fd);
                fd = -1;
                sleep(1);
                continue;
            }
            w = hdr[1];
            h = hdr[2];
            len = hdr[3];
            if (hdr[0] != 0x41313144u || w == 0 || h == 0 ||
                w > 1280 || h > 720 || len != w * h * 4) {
                logmsg("bad frame header magic=%08x w=%u h=%u len=%u\n",
                       hdr[0], w, h, len);
                close(fd);
                fd = -1;
                sleep(1);
                continue;
            }
            if (read_all(fd, src, len) != 0) {
                close(fd);
                fd = -1;
                sleep(1);
                continue;
            }
            draw_frame(win, src, (int)w, (int)h);
            frames++;
            if (frames == 1 || (frames % 30) == 0)
                logmsg("frame %d %ux%u posted\n", frames, w, h);
        }
    }
    return 0;
}
