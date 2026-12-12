/*
 * linuxshell - BB10 shell card for the Linux player.
 *
 * This is the visible per-app / Store card.  It creates the Screen window and
 * window group that the hidden linuxplayer joins as a high-z child window.
 * The shell itself only shows a Tux startup splash; the player renders the
 * active guest framebuffer into the child window and owns input.
 *
 * This follows the stock 4.3 shell/player contract:
 *   shell -> group_name -> player -> screen_join_window_group(child)
 *   player context owns the child window and receives touch/key events.
 */
#include <screen/screen.h>
#include <errno.h>
#include <fcntl.h>
#include <limits.h>
#include <stdarg.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>
#include "splash.h"

#define SCREEN_W 1440
#define SCREEN_H 1440
#define FB_W 720
#define FB_H 720
#define HDR_SIZE 24
#define FB_PATH "/dev/shmem/linuxfb"
#define SHELL_DIR "/accounts/1000/shared/misc/linux-player/linux-share/shells"
#define LAUNCHER_REQ "/accounts/1000/shared/misc/linux-player/linux-share/launcher.request"
#define GUEST_CMD "/accounts/1000/shared/misc/linux-player/linux-share/guest.cmd"
#define APP_CMD "/accounts/1000/shared/misc/linux-player/linux-share/app.cmd"
#define LOG_PATH "/accounts/1000/shared/misc/linux-player/linux-share/app-card.log"

typedef struct {
    uint32_t magic;
    uint32_t width;
    uint32_t height;
    uint32_t stride;
    volatile uint32_t seq;
    uint32_t reserved;
} FBHeader;

static char app_name[128] = "Linux app";
static char app_pkg[128];
static char app_cmd[512];
static int app_term;
static char group_name[160];
static uint8_t *fb_map;
static size_t fb_size;
static FBHeader *fb_hdr;
static uint32_t last_fb_seq;
static int settle_seq = -1;
static int settle_ticks;
static int force_post;
static int fb_ready;
static screen_event_t shell_ev;
static screen_session_t ptr_sess;
static screen_session_t kbd_sess;
static int last_ptr_x = -1, last_ptr_y = -1;
static int last_buttons;

static void conf_log(const char *msg, const char *argv0, const char *cfg)
{
    int fd = open(LOG_PATH, O_WRONLY | O_CREAT | O_APPEND, 0666);
    if (fd >= 0) {
        char b[700];
        int n = snprintf(b, sizeof(b),
                         "shell %s argv0=%s cfg=%s pkg=%s cmd=%s group=%s\n",
                         msg, argv0 ? argv0 : "(null)",
                         cfg ? cfg : "(null)", app_pkg, app_cmd, group_name);
        if (n > 0)
            write(fd, b, (size_t)n);
        close(fd);
    }
}

static int read_conf(const char *argv0)
{
    char self[PATH_MAX];
    char cfg[PATH_MAX];
    char line[600];
    char *slash;
    FILE *f = NULL;

    cfg[0] = 0;
    if (argv0 && argv0[0] == '/') {
        if (realpath(argv0, self)) {
            slash = strrchr(self, '/');
            if (slash) {
                *slash = 0;
                slash = strrchr(self, '/');
                if (slash) {
                    *slash = 0;
                    snprintf(cfg, sizeof(cfg), "%s/share/app.conf", self);
                    f = fopen(cfg, "r");
                }
            }
        }
    }
    if (!f && argv0 && argv0[0]) {
        if (!strchr(argv0, '/'))
            snprintf(cfg, sizeof(cfg), "/apps/%s/native/share/app.conf",
                     argv0);
        else
            snprintf(cfg, sizeof(cfg), "%s", argv0);
        f = fopen(cfg, "r");
    }
    if (!f) {
        static const char *cands[] = {
            "native/share/app.conf",
            "../share/app.conf",
            "share/app.conf",
            NULL
        };
        int i;
        for (i = 0; cands[i] && !f; i++) {
            snprintf(cfg, sizeof(cfg), "%s", cands[i]);
            f = fopen(cfg, "r");
        }
    }
    if (!f) {
        conf_log("read_conf fail", argv0, cfg);
        return -1;
    }
    while (fgets(line, sizeof(line), f)) {
        line[strcspn(line, "\r\n")] = 0;
        if (!strncmp(line, "name=", 5))
            snprintf(app_name, sizeof(app_name), "%s", line + 5);
        else if (!strncmp(line, "pkg=", 4))
            snprintf(app_pkg, sizeof(app_pkg), "%s", line + 4);
        else if (!strncmp(line, "cmd=", 4))
            snprintf(app_cmd, sizeof(app_cmd), "%s", line + 4);
        else if (!strncmp(line, "term=", 5))
            app_term = atoi(line + 5);
    }
    fclose(f);
    conf_log("read_conf ok", argv0, cfg);
    return 0;
}

