/*
 * tapinject - inject one MTOUCH tap into the focused QNX Screen window.
 *
 * Used only for headless verification of the Linux player card: run as root
 * (WM context), tap the drawer icon, and watch the shell/player logs.
 */
#include <screen/screen.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

static int inject(screen_display_t disp, int type, int x, int y, int seq)
{
    screen_event_t ev = 0;
    int pos[2] = { x, y };
    int size[2] = { 1, 1 };
    int touch_id = 0;
    int rc;

    if (screen_create_event(&ev) != 0)
        return -1;
    screen_set_event_property_iv(ev, SCREEN_PROPERTY_TYPE, &type);
    screen_set_event_property_iv(ev, SCREEN_PROPERTY_POSITION, pos);
    screen_set_event_property_iv(ev, SCREEN_PROPERTY_SIZE, size);
    screen_set_event_property_iv(ev, SCREEN_PROPERTY_TOUCH_ID, &touch_id);
    screen_set_event_property_iv(ev, SCREEN_PROPERTY_SEQUENCE_ID, &seq);
    rc = screen_inject_event(disp, ev);
    if (rc != 0)
        fprintf(stderr, "inject type=%d rc=%d errno=%d (%s)\n",
                type, rc, errno, strerror(errno));
    screen_destroy_event(ev);
    return rc;
}

static void swipe(screen_display_t disp, int x1, int y1, int x2, int y2)
{
    int i, seq = 1;

    inject(disp, SCREEN_EVENT_MTOUCH_TOUCH, x1, y1, seq++);
    usleep(60000);
    for (i = 1; i <= 5; i++) {
        int x = x1 + (x2 - x1) * i / 5;
        int y = y1 + (y2 - y1) * i / 5;
        inject(disp, SCREEN_EVENT_MTOUCH_MOVE, x, y, seq++);
        usleep(40000);
    }
    inject(disp, SCREEN_EVENT_MTOUCH_RELEASE, x2, y2, seq++);
}

int main(int argc, char **argv)
{
    screen_context_t ctx = 0;
    screen_display_t *displays = 0;
    int nd = 0, x, y, rc;

    if (argc < 3) {
        fprintf(stderr, "usage: tapinject x y | tapinject swipe x1 y1 x2 y2\n");
        return 2;
    }
    x = atoi(argv[1]);
    y = atoi(argv[2]);

    rc = screen_create_context(&ctx, SCREEN_WINDOW_MANAGER_CONTEXT);
    if (rc != 0) {
        fprintf(stderr, "context rc=%d errno=%d (%s)\n",
                rc, errno, strerror(errno));
        return 1;
    }
    screen_get_context_property_iv(ctx, SCREEN_PROPERTY_DISPLAY_COUNT, &nd);
    if (nd <= 0)
        return 1;
    displays = calloc((size_t)nd, sizeof(*displays));
    if (!displays)
        return 1;
    screen_get_context_property_pv(ctx, SCREEN_PROPERTY_DISPLAYS,
                                   (void **)displays);

    if (!strcmp(argv[1], "swipe") && argc >= 6) {
        swipe(displays[0], atoi(argv[2]), atoi(argv[3]),
              atoi(argv[4]), atoi(argv[5]));
        fprintf(stderr, "swipe %s %s %s %s\n",
                argv[2], argv[3], argv[4], argv[5]);
    } else {
        inject(displays[0], SCREEN_EVENT_MTOUCH_TOUCH, x, y, 1);
        usleep(120000);
        inject(displays[0], SCREEN_EVENT_MTOUCH_RELEASE, x, y, 2);
        fprintf(stderr, "tap %d %d\n", x, y);
    }
    free(displays);
    screen_destroy_context(ctx);
    return 0;
}
