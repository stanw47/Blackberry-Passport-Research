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
static screen_session_t g_sess;

/* Stock 4.3/A11 input model: MTOUCH session + group mtouch focus. */
static void input_session_init(screen_context_t ctx, screen_window_t win)
{
    int one = 1;
    int sens = SCREEN_SENSITIVITY_ALWAYS;
    int z = 30000;
    int pos[2] = { 0, 0 };
    int size[2] = { SCREEN_W, SCREEN_H };
    screen_group_t grp = 0;
    void *want = (void *)win;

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

    if (screen_get_window_property_pv(win, SCREEN_PROPERTY_GROUP,
                                      (void **)&grp) == 0 && grp)
        screen_set_group_property_pv(grp, SCREEN_PROPERTY_MTOUCH_FOCUS,
                                     &want);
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

static void poll_input(screen_context_t ctx, screen_event_t ev)
{
    int type, pos[2], buttons;

    while (screen_get_event(ctx, ev, 0) == 0) {
        if (screen_get_event_property_iv(ev, SCREEN_PROPERTY_TYPE, &type) != 0)
            break;
        if (type == SCREEN_EVENT_NONE)
            break;
        if (type == SCREEN_EVENT_MTOUCH_RELEASE) {
            if (screen_get_event_property_iv(ev, SCREEN_PROPERTY_POSITION, pos) == 0)
                send_tap(pos[0], pos[1]);
        } else if (type == SCREEN_EVENT_POINTER) {
            if (screen_get_event_property_iv(ev, SCREEN_PROPERTY_BUTTONS, &buttons) == 0) {
                if ((buttons & SCREEN_LEFT_MOUSE_BUTTON) &&
                    !(last_buttons & SCREEN_LEFT_MOUSE_BUTTON)) {
                    if (screen_get_event_property_iv(ev, SCREEN_PROPERTY_POSITION, pos) == 0)
                        send_tap(pos[0], pos[1]);
                }
                last_buttons = buttons;
            }
        } else if (type == SCREEN_EVENT_GESTURE) {
            int disp[2] = { 0, 0 };
            if (screen_get_event_property_iv(ev, SCREEN_PROPERTY_DISPLACEMENT,
                                             disp) == 0) {
                char buf[64];
                snprintf(buf, sizeof(buf), "scroll %d %d\n", disp[0], disp[1]);
                send_line(GUEST_CMD, buf);
            }
        } else if (type == SCREEN_EVENT_KEYBOARD) {
            int sym = 0;
            if (screen_get_event_property_iv(ev, SCREEN_PROPERTY_KEY_SYM, &sym) == 0 && sym) {
                char buf[64];
                snprintf(buf, sizeof(buf), "key 0x%x\n", sym);
                send_line(GUEST_CMD, buf);
            }
        }
    }
}

static int read_conf(const char *argv0)
{
    char self[PATH_MAX];
    char cfg[PATH_MAX];
    char line[600];
    char *slash;
    FILE *f;

    if (!argv0 || !realpath(argv0, self))
        return -1;
    slash = strrchr(self, '/');
    if (!slash)
        return -1;
    *slash = 0; /* .../native/sbin */
    slash = strrchr(self, '/');
    if (!slash)
        return -1;
    *slash = 0; /* .../native */
    snprintf(cfg, sizeof(cfg), "%s/share/app.conf", self);
    f = fopen(cfg, "r");
    if (!f)
        return -1;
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
    if (fd < 0)
        return;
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
    input_session_init(ctx, win);

    send_line(START_PATH, "start-player\n");

    for (;;) {
        int y, x;
        int focus = 0;

        poll_input(ctx, ev);
        if (screen_get_window_property_iv(win, SCREEN_PROPERTY_FOCUS,
                                          &focus) == 0) {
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
