/*
 * linuxscreen - hidden player side of the per-app shell contract.
 *
 * The visible linuxshell card creates a Screen window group and publishes
 * group/app/cmd/focus.  This module creates a high-z SCREEN_CHILD_WINDOW in
 * the player's own group, joins the active shell's group, claims the group's
 * MTOUCH focus, renders /dev/shmem/linuxfb into the child window, and forwards
 * touch/key/scroll to the guest.  The shell itself never draws the guest.
 *
 * This is the same ownership boundary as the stock 4.3 shell/player:
 *   shell card group <- player child framebuffer <- input context.
 */
#include <screen/screen.h>
#include <dirent.h>
#include <errno.h>
#include <fcntl.h>
#include <limits.h>
#include <signal.h>
#include <stdarg.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <time.h>
#include <unistd.h>
#include "splash.h"
#include "linuxscreen.h"

#define RUNTIME "/accounts/1000/shared/misc/linux-player"
#define LOGFILE RUNTIME "/player.log"
#define SHARE RUNTIME "/linux-share"
#define SHELL_DIR SHARE "/shells"
#define STORE_CMD SHARE "/store.cmd"
#define APP_LAUNCH SHARE "/app.launch"
#define APP_CMD SHARE "/app.cmd"
#define INPUT_LINE SHARE "/input.line"
#define INPUT_LOG SHARE "/card-input.log"
#define FB_PATH "/dev/shmem/linuxfb"

#define FB_W 720
#define FB_H 720
#define SCREEN_W 1440
#define SCREEN_H 1440
#define HDR_SIZE 24
#define PLAYER_GROUP "pb-linux-player-application-window"
#define PLAYER_ID "linux.framebuffer"
#define CHILD_Z 30001

typedef struct {
    uint32_t magic;
    uint32_t width;
    uint32_t height;
    uint32_t stride;
    volatile uint32_t seq;
    uint32_t reserved;
} FBHeader;

static screen_context_t scr_ctx;
static screen_window_t scr_win;
static screen_event_t scr_ev;
static screen_session_t scr_sess;
static screen_session_t scr_sess_ptr;
static screen_session_t scr_sess_kbd;
static int scr_ok;
static int scr_joined;
static int scr_child_visible;
static char cur_group[160];
static char cur_app[96];
static char last_req[900];
static uint8_t *fb_map;
static size_t fb_size;
static FBHeader *fb_hdr;
static uint32_t last_seq;
static uint32_t show_after_seq;
static int wait_new_frame;
static int retry_post;
static int retry_delay;
static int touch_down;
static int touch_x, touch_y;
static int touch_start_x, touch_start_y;
static int touch_moved;
static int touch_age;
static int scroll_anchor;
static int scroll_active;
static int last_buttons;
static int last_pointer_x = -1, last_pointer_y = -1;
static int input_log_count;

static void slog(const char *fmt, ...)
{
    va_list ap;
    FILE *f = fopen(LOGFILE, "a");
    if (!f)
        return;
    va_start(ap, fmt);
    vfprintf(f, fmt, ap);
    va_end(ap);
    fputc('\n', f);
    fclose(f);
}

static void write_line(const char *path, const char *line)
{
    int fd = open(path, O_WRONLY | O_CREAT | O_TRUNC, 0666);
    if (fd >= 0) {
        write(fd, line, strlen(line));
        write(fd, "\n", 1);
        close(fd);
    }
}

static void guest_send(int fd, const char *s)
{
    if (fd >= 0)
        write(fd, s, strlen(s));
}

static void send_input(int outfd, const char *line)
{
    write_line(INPUT_LINE, line);
    guest_send(outfd, "sh /mnt/input-once.sh\n");
}

static int guest_x(int sx)
{
    if (sx < 0)
        sx = 0;
    if (sx >= SCREEN_W)
        sx = SCREEN_W - 1;
    return sx * FB_W / SCREEN_W;
}

static int guest_y(int sy)
{
    if (sy < 0)
        sy = 0;
    if (sy >= SCREEN_H)
        sy = SCREEN_H - 1;
    return sy * FB_H / SCREEN_H;
}

static void send_tap(int outfd, int sx, int sy)
{
    char b[64];
    snprintf(b, sizeof(b), "tap %d %d", guest_x(sx), guest_y(sy));
    send_input(outfd, b);
}

static void send_move(int outfd, int sx, int sy)
{
    char b[64];
    snprintf(b, sizeof(b), "move %d %d", guest_x(sx), guest_y(sy));
    send_input(outfd, b);
}

