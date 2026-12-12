/*
 * linuxapp - visible BB10 launcher card for one installed Linux app.
 *
 * Each generated launcher BAR contains this binary plus share/app.conf with
 * the app's name, package and command.  On start it asks the silent player to
 * launch that command in the VM, then renders /dev/shmem/linuxfb in a normal
 * Screen window (the app's BB10 card).  The VM/player stay silent and shared.
 */
#include <screen/screen.h>
#include <errno.h>
#include <fcntl.h>
#include <limits.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>
#include "splash.h"

#define FB_PATH "/dev/shmem/linuxfb"
#define REQ_PATH "/accounts/1000/shared/misc/linux-player/linux-share/app.request"
#define START_PATH "/accounts/1000/shared/misc/linux-player/linux-share/launcher.request"
#define GUEST_CMD "/accounts/1000/shared/misc/linux-player/linux-share/guest.cmd"
#define FB_W 720
#define FB_H 720
#define SCREEN_W 1440
#define SCREEN_H 1440
#define HDR_SIZE 24

typedef struct {
    uint32_t magic;
    uint32_t width;
    uint32_t height;
    uint32_t stride;
    volatile uint32_t seq;
    uint32_t reserved;
} FBHeader;

static int fb_fd = -1;
static uint8_t *fb_map;
static size_t fb_size;
static FBHeader *hdr;
static char app_name[128] = "Linux app";
static char app_pkg[128];
static char app_cmd[512];
static int last_buttons;
static int last_focus;
static int splash_phase;
static int splash_hold;
static int have_content;
static int touch_down;
static int touch_x, touch_y;
static int touch_start_x, touch_start_y;
static int touch_moved;
static int touch_age;
static int scroll_anchor;
static int scroll_active;
static int last_pointer_x = -1, last_pointer_y = -1;
static int input_log_count;
static screen_session_t g_sess;

/* Stock 4.3/A11 input model: MTOUCH session + group mtouch focus. */
static void input_session_init(screen_context_t ctx, screen_window_t win)
{
    int one = 1;
    int sens = SCREEN_SENSITIVITY_ALWAYS;
    int z = 30000;
    int pos[2] = { 0, 0 };
    int size[2] = { SCREEN_W, SCREEN_H };

    if (screen_create_session_type(&g_sess, ctx,
                                   SCREEN_EVENT_MTOUCH_TOUCH) != 0) {
        g_sess = 0;
        return;
    }
    screen_set_session_property_pv(g_sess, SCREEN_PROPERTY_WINDOW,
                                   (void **)&win);
    screen_set_session_property_iv(g_sess, SCREEN_PROPERTY_POSITION, pos);
    screen_set_session_property_iv(g_sess, SCREEN_PROPERTY_SIZE, size);
    screen_set_session_property_iv(g_sess, SCREEN_PROPERTY_SENSITIVITY, &sens);
    screen_set_session_property_iv(g_sess, SCREEN_PROPERTY_ZORDER, &z);
    screen_set_session_property_iv(g_sess, SCREEN_PROPERTY_VISIBLE, &one);
}

static void send_line(const char *path, const char *line)
{
    int fd = open(path, O_WRONLY | O_APPEND | O_CREAT, 0666);
    if (fd >= 0) {
        write(fd, line, strlen(line));
        close(fd);
    }
}

static void send_tap(int sx, int sy)
{
    char buf[64];
    int x = sx * FB_W / SCREEN_W;
    int y = sy * FB_H / SCREEN_H;
    if (x < 0) x = 0;
    if (y < 0) y = 0;
    if (x >= FB_W) x = FB_W - 1;
    if (y >= FB_H) y = FB_H - 1;
    snprintf(buf, sizeof(buf), "tap %d %d\n", x, y);
    send_line(GUEST_CMD, buf);
}

static void send_move(int sx, int sy)
{
    char buf[64];
    int x = sx * FB_W / SCREEN_W;
    int y = sy * FB_H / SCREEN_H;
    if (x < 0) x = 0;
    if (y < 0) y = 0;
    if (x >= FB_W) x = FB_W - 1;
    if (y >= FB_H) y = FB_H - 1;
    snprintf(buf, sizeof(buf), "move %d %d\n", x, y);
    send_line(GUEST_CMD, buf);
}