static void append_line(const char *path, const char *line)
{
    int fd = open(path, O_WRONLY | O_CREAT | O_APPEND, 0666);
    if (fd >= 0) {
        write(fd, line, strlen(line));
        write(fd, "\n", 1);
        close(fd);
    }
}

static void write_request(int focus)
{
    int fd;
    char b[900];
    char path[PATH_MAX];
    int n;

    snprintf(path, sizeof(path), SHELL_DIR "/%s.req", group_name);
    fd = open(path, O_WRONLY | O_CREAT | O_TRUNC, 0666);
    if (fd < 0)
        return;
    n = snprintf(b, sizeof(b),
                 "group=%s\napp=%s\ncmd=%s\nterm=%d\npid=%d\nfocus=%d\n",
                 group_name, app_pkg, app_cmd, app_term,
                 (int)getpid(), focus);
    if (n > 0)
        write(fd, b, (size_t)n);
    close(fd);
}

static int make_group(screen_window_t win)
{
    int rc;
    screen_group_t grp = 0;

    snprintf(group_name, sizeof(group_name), "linuxshell%d", (int)getpid());
    rc = screen_create_window_group(win, group_name);
    if (rc == 0)
        return 0;

    /* Fall back to the window's existing group name. */
    if (screen_get_window_property_pv(win, SCREEN_PROPERTY_GROUP,
                                      (void **)&grp) == 0 && grp) {
        char name[160];
        int n;
        memset(name, 0, sizeof(name));
        n = screen_get_group_property_cv(grp, SCREEN_PROPERTY_ID_STRING,
                                         sizeof(name), name);
        if (n > 0 && name[0]) {
            snprintf(group_name, sizeof(group_name), "%s", name);
            return 0;
        }
    }
    return -1;
}

static int read_guest_app(char *app, int len)
{
    FILE *f;
    char line[256];

    app[0] = 0;
    f = fopen(APP_CMD, "r");
    if (!f)
        return 0;
    while (fgets(line, sizeof(line), f)) {
        line[strcspn(line, "\r\n")] = 0;
        if (!strncmp(line, "app=", 4)) {
            snprintf(app, len, "%s", line + 4);
            break;
        }
    }
    fclose(f);
    return app[0] != 0;
}

static void append_guest(const char *fmt, ...)
{
    char b[256];
    va_list ap;
    int fd, n;

    va_start(ap, fmt);
    n = vsnprintf(b, sizeof(b), fmt, ap);
    va_end(ap);
    if (n <= 0)
        return;
    fd = open(GUEST_CMD, O_WRONLY | O_CREAT | O_APPEND, 0666);
    if (fd >= 0) {
        write(fd, b, (size_t)n);
        close(fd);
    }
}

static int shell_session(screen_context_t ctx, screen_session_t *sess,
                         int type, screen_window_t win, int *pos,
                         int *size, int sens, int z)
{
    int one = 1;
    int rc;

    rc = screen_create_session_type(sess, ctx, type);
    if (rc != 0)
        return rc;
    screen_set_session_property_pv(*sess, SCREEN_PROPERTY_WINDOW,
                                   (void **)&win);
    screen_set_session_property_iv(*sess, SCREEN_PROPERTY_POSITION, pos);
    screen_set_session_property_iv(*sess, SCREEN_PROPERTY_SIZE, size);
    screen_set_session_property_iv(*sess, SCREEN_PROPERTY_SENSITIVITY, &sens);
    screen_set_session_property_iv(*sess, SCREEN_PROPERTY_ZORDER, &z);
    screen_set_session_property_iv(*sess, SCREEN_PROPERTY_VISIBLE, &one);
    return 0;
}