static void send_scroll_at(int outfd, int sx, int sy, int dy)
{
    char b[64];
    snprintf(b, sizeof(b), "scroll %d %d %d",
             guest_x(sx), guest_y(sy), dy);
    send_input(outfd, b);
}

static void input_log(int type, int x, int y)
{
    int fd, n;
    char b[128];

    if (input_log_count >= 40)
        return;
    input_log_count++;
    fd = open(INPUT_LOG, O_WRONLY | O_CREAT | O_APPEND, 0666);
    if (fd < 0)
        return;
    n = snprintf(b, sizeof(b), "player type=%d pos=%d,%d down=%d\n",
                 type, x, y, touch_down);
    if (n > 0)
        write(fd, b, (size_t)n);
    close(fd);
}

static void claim_group_focus(void)
{
    screen_group_t grp = 0;
    void *want = (void *)scr_win;

    if (!scr_ok || !scr_joined)
        return;
    if (screen_get_window_property_pv(scr_win, SCREEN_PROPERTY_GROUP,
                                      (void **)&grp) == 0 && grp)
        screen_set_group_property_pv(grp, SCREEN_PROPERTY_MTOUCH_FOCUS,
                                     &want);
}

static void show_child(void)
{
    int vis = 1;
    int z = CHILD_Z;

    if (!scr_ok || !scr_joined || scr_child_visible)
        return;
    screen_set_window_property_iv(scr_win, SCREEN_PROPERTY_VISIBLE, &vis);
    screen_set_window_property_iv(scr_win, SCREEN_PROPERTY_ZORDER, &z);
    scr_child_visible = 1;
    claim_group_focus();
    slog("child visible group=%s", cur_group);
}

static void join_group(const char *group)
{
    int rc, vis = 0;
    int z = CHILD_Z;

    if (!scr_ok || !group || !group[0])
        return;
    if (scr_joined) {
        screen_leave_window_group(scr_win);
        scr_joined = 0;
    }
    rc = screen_join_window_group(scr_win, group);
    slog("join group %s rc=%d errno=%d", group, rc, errno);
    if (rc != 0)
        return;
    scr_joined = 1;
    snprintf(cur_group, sizeof(cur_group), "%s", group);
    scr_child_visible = 0;
    wait_new_frame = 1;
    show_after_seq = fb_hdr ? fb_hdr->seq : 0;
    last_seq = show_after_seq;
    screen_set_window_property_iv(scr_win, SCREEN_PROPERTY_VISIBLE, &vis);
    screen_set_window_property_iv(scr_win, SCREEN_PROPERTY_ZORDER, &z);
}

static int parse_req(const char *buf, char *group, char *app, char *cmd,
                     int *pid, int *focus, int *term)
{
    char tmp[900];
    char *save = NULL;
    char *line;

    group[0] = app[0] = cmd[0] = 0;
    *pid = 0;
    *focus = 0;
    *term = 0;
    snprintf(tmp, sizeof(tmp), "%s", buf);
    line = strtok_r(tmp, "\n", &save);
    while (line) {
        if (!strncmp(line, "group=", 6))
            snprintf(group, 160, "%s", line + 6);
        else if (!strncmp(line, "app=", 4))
            snprintf(app, 96, "%s", line + 4);
        else if (!strncmp(line, "cmd=", 4))
            snprintf(cmd, 512, "%s", line + 4);
        else if (!strncmp(line, "pid=", 4))
            *pid = atoi(line + 4);
        else if (!strncmp(line, "focus=", 6))
            *focus = atoi(line + 6);
        else if (!strncmp(line, "term=", 5))
            *term = atoi(line + 5);
        line = strtok_r(NULL, "\n", &save);
    }
    return group[0] != 0;
}

