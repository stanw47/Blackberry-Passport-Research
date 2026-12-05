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
#include <string.h>
#include <netinet/in.h>
#include <pthread.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <time.h>
#include <unistd.h>

#define A11D_W 1440
#define A11D_H 1440
#define A11D_PORT 4470
#define A11D_MAGIC 0x41313144u
#define A11D_PLAYER_GROUP "pb-android-player-application-window"
#define A11D_PLAYER_ID "android.framebuffer"

static screen_context_t g_ctx;
static screen_window_t g_win;
static screen_session_t g_sess;

static void fill_argb(screen_buffer_t buf, const int *pixels,
                      int sw, int sh, int dw, int dh)
{
    char *ptr = NULL;
    int stride = 0;
    int x, y;
    if (sw <= 0 || sh <= 0 || dw <= 0 || dh <= 0)
        return;
    if (screen_get_buffer_property_pv(buf, SCREEN_PROPERTY_POINTER,
                                      (void **)&ptr) != 0 || !ptr)
        return;
    if (screen_get_buffer_property_iv(buf, SCREEN_PROPERTY_STRIDE,
                                      &stride) != 0 || stride <= 0)
        return;
    for (y = 0; y < dh; y++) {
        int sy = (int)((long long)y * sh / dh);
        uint32_t *dst = (uint32_t *)(ptr + (size_t)y * (size_t)stride);
        const int *src = pixels + (size_t)sy * (size_t)sw;
        for (x = 0; x < dw; x++) {
            int sx = (int)((long long)x * sw / dw);
            uint32_t v = (uint32_t)src[sx];
            /* Always post an opaque card frame.  The A11 hwui surface can
             * carry alpha=0 in the high byte; preserving it makes the whole
             * card transparent/black even though the RGB frame is valid. */
            dst[x] = 0xFF000000u |
                     ((v & 0x00FF0000u) >> 16) |
                     (v & 0x0000FF00u) |
                     ((v & 0x000000FFu) << 16);
        }
    }
}

static int post_current(const int *pixels, int w, int h)
{
    screen_buffer_t buf = NULL;
    int rect[4];
    int rc;
    unsigned long long psum = 0;
    int i;
    if (!g_win)
        return -1;
    for (i = 0; i < w * h; i++)
        psum += (unsigned int)pixels[i];
    if (screen_get_window_property_pv(g_win, SCREEN_PROPERTY_RENDER_BUFFERS,
                                      (void **)&buf) != 0 || !buf)
        return -2;
    fill_argb(buf, pixels, w, h, A11D_W, A11D_H);
    rect[0] = 0;
    rect[1] = 0;
    rect[2] = A11D_W;
    rect[3] = A11D_H;
    rc = screen_post_window(g_win, buf, 1, rect, 0);
    {
        int vis = -1, vis2 = -1, idle = -1;
        int one = 1;
        int idle_mode = SCREEN_IDLE_MODE_KEEP_AWAKE;
        screen_get_window_property_iv(g_win, SCREEN_PROPERTY_VISIBLE, &vis);
        screen_get_window_property_iv(g_win, SCREEN_PROPERTY_IDLE_STATE, &idle);
        if (vis == 0) {
            screen_set_window_property_iv(g_win, SCREEN_PROPERTY_VISIBLE,
                                          &one);
            screen_get_window_property_iv(g_win, SCREEN_PROPERTY_VISIBLE,
                                          &vis2);
        }
        screen_set_window_property_iv(g_win, SCREEN_PROPERTY_IDLE_MODE,
                                      &idle_mode);
        printf("posted %dx%d -> %dx%d rc=%d vis=%d vis2=%d idle=%d sum=%llu\n",
               w, h, A11D_W, A11D_H, rc, vis, vis2, idle, psum);
        fflush(stdout);
    }
    return rc;
}

static volatile int g_win_x;
static volatile int g_win_y;
static volatile int g_input_logged;
static volatile int g_zorder = 30000;
/* Frame-ingest port.  Stock player daemon owns 4470/4471; a new unsigned
 * player app gets its own base port so both can coexist. */
static int g_port = A11D_PORT;
static volatile int g_frame_w = A11D_W;
static volatile int g_frame_h = A11D_H;

/* The visible child is also the touch surface.  Attach a Screen multi-touch
 * session to it instead of relying on the stock 4.3 player's input focus.
 * The stock player creates its own MTOUCH session (type 100); our session is
 * raised above it so taps land on the A11 window. */