static void poll_input(screen_context_t ctx, int *pos, int *size)
{
    while (screen_get_event(ctx, shell_ev, 0) == 0) {
        int type = 0;

        if (screen_get_event_property_iv(shell_ev, SCREEN_PROPERTY_TYPE,
                                         &type) != 0)
            break;
        if (type == SCREEN_EVENT_NONE)
            break;
        if (type == SCREEN_EVENT_POINTER) {
            int p[2] = { 0, 0 };
            int buttons = 0;
            if (screen_get_event_property_iv(shell_ev,
                                             SCREEN_PROPERTY_POSITION,
                                             p) == 0) {
                int gx = p[0] * FB_W / SCREEN_W;
                int gy = p[1] * FB_H / SCREEN_H;
                if (gx != last_ptr_x || gy != last_ptr_y) {
                    append_guest("move %d %d\n", gx, gy);
                    last_ptr_x = gx;
                    last_ptr_y = gy;
                }
                if (screen_get_event_property_iv(shell_ev,
                                                 SCREEN_PROPERTY_BUTTONS,
                                                 &buttons) == 0) {
                    if ((buttons & SCREEN_LEFT_MOUSE_BUTTON) &&
                        !(last_buttons & SCREEN_LEFT_MOUSE_BUTTON))
                        append_guest("tap %d %d\n", gx, gy);
                    last_buttons = buttons;
                }
            }
        } else if (type == SCREEN_EVENT_KEYBOARD) {
            int sym = 0;
            if (screen_get_event_property_iv(shell_ev,
                                             SCREEN_PROPERTY_KEY_SYM,
                                             &sym) == 0 && sym)
                append_guest("key 0x%x\n", sym);
        } else if (type == SCREEN_EVENT_GESTURE) {
            int disp[2] = { 0, 0 };
            if (screen_get_event_property_iv(shell_ev,
                                             SCREEN_PROPERTY_DISPLACEMENT,
                                             disp) == 0)
                append_guest("scroll %d %d\n", disp[0], disp[1]);
        }
    }
    (void)pos;
    (void)size;
}

static void render_fb(screen_window_t win)
{
    struct stat st;
    screen_buffer_t buf = 0;
    void *ptr = 0;
    int stride = 0;
    int rect[4] = { 0, 0, SCREEN_W, SCREEN_H };
    int fd, rc, x, y;
    char cur_app[96];

    /* Never paint another card's guest frame.  The player writes app.cmd
     * when this card gets focus; until it names this app, keep the Tux. */
    if (!read_guest_app(cur_app, sizeof(cur_app)) ||
        strcmp(cur_app, app_pkg) != 0) {
        if (fb_hdr)
            last_fb_seq = fb_hdr->seq;
        settle_seq = -1;
        fb_ready = 0;
        return;
    }

    if (!fb_map) {
        fd = open(FB_PATH, O_RDWR);
        if (fd < 0)
            return;
        if (fstat(fd, &st) != 0 ||
            st.st_size < HDR_SIZE + FB_W * FB_H * 4) {
            close(fd);
            return;
        }
        fb_map = mmap(NULL, (size_t)st.st_size, PROT_READ | PROT_WRITE,
                      MAP_SHARED, fd, 0);
        close(fd);
        if (fb_map == MAP_FAILED) {
            fb_map = NULL;
            return;
        }
        fb_size = (size_t)st.st_size;
        fb_hdr = (FBHeader *)fb_map;
        if (fb_hdr->magic != 0x4c464258u ||
            fb_hdr->width != FB_W || fb_hdr->height != FB_H) {
            munmap(fb_map, fb_size);
            fb_map = NULL;
            fb_hdr = NULL;
            return;
        }
    }
    if (!fb_hdr)
        return;
    if (settle_seq < 0) {
        if (!(fb_ready && force_post)) {
            settle_seq = (int)fb_hdr->seq;
            settle_ticks = 50;
            return;
        }
        settle_seq = -2;
    }
    if ((int)fb_hdr->seq == settle_seq) {
        if (settle_ticks > 0) {
            settle_ticks--;
            return;
        }
    } else {
        settle_seq = -1;
    }
    if (!force_post && fb_hdr->seq == last_fb_seq)
        return;
    if (!splash_frame_has_content(fb_map + HDR_SIZE, FB_W, FB_H,
                                  (int)fb_hdr->stride))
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

    for (y = 0; y < SCREEN_H; y++) {
        int sy = y * FB_H / SCREEN_H;
        const uint8_t *src = fb_map + HDR_SIZE +
                             (size_t)sy * fb_hdr->stride;
        uint32_t *dst = (uint32_t *)((char *)ptr + (size_t)y * stride);
        for (x = 0; x < SCREEN_W; x++) {
            int sx = x * FB_W / SCREEN_W;
            uint8_t b = src[sx * 4 + 0];
            uint8_t g = src[sx * 4 + 1];
            uint8_t r = src[sx * 4 + 2];
            dst[x] = 0xff000000u | ((uint32_t)r << 16) |
                     ((uint32_t)g << 8) | b;
        }
    }
    rc = screen_post_window(win, buf, 1, rect, 0);
    last_fb_seq = fb_hdr->seq;
    if (rc != 0) {
        force_post = 1;
    } else {
        force_post = 0;
        fb_ready = 1;
    }
}

