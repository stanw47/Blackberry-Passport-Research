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
#include <pthread.h>

#define LOG_PATH "/dev/shmem/a11_shell.log"
#define W 1440
#define H 1440

static int g_log = -1;
static screen_context_t g_ctx;
static volatile int g_frame_w;
static volatile int g_frame_h;
static volatile int g_off_x;
static volatile int g_off_y;
static volatile int g_dst_w;
static volatile int g_dst_h;
static volatile int g_input_fd = -1;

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

static void send_launch(const char *uri)
{
    struct sockaddr_in sa;
    char buf[2200];
    int fd, n;
    if (!uri || !uri[0])
        return;
    fd = socket(AF_INET, SOCK_STREAM, 0);
    if (fd < 0) {
        logmsg("launch socket failed errno=%d\n", errno);
        return;
    }
    memset(&sa, 0, sizeof(sa));
    sa.sin_family = AF_INET;
    sa.sin_port = htons(4461);
    sa.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    if (connect(fd, (struct sockaddr *)&sa, sizeof(sa)) != 0) {
        logmsg("launch connect failed errno=%d\n", errno);
        close(fd);
        return;
    }
    n = snprintf(buf, sizeof(buf), "LAUNCH %s\n", uri);
    if (n > 0 && write(fd, buf, (size_t)n) == n)
        logmsg("launch sent over bridge socket\n");
    else
        logmsg("launch socket write failed errno=%d\n", errno);
    close(fd);
}

static int pps_write(const char *path, const char *text)
{
    const char *p = text;
    while (p && *p) {
        const char *e = strchr(p, '\n');
        char line[2304];
        size_t len = e ? (size_t)(e - p + 1) : strlen(p);
        int fd;
        if (len >= sizeof(line))
            return -1;
        memcpy(line, p, len);
        line[len] = 0;
        fd = open(path, O_WRONLY | O_CREAT, 0666);
        if (fd < 0)
            return -1;
        if (write(fd, line, len) != (ssize_t)len) {
            close(fd);
            return -1;
        }
        close(fd);
        if (!e)
            break;
        p = e + 1;
    }
    return 0;
}

/* Start the player app exactly like the stock shell's launchAP: ask the
 * navigator to run sys.android, whose init is the A11 core.  The core then
 * creates /pps/services/android/control and the relay that starts the
 * single-process A11 player. */
static void start_player_core(void)
{
    static const char msg[] =
        "msg::start\n"
        "dat::sys.android.gYABgKAOw1czN6neiAT72SGO.ns,ORIENTATION=0\n"
        "id::sys.android.shell.gYABgCWpLq.7ipa6NFYT0JaLpt8\n";
    int rc;
    /* Always send.  The stock shell skips launchAP when a stale A11 status
     * object says state::running, leaving a black card with no player. */
    rc = pps_write("/pps/services/launcher/control", msg);
    logmsg("player start rc=%d errno=%d\n", rc, errno);
}

/* The stock shell hands the card URI to the player through the control
 * object.  The core may still be starting, so retry briefly. */
static void send_uri_to_core(const char *uri)
{
    char b[2300];
    int i, rc = -1;
    if (!uri || !uri[0])
        return;
    snprintf(b, sizeof(b), "android_uri::%s\n", uri);
    for (i = 0; i < 120; i++) {
        rc = pps_write("/pps/services/android/control", b);
        if (rc == 0) {
            logmsg("android_uri sent to core try=%d\n", i);
            return;
        }
        usleep(250000);
    }
    logmsg("android_uri control write failed rc=%d errno=%d\n", rc, errno);
}

static int input_connect(void)
{
    struct sockaddr_in sa;
    int fd = socket(AF_INET, SOCK_STREAM, 0);
    if (fd < 0)
        return -1;
    memset(&sa, 0, sizeof(sa));
    sa.sin_family = AF_INET;
    sa.sin_port = htons(4462);
    sa.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    if (connect(fd, (struct sockaddr *)&sa, sizeof(sa)) != 0) {
        close(fd);
        return -1;
    }
    return fd;
}

static void send_touch(int sx, int sy, int action)
{
    int fw = g_frame_w, fh = g_frame_h;
    int ax, ay, n;
    char b[80];
    if (fw <= 0 || fh <= 0 || g_dst_w <= 0 || g_dst_h <= 0)
        return;
    if (sx < g_off_x || sx >= g_off_x + g_dst_w ||
        sy < g_off_y || sy >= g_off_y + g_dst_h)
        return;
    ax = (sx - g_off_x) * fw / g_dst_w;
    ay = (sy - g_off_y) * fh / g_dst_h;
    if (ax < 0) ax = 0;
    if (ay < 0) ay = 0;
    if (ax >= fw) ax = fw - 1;
    if (ay >= fh) ay = fh - 1;
    if (g_input_fd < 0)
        g_input_fd = input_connect();
    if (g_input_fd < 0)
        return;
    n = snprintf(b, sizeof(b), "T %d %d %d\n", ax, ay, action);
    if (n <= 0 || write(g_input_fd, b, (size_t)n) != n) {
        close(g_input_fd);
        g_input_fd = -1;
        return;
    }
    logmsg("touch %d,%d -> %d,%d action=%d\n", sx, sy, ax, ay, action);
}