static void send_scroll_at(int sx, int sy, int dy)
{
    char buf[64];
    int x = sx * FB_W / SCREEN_W;
    int y = sy * FB_H / SCREEN_H;
    if (x < 0) x = 0;
    if (y < 0) y = 0;
    if (x >= FB_W) x = FB_W - 1;
    if (y >= FB_H) y = FB_H - 1;
    snprintf(buf, sizeof(buf), "scroll %d %d %d\n", x, y, dy);
    send_line(GUEST_CMD, buf);
}

static void card_log(int type, int x, int y)
{
    int fd, n;
    char buf[128];

    if (input_log_count >= 40)
        return;
    input_log_count++;
    fd = open("/accounts/1000/shared/misc/linux-player/linux-share/card-input.log",
              O_WRONLY | O_CREAT | O_APPEND, 0666);
    if (fd < 0)
        return;
    n = snprintf(buf, sizeof(buf), "%s type=%d pos=%d,%d down=%d\n",
                 app_pkg[0] ? app_pkg : "app", type, x, y, touch_down);
    if (n > 0)
        write(fd, buf, (size_t)n);
    close(fd);
}

static void poll_input(screen_context_t ctx, screen_event_t ev)
{
    int type, pos[2], buttons;

    while (screen_get_event(ctx, ev, 0) == 0) {
        if (screen_get_event_property_iv(ev, SCREEN_PROPERTY_TYPE, &type) != 0)
            break;
        if (type == SCREEN_EVENT_NONE)
            break;

        if (type == SCREEN_EVENT_MTOUCH_TOUCH) {
            if (screen_get_event_property_iv(ev, SCREEN_PROPERTY_POSITION, pos) == 0) {
                touch_down = 1;
                touch_moved = 0;
                touch_age = 0;
                touch_x = touch_start_x = pos[0];
                touch_y = touch_start_y = pos[1];
                scroll_active = 0;
                card_log(type, pos[0], pos[1]);
            }
        } else if (type == SCREEN_EVENT_MTOUCH_MOVE) {
            if (screen_get_event_property_iv(ev, SCREEN_PROPERTY_POSITION, pos) == 0) {
                int dx = pos[0] - touch_start_x;
                int dy = pos[1] - touch_start_y;
                touch_x = pos[0];
                touch_y = pos[1];
                touch_age = 0; /* a moving finger is not a tap timeout */
                if (dx * dx + dy * dy > 30 * 30)
                    touch_moved = 1;
                if (touch_moved) {
                    int gy = pos[1] * FB_H / SCREEN_H;
                    if (!scroll_active) {
                        scroll_anchor = gy;
                        scroll_active = 1;
                    } else if (gy - scroll_anchor >= 18 ||
                               scroll_anchor - gy >= 18) {
                        send_scroll_at(pos[0], pos[1], scroll_anchor - gy);
                        scroll_anchor = gy;
                    }
                }
            }
        } else if (type == SCREEN_EVENT_MTOUCH_RELEASE) {
            if (screen_get_event_property_iv(ev, SCREEN_PROPERTY_POSITION, pos) == 0) {
                touch_x = pos[0];
                touch_y = pos[1];
            }
            if (touch_down && !touch_moved)
                send_tap(touch_x, touch_y);
            touch_down = 0;
            touch_moved = 0;
            scroll_active = 0;
            card_log(type, touch_x, touch_y);
        } else if (type == SCREEN_EVENT_POINTER) {
            if (screen_get_event_property_iv(ev, SCREEN_PROPERTY_POSITION, pos) == 0) {
                card_log(type, pos[0], pos[1]);
                if (screen_get_event_property_iv(ev, SCREEN_PROPERTY_BUTTONS, &buttons) == 0) {
                    if (!touch_down &&
                        (buttons & SCREEN_LEFT_MOUSE_BUTTON) &&
                        !(last_buttons & SCREEN_LEFT_MOUSE_BUTTON))
                        send_tap(pos[0], pos[1]);
                    last_buttons = buttons;
                }
                if (pos[0] < last_pointer_x - 5 || pos[0] > last_pointer_x + 5 ||
                    pos[1] < last_pointer_y - 5 || pos[1] > last_pointer_y + 5) {
                    send_move(pos[0], pos[1]);
                    last_pointer_x = pos[0];
                    last_pointer_y = pos[1];
                }
            }
        } else if (type == SCREEN_EVENT_GESTURE) {
            int disp[2] = { 0, 0 };
            if (screen_get_event_property_iv(ev, SCREEN_PROPERTY_DISPLACEMENT,
                                             disp) == 0) {
                char buf[64];
                snprintf(buf, sizeof(buf), "scroll %d %d\n", disp[0], disp[1]);
                send_line(GUEST_CMD, buf);
                card_log(type, touch_x, touch_y);
            }
        } else if (type == SCREEN_EVENT_KEYBOARD) {
            int sym = 0;
            if (screen_get_event_property_iv(ev, SCREEN_PROPERTY_KEY_SYM, &sym) == 0 && sym) {
                char buf[64];
                snprintf(buf, sizeof(buf), "key 0x%x\n", sym);
                send_line(GUEST_CMD, buf);
                card_log(type, sym, 0);
            }
        }
    }
}