static void input_session_init(void)
{
    int rc, one = 1;
    int sens = SCREEN_SENSITIVITY_ALWAYS;
    int z = g_zorder;
    int pos[2] = {0, 0};
    int size[2] = {A11D_W, A11D_H};
    screen_window_t win = g_win;

    errno = 0;
    rc = screen_create_session_type(&g_sess, g_ctx,
                                    SCREEN_EVENT_MTOUCH_TOUCH);
    printf("input session create rc=%d errno=%d (%s)\n",
           rc, errno, strerror(errno));
    if (rc != 0) {
        g_sess = 0;
        fflush(stdout);
        return;
    }

    errno = 0;
    rc = screen_set_session_property_pv(g_sess, SCREEN_PROPERTY_WINDOW,
                                        (void **)&win);
    printf("input session window rc=%d errno=%d (%s)\n",
           rc, errno, strerror(errno));

    errno = 0;
    rc = screen_set_session_property_iv(g_sess, SCREEN_PROPERTY_POSITION,
                                        pos);
    printf("input session position rc=%d errno=%d (%s)\n",
           rc, errno, strerror(errno));

    errno = 0;
    rc = screen_set_session_property_iv(g_sess, SCREEN_PROPERTY_SIZE, size);
    printf("input session size rc=%d errno=%d (%s)\n",
           rc, errno, strerror(errno));

    errno = 0;
    rc = screen_set_session_property_iv(g_sess, SCREEN_PROPERTY_SENSITIVITY,
                                        &sens);
    printf("input session sensitivity rc=%d errno=%d (%s)\n",
           rc, errno, strerror(errno));

    errno = 0;
    rc = screen_set_session_property_iv(g_sess, SCREEN_PROPERTY_ZORDER, &z);
    printf("input session zorder=%d rc=%d errno=%d (%s)\n",
           z, rc, errno, strerror(errno));

    errno = 0;
    rc = screen_set_session_property_iv(g_sess, SCREEN_PROPERTY_VISIBLE,
                                        &one);
    printf("input session visible rc=%d errno=%d (%s)\n",
           rc, errno, strerror(errno));

    /* Focus is owned by the stock navigator.  Do not force it: if A11 dies
     * while it holds focus, the stock card can stop receiving touch.  The
     * session above is safe and participates in normal Screen routing. */
    fflush(stdout);
}

/* The A11 child is the topmost visible window in the stock player group.
 * Route the group's multi-touch focus to it so Screen delivers touch to this
 * context instead of the stock player's lower window. */
static void claim_group_focus(void)
{
    screen_group_t grp = 0;
    void *want = (void *)g_win;
    int rc;

    errno = 0;
    rc = screen_get_window_property_pv(g_win, SCREEN_PROPERTY_GROUP,
                                       (void **)&grp);
    printf("input group get rc=%d errno=%d (%s) grp=%p\n",
           rc, errno, strerror(errno), grp);
    if (rc != 0 || !grp) {
        fflush(stdout);
        return;
    }
    errno = 0;
    rc = screen_set_group_property_pv(grp, SCREEN_PROPERTY_MTOUCH_FOCUS,
                                      &want);
    printf("input group focus rc=%d errno=%d (%s)\n",
           rc, errno, strerror(errno));
    fflush(stdout);
}

static volatile int g_shell_joined;
static char g_shell_group[160];
static int g_player_mode;

static void make_world_writable(const char *path)
{
    /* The stock shell runs as a different app uid (100121000) than the
     * player (apps/100111000).  The 4.3 core created control/status 0666;
     * without that the shell's launch write fails and the card sits at 80%. */
    if (chmod(path, 0666) != 0) {
        printf("player chmod %s rc=-1 errno=%d (%s)\n",
               path, errno, strerror(errno));
        fflush(stdout);
    }
}

/* The stock shell writes msg::launch/android_uri/group_name to this object.
 * Create it, publish the @header, then close the fd: the 4.3 core did the
 * same and the shell's own O_RDWR open is what delivers the message.  Keeping
 * a server fd open here hides later attributes from this process's reader. */