static void *input_thread(void *arg)
{
    screen_event_t ev = 0;
    int last_buttons = 0;
    int logged = 0;
    (void)arg;
    if (screen_create_event(&ev) != 0) {
        logmsg("input: screen_create_event failed errno=%d\n", errno);
        return 0;
    }
    logmsg("input: event thread start\n");
    for (;;) {
        int type = 0;
        int pos[2] = {0, 0};
        int buttons = 0;
        int action = -1;
        if (screen_get_event(g_ctx, ev, 0) != 0) {
            struct timespec ts;
            ts.tv_sec = 0;
            ts.tv_nsec = 50 * 1000 * 1000;
            nanosleep(&ts, 0);
            continue;
        }
        if (screen_get_event_property_iv(ev, SCREEN_PROPERTY_TYPE, &type) != 0)
            continue;
        if (type == SCREEN_EVENT_MTOUCH_TOUCH)
            action = 0;
        else if (type == SCREEN_EVENT_MTOUCH_MOVE)
            action = 2;
        else if (type == SCREEN_EVENT_MTOUCH_RELEASE)
            action = 1;
        else if (type == SCREEN_EVENT_POINTER) {
            screen_get_event_property_iv(ev, SCREEN_PROPERTY_BUTTONS, &buttons);
            if (buttons && !last_buttons)
                action = 0;
            else if (!buttons && last_buttons)
                action = 1;
            else if (buttons)
                action = 2;
            last_buttons = buttons;
        } else {
            continue;
        }
        screen_get_event_property_iv(ev, SCREEN_PROPERTY_POSITION, pos);
        if (action >= 0) {
            send_touch(pos[0], pos[1], action);
            if (logged++ < 5)
                logmsg("input: type=%d pos=%d,%d action=%d\n",
                       type, pos[0], pos[1], action);
        }
    }
    return 0;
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
    g_frame_w = sw;
    g_frame_h = sh;
    g_dst_w = dstW;
    g_dst_h = dstH;
    g_off_x = offX;
    g_off_y = offY;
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
    {
        int rc;
        errno = 0;
        rc = screen_post_window(win, buf, 1, rect, 0);
        logmsg("frame %dx%d post rc=%d errno=%d\n", sw, sh, rc, errno);
        if (rc != 0) {
            /* A visible card window can be mid-composition; the buffer still
             * holds the frame, so retry the same post once. */
            usleep(20000);
            errno = 0;
            rc = screen_post_window(win, buf, 1, rect, 0);
            logmsg("frame retry post rc=%d errno=%d\n", rc, errno);
        }
    }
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
    char launch_uri[2048];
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
    launch_uri[0] = 0;
    if (uri) {
        strncpy(launch_uri, uri, sizeof(launch_uri) - 1);
        launch_uri[sizeof(launch_uri) - 1] = 0;
    }
    logmsg("launch uri deferred until first A11 frame\n");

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
    if (rc == 0) {
        /* Publish the card group so a11dispd player mode can join it. */
        int gf = open("/dev/shmem/a11_group_name",
                      O_WRONLY | O_CREAT | O_TRUNC, 0666);
        if (gf >= 0) {
            (void)write(gf, group, strlen(group));
            close(gf);
            logmsg("group_name written %s\n", group);
        } else {
            logmsg("group_name open failed errno=%d\n", errno);
        }
    }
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

    g_ctx = ctx;
    if (getenv("A11_NO_CORE")) {
        /* Bench/test mode: the A11 player is started manually, so do not ask
         * the BB10 launcher to start the stock sys.android core. */
        logmsg("A11_NO_CORE set; skipping player core launch\n");
    } else {
        start_player_core();
        send_uri_to_core(uri);
    }
    {
        pthread_t it;
        if (pthread_create(&it, 0, input_thread, 0) == 0)
            pthread_detach(it);
        else
            logmsg("input thread create failed errno=%d\n", errno);
    }

    /* Stay alive and display frames from the headless A11 daemon. */
    {
        uint32_t *src = (uint32_t *)malloc((size_t)1440 * 1440 * 4);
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
                w > 1440 || h > 1440 || len != w * h * 4) {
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
            if (frames == 1 && launch_uri[0]) {
                int ufd = open("/dev/shmem/a11_launch_uri",
                               O_WRONLY | O_CREAT | O_TRUNC, 0666);
                if (ufd >= 0) {
                    (void)write(ufd, launch_uri, strlen(launch_uri));
                    close(ufd);
                    logmsg("launch uri written after first frame\n");
                } else {
                    logmsg("launch uri open failed errno=%d\n", errno);
                }
                send_launch(launch_uri);
            }
            if (frames == 1 || (frames % 30) == 0)
                logmsg("frame %d %ux%u posted\n", frames, w, h);
        }
    }
    return 0;
}