static void conf_log(const char *msg, const char *argv0, const char *cfg)
{
    int fd = open("/accounts/1000/shared/misc/linux-player/linux-share/app-card.log",
                  O_WRONLY | O_CREAT | O_APPEND, 0666);
    if (fd >= 0) {
        char b[700];
        int n = snprintf(b, sizeof(b), "%s argv0=%s cfg=%s pkg=%s cmd=%s\n",
                         msg, argv0 ? argv0 : "(null)",
                         cfg ? cfg : "(null)", app_pkg, app_cmd);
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

    /* Normal BB10 launch: argv[0] is the app ID, not the executable path. */
    if (argv0 && argv0[0] == '/') {
        if (realpath(argv0, self)) {
            slash = strrchr(self, '/');
            if (slash) {
                *slash = 0; /* .../native/sbin */
                slash = strrchr(self, '/');
                if (slash) {
                    *slash = 0; /* .../native */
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
    }
    fclose(f);
    conf_log("read_conf ok", argv0, cfg);
    return 0;
}

static void request_launch(void)
{
    char buf[700];
    int fd;
    int n;

    if (!app_pkg[0] || !app_cmd[0])
        return;
    fd = open(GUEST_CMD, O_WRONLY | O_APPEND | O_CREAT, 0666);
    if (fd < 0) {
        conf_log("request_launch open fail", "", GUEST_CMD);
        return;
    }
    n = snprintf(buf, sizeof(buf), "launch %s %s\n", app_pkg, app_cmd);
    if (n > 0)
        write(fd, buf, (size_t)n);
    close(fd);
}

static int open_fb(void)
{
    struct stat st;

    if (fb_map)
        return 0;
    fb_fd = open(FB_PATH, O_RDWR);
    if (fb_fd < 0)
        return -1;
    if (fstat(fb_fd, &st) != 0 || st.st_size < HDR_SIZE + FB_W * FB_H * 4) {
        close(fb_fd);
        fb_fd = -1;
        return -1;
    }
    fb_map = mmap(NULL, (size_t)st.st_size, PROT_READ | PROT_WRITE,
                  MAP_SHARED, fb_fd, 0);
    if (fb_map == MAP_FAILED) {
        fb_map = NULL;
        close(fb_fd);
        fb_fd = -1;
        return -1;
    }
    fb_size = (size_t)st.st_size;
    hdr = (FBHeader *)fb_map;
    if (hdr->magic != 0x4c464258u ||
        hdr->width != FB_W || hdr->height != FB_H) {
        munmap(fb_map, fb_size);
        fb_map = NULL;
        close(fb_fd);
        fb_fd = -1;
        return -1;
    }
    return 0;
}

int main(int argc, char **argv)
{
    screen_context_t ctx = 0;
    screen_window_t win = 0;
    screen_buffer_t buf = 0;
    screen_event_t ev = 0;
    void *ptr = 0;
    int size[2] = { SCREEN_W, SCREEN_H };
    int format = SCREEN_FORMAT_RGBA8888;
    int usage = SCREEN_USAGE_WRITE | SCREEN_USAGE_READ;
    int one = 1;
    int sensitivity = SCREEN_SENSITIVITY_ALWAYS;
    int idle_mode = SCREEN_IDLE_MODE_KEEP_AWAKE;
    int rect[4] = { 0, 0, SCREEN_W, SCREEN_H };
    int stride = 0;
    uint32_t last_seq = 0;
    int rc;

    (void)argc;
    read_conf(argv[0]);
    request_launch();
    splash_hold = 9;

    if (screen_create_context(&ctx, SCREEN_APPLICATION_CONTEXT) != 0) {
        fprintf(stderr, "linuxapp: context: %s\n", strerror(errno));
        return 1;
    }
    if (screen_create_event(&ev) != 0)
        return 1;
    if (screen_create_window(&win, ctx) != 0) {
        fprintf(stderr, "linuxapp: window: %s\n", strerror(errno));
        return 1;
    }
    screen_set_window_property_iv(win, SCREEN_PROPERTY_SIZE, size);
    screen_set_window_property_iv(win, SCREEN_PROPERTY_FORMAT, &format);
    screen_set_window_property_iv(win, SCREEN_PROPERTY_USAGE, &usage);
    if (screen_create_window_buffers(win, 2) != 0) {
        fprintf(stderr, "linuxapp: buffers: %s\n", strerror(errno));
        return 1;
    }
    screen_set_window_property_iv(win, SCREEN_PROPERTY_VISIBLE, &one);
    screen_set_window_property_iv(win, SCREEN_PROPERTY_SENSITIVITY, &sensitivity);
    screen_set_window_property_iv(win, SCREEN_PROPERTY_IDLE_MODE, &idle_mode);

    send_line(START_PATH, "start-player\n");

    for (;;) {
        int y, x;
        int focus = 0;

        poll_input(ctx, ev);
        if (touch_down && ++touch_age > 45) {
            if (!touch_moved)
                send_tap(touch_x, touch_y);
            touch_down = 0;
            touch_moved = 0;
            scroll_active = 0;
        }
        if (screen_get_window_property_iv(win, SCREEN_PROPERTY_FOCUS,
                                          &focus) == 0) {
            if (focus != last_focus)
                card_log(999, focus, 0);
            if (focus && !last_focus) {
                request_launch();
                have_content = 0;
                splash_hold = 9;
                splash_phase = 0;
                last_seq = 0;
            }
            last_focus = focus;
        }

        if (!fb_map && open_fb() != 0) {
            if (screen_get_window_property_pv(win, SCREEN_PROPERTY_RENDER_BUFFERS,
                                              (void **)&buf) == 0 && buf &&
                screen_get_buffer_property_pv(buf, SCREEN_PROPERTY_POINTER, &ptr) == 0 &&
                ptr && screen_get_buffer_property_iv(buf, SCREEN_PROPERTY_STRIDE,
                                                     &stride) == 0 && stride > 0) {
                splash_draw((uint32_t *)ptr, stride, splash_phase);
                splash_phase = (splash_phase + 8) % 241;
                screen_post_window(win, buf, 1, rect, 0);
            }
            usleep(80000);
            continue;
        }

        if (!have_content) {
            if (splash_hold > 0) {
                splash_hold--;
            } else if (splash_frame_has_content(fb_map + HDR_SIZE, FB_W, FB_H,
                                                hdr->stride)) {
                have_content = 1;
            }
            if (!have_content) {
                if (screen_get_window_property_pv(win, SCREEN_PROPERTY_RENDER_BUFFERS,
                                                  (void **)&buf) == 0 && buf &&
                    screen_get_buffer_property_pv(buf, SCREEN_PROPERTY_POINTER, &ptr) == 0 &&
                    ptr && screen_get_buffer_property_iv(buf, SCREEN_PROPERTY_STRIDE,
                                                         &stride) == 0 && stride > 0) {
                    splash_draw((uint32_t *)ptr, stride, splash_phase);
                    splash_phase = (splash_phase + 8) % 241;
                    screen_post_window(win, buf, 1, rect, 0);
                }
                usleep(80000);
                continue;
            }
        }

        if (hdr->seq == last_seq) {
            usleep(16000);
            continue;
        }
        last_seq = hdr->seq;

        if (screen_get_window_property_pv(win, SCREEN_PROPERTY_RENDER_BUFFERS,
                                          (void **)&buf) != 0 || !buf)
            continue;
        if (screen_get_buffer_property_pv(buf, SCREEN_PROPERTY_POINTER, &ptr) != 0 || !ptr)
            continue;
        if (screen_get_buffer_property_iv(buf, SCREEN_PROPERTY_STRIDE, &stride) != 0 ||
            stride <= 0)
            continue;

        for (y = 0; y < SCREEN_H; y++) {
            int sy = y * FB_H / SCREEN_H;
            const uint8_t *src = fb_map + HDR_SIZE + (size_t)sy * hdr->stride;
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
        if (rc != 0)
            usleep(33000);
    }
    return 0;
}