static void publish_player_control(void)
{
    int fd;
    static const char hdr[] = "@control\n";

    errno = 0;
    mkdir("/pps/services/android", 0777);
    fd = open("/pps/services/android/control",
              O_WRONLY | O_CREAT, 0666);
    if (fd < 0) {
        printf("player control create rc=-1 errno=%d (%s)\n",
               errno, strerror(errno));
        fflush(stdout);
        return;
    }
    if (write(fd, hdr, sizeof(hdr) - 1) < 0) {
        printf("player control header rc=-1 errno=%d (%s)\n",
               errno, strerror(errno));
        fflush(stdout);
    }
    close(fd);
    printf("player control created\n");
    fflush(stdout);
    make_world_writable("/pps/services/android/control");
}

static void publish_player_status(void)
{
    static const char text[] =
        "@status\n"
        "state::running\n"
        "initializing:b:false\n"
        "mode::normal\n"
        "fullscreen:b:false\n"
        "wakelock:b:false\n";
    int fd;

    errno = 0;
    mkdir("/pps/services/android", 0777);
    fd = open("/pps/services/android/status",
              O_WRONLY | O_CREAT | O_TRUNC, 0666);
    if (fd < 0)
        fd = open("/pps/services/android/status", O_WRONLY, 0666);
    if (fd < 0) {
        printf("player status open rc=-1 errno=%d (%s)\n",
               errno, strerror(errno));
        fflush(stdout);
        return;
    }
    errno = 0;
    {
        ssize_t n = write(fd, text, sizeof(text) - 1);
        printf("player status write n=%d errno=%d (%s)\n",
               (int)n, errno, strerror(errno));
        fflush(stdout);
    }
    close(fd);
    make_world_writable("/pps/services/android/status");
}

static void join_shell_group(const char *name)
{
    int rc;

    if (!name || !*name)
        return;
    if (g_shell_joined && strcmp(name, g_shell_group) == 0)
        return;
    if (g_shell_joined && g_shell_group[0]) {
        /* The navigator moved to another card.  Leave the old shell group
         * first, otherwise the new card has no player window and is black. */
        screen_leave_window_group(g_win);
        g_shell_joined = 0;
        printf("player leave shell group %s\n", g_shell_group);
        fflush(stdout);
    }
    errno = 0;
    rc = screen_join_window_group(g_win, name);
    printf("player join shell group %s rc=%d errno=%d (%s)\n",
           name, rc, errno, strerror(errno));
    fflush(stdout);
    if (rc == 0) {
        int vis = 1;
        int z = g_zorder;
        g_shell_joined = 1;
        strncpy(g_shell_group, name, sizeof(g_shell_group) - 1);
        g_shell_group[sizeof(g_shell_group) - 1] = '\0';
        screen_set_window_property_iv(g_win, SCREEN_PROPERTY_VISIBLE, &vis);
        screen_set_window_property_iv(g_win, SCREEN_PROPERTY_ZORDER, &z);
        claim_group_focus();
    }
}

static int read_control_file(const char *path, char *buf, int len)
{
    int fd = open(path, O_RDONLY);
    int n;
    if (fd < 0)
        return -1;
    n = (int)read(fd, buf, len - 1);
    close(fd);
    if (n <= 0)
        return -1;
    buf[n] = '\0';
    while (n > 0 && (buf[n - 1] == '\n' || buf[n - 1] == '\r' ||
                     buf[n - 1] == ' '))
        buf[--n] = '\0';
    return n;
}

/* The stock player control object is owned by the Android player credentials,
 * which devuser does not have.  A root-side relay mirrors group_name into
 * /dev/shmem/a11_group_name; join the shell card group from there.  The URI
 * itself is read by A11Bridge from /dev/shmem/a11_launch_uri. */
static void *control_file_thread(void *arg)
{
    char last[160];
    last[0] = '\0';
    (void)arg;
    for (;;) {
        char name[160];
        if (read_control_file("/dev/shmem/a11_group_name",
                              name, sizeof(name)) > 0) {
            if (name[0] && strcmp(name, last) != 0) {
                strncpy(last, name, sizeof(last) - 1);
                last[sizeof(last) - 1] = '\0';
                printf("control file group=%s\n", name);
                fflush(stdout);
                join_shell_group(name);
            }
        }
        {
            struct timespec ts;
            ts.tv_sec = 0;
            ts.tv_nsec = 500 * 1000 * 1000;
            nanosleep(&ts, 0);
        }
    }
    return 0;
}

/* Hand the shell's android:// URI to the A11 launch watcher.  This is the
 * same handoff the stock player performs with its `android_uri` key; A11
 * reads it from /dev/shmem and drives ActivityThread directly. */