int main(int argc, char **argv)
{
    screen_context_t ctx = 0;
    screen_window_t win = 0;
    screen_buffer_t buf = 0;
    void *ptr = 0;
    int size[2] = { SCREEN_W, SCREEN_H };
    int format = SCREEN_FORMAT_RGBA8888;
    int usage = SCREEN_USAGE_WRITE | SCREEN_USAGE_READ;
    int one = 1;
    int sens = SCREEN_SENSITIVITY_ALWAYS;
    int idle_mode = SCREEN_IDLE_MODE_KEEP_AWAKE;
    int rect[4] = { 0, 0, SCREEN_W, SCREEN_H };
    int pos[2] = { 0, 0 };
    int stride = 0;
    int last_focus = -1;
    int rc;

    (void)argc;
    read_conf(argv[0]);
    if (!app_pkg[0])
        snprintf(app_pkg, sizeof(app_pkg), "store");

    rc = screen_create_context(&ctx, SCREEN_APPLICATION_CONTEXT);
    if (rc != 0) {
        conf_log("context fail", argv[0], 0);
        return 1;
    }
    if (screen_create_window(&win, ctx) != 0) {
        conf_log("window fail", argv[0], 0);
        return 1;
    }
    make_group(win);

    screen_set_window_property_iv(win, SCREEN_PROPERTY_SIZE, size);
    screen_set_window_property_iv(win, SCREEN_PROPERTY_FORMAT, &format);
    screen_set_window_property_iv(win, SCREEN_PROPERTY_USAGE, &usage);
    screen_set_window_property_iv(win, SCREEN_PROPERTY_SENSITIVITY, &sens);
    screen_set_window_property_iv(win, SCREEN_PROPERTY_IDLE_MODE, &idle_mode);
    if (screen_create_window_buffers(win, 2) != 0) {
        conf_log("buffers fail", argv[0], 0);
        return 1;
    }
    if (screen_get_window_property_pv(win, SCREEN_PROPERTY_RENDER_BUFFERS,
                                      (void **)&buf) == 0 && buf &&
        screen_get_buffer_property_pv(buf, SCREEN_PROPERTY_POINTER,
                                      &ptr) == 0 && ptr &&
        screen_get_buffer_property_iv(buf, SCREEN_PROPERTY_STRIDE,
                                      &stride) == 0 && stride > 0) {
        splash_draw((uint32_t *)ptr, stride, 0);
        screen_post_window(win, buf, 1, rect, 0);
    }
    screen_set_window_property_iv(win, SCREEN_PROPERTY_VISIBLE, &one);
    if (screen_create_event(&shell_ev) == 0) {
        shell_session(ctx, &ptr_sess, SCREEN_EVENT_POINTER, win,
                      pos, size, sens, 0);
        shell_session(ctx, &kbd_sess, SCREEN_EVENT_KEYBOARD, win,
                      pos, size, sens, 0);
    }
    mkdir(SHELL_DIR, 0777);
    chmod(SHELL_DIR, 0777);
    conf_log("ready", argv[0], 0);
    append_line(LAUNCHER_REQ, "start-player");
    write_request(0);

    for (;;) {
        int focus = 0;
        poll_input(ctx, pos, size);
        render_fb(win);
        if (screen_get_window_property_iv(win, SCREEN_PROPERTY_FOCUS,
                                          &focus) == 0) {
            if (focus != last_focus) {
                last_focus = focus;
                write_request(focus);
                if (focus)
                    force_post = 1;
            }
        }
        usleep(100000);
    }
    return 0;
}