static void shell_scan(int outfd)
{
    DIR *d;
    struct dirent *de;
    char best[900];
    char best_path[PATH_MAX];
    int have = 0;
    time_t best_t = 0;

    d = opendir(SHELL_DIR);
    if (!d)
        return;
    while ((de = readdir(d)) != NULL) {
        char path[PATH_MAX];
        char buf[900];
        char g[160], a[96], c[512];
        int fd, pid, focus, term;
        ssize_t n;
        struct stat st;

        if (de->d_name[0] == '.')
            continue;
        snprintf(path, sizeof(path), "%s/%s", SHELL_DIR, de->d_name);
        fd = open(path, O_RDONLY);
        if (fd < 0)
            continue;
        n = read(fd, buf, sizeof(buf) - 1);
        close(fd);
        if (n <= 0)
            continue;
        buf[n] = 0;
        if (!parse_req(buf, g, a, c, &pid, &focus, &term))
            continue;
        if (!focus)
            continue;
        if (pid > 0 && kill((pid_t)pid, 0) != 0)
            continue;
        if (stat(path, &st) != 0)
            continue;
        if (!have || st.st_mtime >= best_t) {
            have = 1;
            best_t = st.st_mtime;
            snprintf(best, sizeof(best), "%s", buf);
            snprintf(best_path, sizeof(best_path), "%s", path);
        }
    }
    closedir(d);
    if (!have)
        return;
    if (!strcmp(best, last_req))
        return;
    snprintf(last_req, sizeof(last_req), "%s", best);

    {
        char g[160], a[96], c[512];
        char b[900];
        int pid, focus, term;
        if (!parse_req(best, g, a, c, &pid, &focus, &term))
            return;
        if (g[0] && strcmp(g, cur_group))
            join_group(g);
        if (a[0]) {
            snprintf(b, sizeof(b), "app=%s\ncmd=%s\nterm=%d\n", a, c, term);
            write_line(APP_CMD, b);
            slog("shell app=%s cmd=%s term=%d group=%s",
                 a, c, term, g);
            snprintf(cur_app, sizeof(cur_app), "%s", a);
        }
        (void)best_path;
        (void)outfd;
    }
}

static void draw_cursor(uint32_t *dst, int stride, int x, int y)
{
    int i, j;

    if (x < 0 || y < 0 || x >= SCREEN_W - 4 || y >= SCREEN_H - 4)
        return;
    for (i = 0; i < 16 && y + i < SCREEN_H; i++) {
        uint32_t *row = (uint32_t *)((char *)dst + (size_t)(y + i) * stride);
        for (j = 0; j <= i && j < 12 && x + j < SCREEN_W; j++) {
            uint32_t c = (j == 0 || j == i || i == 0) ?
                         0xff000000u : 0xffffffffu;
            row[x + j] = c;
        }
    }
}