static void write_uri_file(const char *path, const char *uri)
{
    int fd = open(path, O_WRONLY | O_CREAT | O_TRUNC, 0666);
    if (fd < 0) {
        printf("player control: %s write failed errno=%d (%s)\n",
               path, errno, strerror(errno));
        fflush(stdout);
        return;
    }
    if (write(fd, uri, strlen(uri)) < 0)
        printf("player control: %s write short errno=%d (%s)\n",
               path, errno, strerror(errno));
    close(fd);
}

static void write_launch_uri(const char *uri)
{
    if (!uri || !*uri)
        return;
    write_uri_file("/dev/shmem/a11_launch_uri", uri);
    printf("player control: android_uri=%s\n", uri);
    fflush(stdout);
}

/* The stock shell sends its card group in the PPS launch message:
 *   msg::launch, android_uri::..., pid::..., angle::..., group_name::<pid><dname>
 * The 4.3 relay read the object with a fresh `cat ?wait` each time, so do the
 * same here: a long-lived fd sees only the @header and misses later attributes. */
static void *pps_control_thread(void *arg)
{
    char buf[4096];
    char last_buf[4096];
    char last_uri[1024];
    int fd;
    (void)arg;
    last_uri[0] = '\0';
    last_buf[0] = '\0';
    for (;;) {
        int n;
        fd = open("/pps/services/android/control?wait,delta", O_RDONLY);
        if (fd < 0) {
            struct timespec ts;
            printf("player control open retry errno=%d (%s)\n",
                   errno, strerror(errno));
            fflush(stdout);
            ts.tv_sec = 1;
            ts.tv_nsec = 0;
            nanosleep(&ts, 0);
            continue;
        }
        n = (int)read(fd, buf, sizeof(buf) - 1);
        close(fd);
        if (n <= 0) {
            struct timespec ts;
            ts.tv_sec = 0;
            ts.tv_nsec = 400 * 1000 * 1000;
            nanosleep(&ts, 0);
            continue;
        }
        buf[n] = '\0';
        if (strcmp(buf, last_buf) == 0) {
            struct timespec ts;
            ts.tv_sec = 0;
            ts.tv_nsec = 400 * 1000 * 1000;
            nanosleep(&ts, 0);
            continue;
        }
        strncpy(last_buf, buf, sizeof(last_buf) - 1);
        last_buf[sizeof(last_buf) - 1] = '\0';
        printf("player control: %.*s\n", n, buf);
        fflush(stdout);
        {
            char *p = buf;
            while ((p = strstr(p, "android_uri")) != NULL) {
                char uri[1024];
                char *v = p + 11;
                int j = 0;
                while (*v == ' ' || *v == '=' || *v == ':')
                    v++;
                while (*v && *v != '\n' && *v != '\r' &&
                       j < (int)sizeof(uri) - 1)
                    uri[j++] = *v++;
                uri[j] = '\0';
                if (j > 0 && strcmp(uri, last_uri) != 0) {
                    strncpy(last_uri, uri, sizeof(last_uri) - 1);
                    last_uri[sizeof(last_uri) - 1] = '\0';
                    write_launch_uri(uri);
                }
                p += 11;
            }
        }
        {
            char *p = buf;
            while ((p = strstr(p, "group_name")) != NULL) {
                char name[160];
                char *v = p + 10;
                int j = 0;
                while (*v == ' ' || *v == '=' || *v == ':')
                    v++;
                while (*v && *v != '\n' && *v != '\r' && *v != ' ' &&
                       j < (int)sizeof(name) - 1)
                    name[j++] = *v++;
                name[j] = '\0';
                if (j > 0) {
                    join_shell_group(name);
                    break;
                }
                p += 10;
            }
        }
    }
    return 0;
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

/* The visible A11 window is the touch surface.  QNX Screen delivers the
 * mtouch/pointer events to this WM-context window; convert the global screen
 * coordinates to A11 frame coordinates and hand them to the app child's
 * nativeReadTouch server on 127.0.0.1:4462. */
static void *input_thread(void *arg)
{
    screen_event_t ev = 0;
    int fd = -1;
    int last_buttons = 0;
    int touch_logged = 0;
    (void)arg;
    if (screen_create_event(&ev) != 0) {
        printf("input: screen_create_event failed errno=%d\n", errno);
        fflush(stdout);
        return 0;
    }
    printf("input: event thread start window=%d,%d\n", g_win_x, g_win_y);
    fflush(stdout);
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
        if (type != SCREEN_EVENT_NONE && g_input_logged < 12) {
            printf("input: raw screen event type=%d\n", type);
            fflush(stdout);
            g_input_logged++;
        }
        if (type == SCREEN_EVENT_MTOUCH_TOUCH)
            action = 0;
        else if (type == SCREEN_EVENT_MTOUCH_MOVE)
            action = 2;
        else if (type == SCREEN_EVENT_MTOUCH_RELEASE)
            action = 1;
        else if (type == SCREEN_EVENT_POINTER) {
            screen_get_event_property_iv(ev, SCREEN_PROPERTY_BUTTONS,
                                         &buttons);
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
        if (action < 0)
            continue;
        screen_get_event_property_iv(ev, SCREEN_PROPERTY_POSITION, pos);
        {
            int fw = g_frame_w > 0 ? g_frame_w : A11D_W;
            int fh = g_frame_h > 0 ? g_frame_h : A11D_H;
            int rx = (pos[0] - g_win_x) * fw / A11D_W;
            int ry = (pos[1] - g_win_y) * fh / A11D_H;
            char b[64];
            int n;
            if (rx < 0 || rx >= fw || ry < 0 || ry >= fh)
                continue;
            if (fd < 0)
                fd = input_connect();
            if (fd < 0) {
                static int conn_logged;
                if (!conn_logged) {
                    printf("input: connect 4462 failed errno=%d\n", errno);
                    fflush(stdout);
                    conn_logged = 1;
                }
                continue;
            }
            n = snprintf(b, sizeof(b), "T %d %d %d\n", rx, ry, action);
            if (n <= 0 || write(fd, b, (size_t)n) != n) {
                close(fd);
                fd = -1;
                continue;
            }
            if (touch_logged < 40) {
                printf("TOUCHIN type=%d pos=%d,%d -> %d,%d action=%d\n",
                       type, pos[0], pos[1], rx, ry, action);
                fflush(stdout);
                touch_logged++;
            }
        }
    }
    return 0;
}

static void *status_thread(void *arg)
{
    (void)arg;
    for (;;) {
        int vis = -1, vis2 = -1, idle = -1, keep = -1, z = -1;
        int one = 1, zorder = g_zorder;
        int idle_mode = SCREEN_IDLE_MODE_KEEP_AWAKE;
        sleep(1);
        if (!g_win)
            continue;
        /* Player mode must stay invisible until the stock shell card group
         * has been joined; otherwise this thread would re-create the overlay
         * we removed from the startup path. */
        if (g_player_mode && !g_shell_joined)
            continue;
        /* Re-assert the properties the BB10 WM may clear when its own
         * navigator window wins the stacking order. */
        screen_set_window_property_iv(g_win, SCREEN_PROPERTY_VISIBLE, &one);
        screen_set_window_property_iv(g_win, SCREEN_PROPERTY_ZORDER, &zorder);
        screen_set_window_property_iv(g_win, SCREEN_PROPERTY_IDLE_MODE,
                                      &idle_mode);
        screen_get_window_property_iv(g_win, SCREEN_PROPERTY_VISIBLE, &vis2);
        screen_get_window_property_iv(g_win, SCREEN_PROPERTY_VISIBLE, &vis);
        screen_get_window_property_iv(g_win, SCREEN_PROPERTY_IDLE_STATE,
                                      &idle);
        screen_get_window_property_iv(g_win, SCREEN_PROPERTY_KEEP_AWAKES,
                                      &keep);
        screen_get_window_property_iv(g_win, SCREEN_PROPERTY_ZORDER, &z);
        {
            static int last_vis = -2, last_vis2 = -2, last_z = -2;
            if (((vis != 1) || (z != g_zorder) || (vis2 != 1)) &&
                ((vis != last_vis) || (vis2 != last_vis2) ||
                 (z != last_z))) {
                printf("status vis=%d vis2=%d z=%d idle=%d keep=%d\n",
                       vis, vis2, z, idle, keep);
                fflush(stdout);
                last_vis = vis;
                last_vis2 = vis2;
                last_z = z;
            }
        }
    }
    return 0;
}

/* Latest A11 frame, served to a display client (the stock Android 4.3
 * runtime until A11 has its own navigator card). */
static pthread_mutex_t g_latest_lock = PTHREAD_MUTEX_INITIALIZER;
static int *g_latest;
static int g_latest_w;
static int g_latest_h;
static unsigned long g_latest_seq;

static int send_all(int fd, const void *buf, size_t len)
{
    const char *p = (const char *)buf;
    while (len) {
        ssize_t n = send(fd, p, len, MSG_NOSIGNAL);
        if (n <= 0)
            return -1;
        p += n;
        len -= (size_t)n;
    }
    return 0;
}

static void *display_client_thread(void *arg)
{
    int fd = (int)(intptr_t)arg;
    int *copy;
    unsigned long last = 0;
    struct timeval tv;
    copy = (int *)malloc((size_t)A11D_W * A11D_H * 4);
    if (!copy) {
        close(fd);
        return 0;
    }
    tv.tv_sec = 2;
    tv.tv_usec = 0;
    setsockopt(fd, SOL_SOCKET, SO_SNDTIMEO, &tv, sizeof(tv));
    printf("display client connected fd=%d\n", fd);
    fflush(stdout);
    for (;;) {
        unsigned long seq;
        int w = 0, h = 0, have = 0;
        size_t len = 0;
        pthread_mutex_lock(&g_latest_lock);
        seq = g_latest_seq;
        if (seq != last && g_latest) {
            w = g_latest_w;
            h = g_latest_h;
            len = (size_t)w * (size_t)h * 4;
            memcpy(copy, g_latest, len);
            have = 1;
        }
        pthread_mutex_unlock(&g_latest_lock);
        if (have) {
            uint32_t hdr[4];
            hdr[0] = A11D_MAGIC;
            hdr[1] = (uint32_t)w;
            hdr[2] = (uint32_t)h;
            hdr[3] = (uint32_t)len;
            if (send_all(fd, hdr, sizeof(hdr)) != 0 ||
                send_all(fd, copy, len) != 0)
                break;
            last = seq;
            printf("served frame %dx%d seq=%lu fd=%d\n", w, h, seq, fd);
            fflush(stdout);
        } else {
            struct timespec ts;
            ts.tv_sec = 0;
            ts.tv_nsec = 50 * 1000 * 1000;
            nanosleep(&ts, 0);
        }
    }
    free(copy);
    close(fd);
    printf("display client disconnected fd=%d\n", fd);
    fflush(stdout);
    return 0;
}

static void *display_thread(void *arg)
{
    int lfd, one = 1;
    struct sockaddr_in a;
    (void)arg;
    lfd = socket(AF_INET, SOCK_STREAM, 0);
    if (lfd < 0)
        return 0;
    setsockopt(lfd, SOL_SOCKET, SO_REUSEADDR, &one, sizeof(one));
    memset(&a, 0, sizeof(a));
    a.sin_family = AF_INET;
    a.sin_port = htons(g_port + 1);
    a.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    if (bind(lfd, (struct sockaddr *)&a, sizeof(a)) != 0 ||
        listen(lfd, 8) != 0) {
        perror("display bind");
        return 0;
    }
    printf("display server on 127.0.0.1:%d\n", g_port + 1);
    fflush(stdout);
    for (;;) {
        int fd = accept(lfd, NULL, NULL);
        pthread_t t;
        if (fd < 0)
            continue;
        if (pthread_create(&t, 0, display_client_thread,
                           (void *)(intptr_t)fd) == 0)
            pthread_detach(t);
        else
            close(fd);
    }
    return 0;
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

static int g_headless;

static void *frame_client_thread(void *arg)
{
    int fd = (int)(intptr_t)arg;
    uint32_t hdr[4];
    int *pixels = (int *)malloc((size_t)A11D_W * A11D_H * 4);
    if (!pixels) {
        close(fd);
        return 0;
    }
    printf("client connected fd=%d\n", fd);
    fflush(stdout);
    while (read_all(fd, hdr, sizeof(hdr)) == 0) {
        uint32_t w = hdr[1], h = hdr[2], len = hdr[3];
        if (hdr[0] != A11D_MAGIC || w == 0 || h == 0 ||
            w > A11D_W || h > A11D_H || len != w * h * 4) {
            printf("bad header magic=%08x w=%u h=%u len=%u\n",
                   hdr[0], w, h, len);
            fflush(stdout);
            break;
        }
        if (read_all(fd, pixels, len) != 0) {
            printf("short frame fd=%d\n", fd);
            fflush(stdout);
            break;
        }
        /* Track the app-side frame size so touch coordinates can be mapped
         * back into the 720x720 (or 1440x1440) app surface. */
        g_frame_w = (int)w;
        g_frame_h = (int)h;
        /* Keep one latest frame for the shell card's 4471 display client.
         * Without this the client connects but never receives a frame. */
        pthread_mutex_lock(&g_latest_lock);
        if (!g_latest)
            g_latest = (int *)malloc((size_t)A11D_W * A11D_H * 4);
        if (g_latest) {
            memcpy(g_latest, pixels, len);
            g_latest_w = (int)w;
            g_latest_h = (int)h;
            g_latest_seq++;
        }
        pthread_mutex_unlock(&g_latest_lock);
        /* The old 4.3 display mirror is not used by the A11 path. */
        if (!g_headless)
            post_current(pixels, (int)w, (int)h);
    }
    free(pixels);
    close(fd);
    printf("client disconnected fd=%d\n", fd);
    fflush(stdout);
    return 0;
}

int main(void)
{
    int rc, size[2] = {A11D_W, A11D_H};
    int fmt = SCREEN_FORMAT_RGBA8888;
    int usage = SCREEN_USAGE_WRITE | SCREEN_USAGE_READ;
    int vis = 1, z = 30000;
    {
        const char *zenv = getenv("A11_ZORDER");
        if (zenv && *zenv)
            z = atoi(zenv);
        g_zorder = z;
    }
    int lfd, one = 1;
    struct sockaddr_in addr;
    int *pixels;
    int i;
    const char *hv = getenv("A11_HEADLESS");
    int headless = (hv && hv[0] && strcmp(hv, "0") != 0);
    int player = getenv("A11_PLAYER") != 0;
    int app_mode = getenv("A11_APP") != 0;
    const char *child_group = getenv("A11_CHILD_GROUP");
    {
        const char *pv = getenv("A11_PORT");
        if (pv && *pv)
            g_port = atoi(pv);
    }
    g_headless = headless;
    g_player_mode = player;
    if (!player && !headless && !app_mode && !(child_group && *child_group)) {
        printf("a11dispd: overlay mode disabled; use A11_PLAYER=1 (stock card), "
               "A11_APP=1 (normal app card) or A11_HEADLESS=1\n");
        fflush(stdout);
        return 1;
    }

    pixels = (int *)malloc((size_t)A11D_W * A11D_H * sizeof(int));
    if (!pixels)
        return 1;
    for (i = 0; i < A11D_W * A11D_H; i++)
        pixels[i] = (int)0xFF00FF00u; /* bright green display test */

    if (!headless) {
    if (app_mode) {
        errno = 0;
        rc = screen_create_context(&g_ctx, SCREEN_APPLICATION_CONTEXT);
        printf("app context rc=%d errno=%d (%s)\n", rc, errno,
               strerror(errno));
        if (rc != 0)
            return 2;
    } else {
    errno = 0;
    rc = screen_create_context(&g_ctx, SCREEN_WINDOW_MANAGER_CONTEXT);
    printf("wm context rc=%d errno=%d (%s)\n", rc, errno, strerror(errno));
    if (rc != 0) {
        errno = 0;
        rc = screen_create_context(&g_ctx, SCREEN_POWER_MANAGER_CONTEXT);
        printf("power context rc=%d errno=%d (%s)\n",
               rc, errno, strerror(errno));
    }
    if (rc != 0) {
        errno = 0;
        rc = screen_create_context(&g_ctx, SCREEN_APPLICATION_CONTEXT);
        printf("app context rc=%d errno=%d (%s)\n", rc, errno,
               strerror(errno));
        if (rc != 0)
            return 2;
    }
    }
    if (player || (child_group && *child_group)) {
        errno = 0;
        rc = screen_create_window_type(&g_win, g_ctx, SCREEN_CHILD_WINDOW);
        printf("child window rc=%d errno=%d (%s)\n",
               rc, errno, strerror(errno));
        if (rc != 0)
            return 3;
    } else {
        rc = screen_create_window(&g_win, g_ctx);
        printf("window rc=%d\n", rc);
        if (rc != 0)
            return 3;
    }
    screen_set_window_property_iv(g_win, SCREEN_PROPERTY_SIZE, size);
    if (player || (child_group && *child_group)) {
        int pos[2] = {0, 0};
        printf("child position rc=%d\n",
               screen_set_window_property_iv(g_win, SCREEN_PROPERTY_POSITION,
                                             pos));
    }
    screen_set_window_property_iv(g_win, SCREEN_PROPERTY_FORMAT, &fmt);
    screen_set_window_property_iv(g_win, SCREEN_PROPERTY_USAGE, &usage);
    errno = 0;
    rc = screen_create_window_buffers(g_win, 1);
    printf("buffers rc=%d errno=%d (%s)\n", rc, errno, strerror(errno));
    if (rc != 0)
        return 4;
    if (player) {
        /* Replace the stock player window, not an overlay: create the same
         * player window group the 4.3 libframebuffer_screen uses and keep the
         * surface hidden until the shell's card group_name arrives.  The
         * window only becomes visible after screen_join_window_group() to the
         * stock shell card group. */
        errno = 0;
        rc = screen_create_window_group(g_win, A11D_PLAYER_GROUP);
        printf("player group %s rc=%d errno=%d (%s)\n",
               A11D_PLAYER_GROUP, rc, errno, strerror(errno));
        errno = 0;
        rc = screen_set_window_property_cv(g_win,
                                           SCREEN_PROPERTY_ID_STRING,
                                           (int)strlen(A11D_PLAYER_ID),
                                           A11D_PLAYER_ID);
        printf("player id %s rc=%d errno=%d (%s)\n",
               A11D_PLAYER_ID, rc, errno, strerror(errno));
        vis = 0;
    } else if (child_group && *child_group) {
        errno = 0;
        rc = screen_join_window_group(g_win, child_group);
        printf("join group %s rc=%d errno=%d (%s)\n",
               child_group, rc, errno, strerror(errno));
    }
    printf("set visible rc=%d\n",
           screen_set_window_property_iv(g_win, SCREEN_PROPERTY_VISIBLE, &vis));
    printf("set zorder rc=%d\n",
           screen_set_window_property_iv(g_win, SCREEN_PROPERTY_ZORDER, &z));
    {
        int sens = SCREEN_SENSITIVITY_ALWAYS;
        printf("set sensitivity rc=%d\n",
               screen_set_window_property_iv(g_win, SCREEN_PROPERTY_SENSITIVITY,
                                             &sens));
    }
    {
        int idle_mode = SCREEN_IDLE_MODE_KEEP_AWAKE;
        printf("set idle_mode rc=%d\n",
               screen_set_window_property_iv(g_win, SCREEN_PROPERTY_IDLE_MODE,
                                             &idle_mode));
    }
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
        g_win_x = p[0];
        g_win_y = p[1];
    }
    /* The green bring-up frame has been posted; release its 8 MB backing
     * store.  Incoming frames use the per-client buffer. */
    free(pixels);
    pixels = NULL;
    input_session_init();
    claim_group_focus();
    if (player) {
        pthread_t pt, ct;
        publish_player_control();
        publish_player_status();
        if (pthread_create(&pt, 0, pps_control_thread, 0) == 0)
            pthread_detach(pt);
        if (pthread_create(&ct, 0, control_file_thread, 0) == 0)
            pthread_detach(ct);
    }
    }
    {
        pthread_t st, dt, it;
        if (!headless && pthread_create(&st, 0, status_thread, 0) == 0)
            pthread_detach(st);
        if (!headless && pthread_create(&it, 0, input_thread, 0) == 0)
            pthread_detach(it);
        if (pthread_create(&dt, 0, display_thread, 0) == 0)
            pthread_detach(dt);
    }

    lfd = socket(AF_INET, SOCK_STREAM, 0);
    if (lfd < 0) {
        perror("socket");
        return 5;
    }
    setsockopt(lfd, SOL_SOCKET, SO_REUSEADDR, &one, sizeof(one));
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_port = htons(g_port);
    addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    if (bind(lfd, (struct sockaddr *)&addr, sizeof(addr)) != 0) {
        perror("bind");
        if (!app_mode)
            return 6;
        /* Another A11 daemon owns this base port.  The window is the point of
         * this mode; keep the card alive instead of force-quitting it. */
        printf("frame port %d busy; app window stays up without frame ingest\n",
               g_port);
        fflush(stdout);
        for (;;)
            pause();
    }
    listen(lfd, 4);
    printf("listening on 127.0.0.1:%d\n", g_port);
    fflush(stdout);

    for (;;) {
        int fd = accept(lfd, NULL, NULL);
        pthread_t ft;
        if (fd < 0) {
            if (errno == EINTR)
                continue;
            perror("accept");
            return 7;
        }
        if (pthread_create(&ft, 0, frame_client_thread,
                           (void *)(intptr_t)fd) == 0)
            pthread_detach(ft);
        else
            close(fd);
    }
}