static void screen_render(void)
{
    struct stat st;
    screen_buffer_t buf = 0;
    void *ptr = 0;
    int stride = 0;
    int rect[4] = { 0, 0, SCREEN_W, SCREEN_H };
    int fd, rc, x, y;

    if (!scr_ok || !scr_joined)
        return;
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
    if (!scr_child_visible) {
        if (wait_new_frame) {
            if (!fb_hdr || fb_hdr->seq == show_after_seq)
                return;
            wait_new_frame = 0;
        }
        if (!splash_frame_has_content(fb_map + HDR_SIZE, FB_W, FB_H,
                                      (int)fb_hdr->stride))
            return;
        show_child();
    }
    if (fb_hdr->seq == last_seq) {
        /* A card that was hidden when the frame was posted may have no
         * buffer when it comes forward.  Retry the current frame about
         * once a second until a post succeeds. */
        if (!retry_post)
            return;
        if (retry_delay > 0) {
            retry_delay--;
            return;
        }
    } else {
        last_seq = fb_hdr->seq;
        retry_post = 0;
    }

    if (screen_get_window_property_pv(scr_win, SCREEN_PROPERTY_RENDER_BUFFERS,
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
    draw_cursor((uint32_t *)ptr, stride, last_pointer_x, last_pointer_y);
    rc = screen_post_window(scr_win, buf, 1, rect, 0);
    if (rc != 0) {
        if (!retry_post)
            slog("post window rc=%d errno=%d", rc, errno);
        retry_post = 1;
        retry_delay = 60;
    } else {
        retry_post = 0;
    }
}

static void screen_poll_input(int outfd)
{
    int type, pos[2], buttons;

    if (!scr_ok)
        return;
    while (screen_get_event(scr_ctx, scr_ev, 0) == 0) {
        if (screen_get_event_property_iv(scr_ev, SCREEN_PROPERTY_TYPE,
                                         &type) != 0)
            break;
        if (type == SCREEN_EVENT_NONE)
            break;

        if (type == SCREEN_EVENT_MTOUCH_TOUCH) {
            if (screen_get_event_property_iv(scr_ev, SCREEN_PROPERTY_POSITION,
                                             pos) == 0) {
                touch_down = 1;
                touch_moved = 0;
                touch_age = 0;
                touch_x = touch_start_x = pos[0];
                touch_y = touch_start_y = pos[1];
                last_pointer_x = pos[0];
                last_pointer_y = pos[1];
                scroll_active = 0;
                input_log(type, pos[0], pos[1]);
            }
        } else if (type == SCREEN_EVENT_MTOUCH_MOVE) {
            if (screen_get_event_property_iv(scr_ev, SCREEN_PROPERTY_POSITION,
                                             pos) == 0) {
                int dx = pos[0] - touch_start_x;
                int dy = pos[1] - touch_start_y;
                touch_x = pos[0];
                touch_y = pos[1];
                last_pointer_x = pos[0];
                last_pointer_y = pos[1];
                touch_age = 0;
                if (dx * dx + dy * dy > 30 * 30)
                    touch_moved = 1;
                if (touch_moved) {
                    int gy = pos[1] * FB_H / SCREEN_H;
                    if (!scroll_active) {
                        scroll_anchor = gy;
                        scroll_active = 1;
                    } else if (gy - scroll_anchor >= 18 ||
                               scroll_anchor - gy >= 18) {
                        send_scroll_at(outfd, pos[0], pos[1],
                                       scroll_anchor - gy);
                        scroll_anchor = gy;
                    }
                }
            }
        } else if (type == SCREEN_EVENT_MTOUCH_RELEASE) {
            if (screen_get_event_property_iv(scr_ev, SCREEN_PROPERTY_POSITION,
                                             pos) == 0) {
                touch_x = pos[0];
                touch_y = pos[1];
                last_pointer_x = pos[0];
                last_pointer_y = pos[1];
            }
            if (touch_down && !touch_moved)
                send_tap(outfd, touch_x, touch_y);
            touch_down = 0;
            touch_moved = 0;
            scroll_active = 0;
            input_log(type, touch_x, touch_y);
        } else if (type == SCREEN_EVENT_POINTER) {
            if (screen_get_event_property_iv(scr_ev, SCREEN_PROPERTY_POSITION,
                                             pos) == 0) {
                input_log(type, pos[0], pos[1]);
                if (screen_get_event_property_iv(scr_ev,
                                                 SCREEN_PROPERTY_BUTTONS,
                                                 &buttons) == 0) {
                    if (!touch_down &&
                        (buttons & SCREEN_LEFT_MOUSE_BUTTON) &&
                        !(last_buttons & SCREEN_LEFT_MOUSE_BUTTON))
                        send_tap(outfd, pos[0], pos[1]);
                    last_buttons = buttons;
                }
                if (last_pointer_x < 0 ||
                    pos[0] < last_pointer_x - 1 ||
                    pos[0] > last_pointer_x + 1 ||
                    pos[1] < last_pointer_y - 1 ||
                    pos[1] > last_pointer_y + 1) {
                    send_move(outfd, pos[0], pos[1]);
                    last_pointer_x = pos[0];
                    last_pointer_y = pos[1];
                }
            }
        } else if (type == SCREEN_EVENT_GESTURE) {
            int disp[2] = { 0, 0 };
            if (screen_get_event_property_iv(scr_ev,
                                             SCREEN_PROPERTY_DISPLACEMENT,
                                             disp) == 0) {
                char b[64];
                snprintf(b, sizeof(b), "scroll %d %d", disp[0], disp[1]);
                send_input(outfd, b);
                input_log(type, touch_x, touch_y);
            }
        } else if (type == SCREEN_EVENT_KEYBOARD) {
            int sym = 0;
            if (screen_get_event_property_iv(scr_ev, SCREEN_PROPERTY_KEY_SYM,
                                             &sym) == 0 && sym) {
                char b[64];
                snprintf(b, sizeof(b), "key 0x%x", sym);
                send_input(outfd, b);
                input_log(type, sym, 0);
            }
        }
    }
}

static int session_init(screen_session_t *sess, int type,
                        int *pos, int *size, int sens, int z)
{
    int one = 1;
    int rc;

    rc = screen_create_session_type(sess, scr_ctx, type);
    if (rc != 0)
        return rc;
    screen_set_session_property_pv(*sess, SCREEN_PROPERTY_WINDOW,
                                   (void **)&scr_win);
    screen_set_session_property_iv(*sess, SCREEN_PROPERTY_POSITION, pos);
    screen_set_session_property_iv(*sess, SCREEN_PROPERTY_SIZE, size);
    screen_set_session_property_iv(*sess, SCREEN_PROPERTY_SENSITIVITY, &sens);
    screen_set_session_property_iv(*sess, SCREEN_PROPERTY_ZORDER, &z);
    screen_set_session_property_iv(*sess, SCREEN_PROPERTY_VISIBLE, &one);
    return 0;
}

int screen_start(void)
{
    int rc, one = 1, vis = 0;
    int z = CHILD_Z;
    int sens = SCREEN_SENSITIVITY_ALWAYS;
    int idle_mode = SCREEN_IDLE_MODE_KEEP_AWAKE;
    int format = SCREEN_FORMAT_RGBA8888;
    int usage = SCREEN_USAGE_WRITE | SCREEN_USAGE_READ;
    int size[2] = { SCREEN_W, SCREEN_H };
    int pos[2] = { 0, 0 };
    char pgroup[64];
    char pidstr[64];

    mkdir(SHELL_DIR, 0777);
    chmod(SHELL_DIR, 0777);

    rc = screen_create_context(&scr_ctx, SCREEN_APPLICATION_CONTEXT);
    if (rc != 0)
        rc = screen_create_context(&scr_ctx, SCREEN_WINDOW_MANAGER_CONTEXT);
    if (rc != 0)
        rc = screen_create_context(&scr_ctx, SCREEN_POWER_MANAGER_CONTEXT);
    if (rc != 0) {
        slog("screen context fail rc=%d errno=%d", rc, errno);
        return -1;
    }
    if (screen_create_event(&scr_ev) != 0) {
        slog("screen event fail errno=%d", errno);
        return -1;
    }
    rc = screen_create_window_type(&scr_win, scr_ctx, SCREEN_CHILD_WINDOW);
    if (rc != 0) {
        slog("child window fail rc=%d errno=%d", rc, errno);
        return -1;
    }
    screen_set_window_property_iv(scr_win, SCREEN_PROPERTY_SIZE, size);
    screen_set_window_property_iv(scr_win, SCREEN_PROPERTY_FORMAT, &format);
    screen_set_window_property_iv(scr_win, SCREEN_PROPERTY_USAGE, &usage);
    if (screen_create_window_buffers(scr_win, 2) != 0) {
        slog("buffers fail errno=%d", errno);
        return -1;
    }
    snprintf(pgroup, sizeof(pgroup), "pb-linux-player-%d", (int)getpid());
    rc = screen_create_window_group(scr_win, pgroup);
    slog("player group %s rc=%d errno=%d", pgroup, rc, errno);
    snprintf(pidstr, sizeof(pidstr), "linux.framebuffer.%d", (int)getpid());
    rc = screen_set_window_property_cv(scr_win, SCREEN_PROPERTY_ID_STRING,
                                       (int)strlen(pidstr), pidstr);
    slog("player id %s rc=%d errno=%d", pidstr, rc, errno);
    screen_set_window_property_iv(scr_win, SCREEN_PROPERTY_VISIBLE, &vis);
    screen_set_window_property_iv(scr_win, SCREEN_PROPERTY_ZORDER, &z);
    screen_set_window_property_iv(scr_win, SCREEN_PROPERTY_SENSITIVITY,
                                  &sens);
    screen_set_window_property_iv(scr_win, SCREEN_PROPERTY_IDLE_MODE,
                                  &idle_mode);

    rc = session_init(&scr_sess, SCREEN_EVENT_MTOUCH_TOUCH,
                      pos, size, sens, z);
    if (rc != 0)
        slog("mtouch session fail rc=%d errno=%d", rc, errno);
    rc = session_init(&scr_sess_ptr, SCREEN_EVENT_POINTER,
                      pos, size, sens, z);
    if (rc != 0)
        slog("pointer session fail rc=%d errno=%d", rc, errno);
    rc = session_init(&scr_sess_kbd, SCREEN_EVENT_KEYBOARD,
                      pos, size, sens, z);
    if (rc != 0)
        slog("keyboard session fail rc=%d errno=%d", rc, errno);
    scr_ok = 1;
    slog("screen ready");
    return 0;
}

void screen_tick(int outfd)
{
    static int slow;

    if (!scr_ok)
        return;
    if (++slow >= 6) {
        slow = 0;
        shell_scan(outfd);
    }
    screen_render();
    screen_poll_input(outfd);
    if (touch_down && ++touch_age > 45) {
        if (!touch_moved)
            send_tap(outfd, touch_x, touch_y);
        touch_down = 0;
        touch_moved = 0;
        scroll_active = 0;
    }
}
