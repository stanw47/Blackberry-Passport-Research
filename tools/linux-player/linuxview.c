/*
 * linuxview - display the Linux player framebuffer in a QNX Screen window.
 *
 * Reads /dev/shmem/linuxfb (24-byte header + 720x720 32-bit pixels) and
 * posts it to a 720x720 Screen window.  This is the first native player
 * window; input forwarding and the per-app card lifecycle come next.
 */
#include <screen/screen.h>
#include <errno.h>
#include <fcntl.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>

#define FB_PATH "/dev/shmem/linuxfb"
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

int main(void)
{
    screen_context_t ctx = 0;
    screen_window_t win = 0;
    screen_buffer_t buf = 0;
    void *ptr = 0;
    int size[2] = { SCREEN_W, SCREEN_H };
    int pos[2] = { 0, 0 };
    int format = SCREEN_FORMAT_RGBA8888;
    int usage = SCREEN_USAGE_WRITE | SCREEN_USAGE_READ;
    int stride = 0;
    int rect[4] = { 0, 0, SCREEN_W, SCREEN_H };
    int one = 1;
    int zorder = 30000;
    int sensitivity = SCREEN_SENSITIVITY_ALWAYS;
    int idle_mode = SCREEN_IDLE_MODE_KEEP_AWAKE;
    int rc;
    int fd;
    struct stat st;
    uint8_t *map;
    FBHeader *hdr;
    uint32_t last_seq = 0;
    int frames = 0;

    fd = open(FB_PATH, O_RDWR);
    if (fd < 0) {
        fprintf(stderr, "linuxview: open %s: %s\n", FB_PATH, strerror(errno));
        return 1;
    }
    if (fstat(fd, &st) != 0 || st.st_size < HDR_SIZE + FB_W * FB_H * 4) {
        fprintf(stderr, "linuxview: bad framebuffer size %lld\n",
                (long long)st.st_size);
        return 1;
    }
    map = mmap(NULL, (size_t)st.st_size, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
    if (map == MAP_FAILED) {
        fprintf(stderr, "linuxview: mmap: %s\n", strerror(errno));
        return 1;
    }
    hdr = (FBHeader *)map;
    if (hdr->magic != 0x4c464258u || hdr->width != FB_W || hdr->height != FB_H) {
        fprintf(stderr, "linuxview: bad header magic=%08x %ux%u\n",
                hdr->magic, hdr->width, hdr->height);
        return 1;
    }

    rc = screen_create_context(&ctx, SCREEN_WINDOW_MANAGER_CONTEXT);
    if (rc != 0) {
        fprintf(stderr, "linuxview: screen_create_context(WM): %s\n", strerror(errno));
        return 1;
    }
    rc = screen_create_window(&win, ctx);
    if (rc != 0) {
        fprintf(stderr, "linuxview: screen_create_window: %s\n", strerror(errno));
        return 1;
    }
    screen_set_window_property_iv(win, SCREEN_PROPERTY_SIZE, size);
    screen_set_window_property_iv(win, SCREEN_PROPERTY_POSITION, pos);
    screen_set_window_property_iv(win, SCREEN_PROPERTY_FORMAT, &format);
    screen_set_window_property_iv(win, SCREEN_PROPERTY_USAGE, &usage);
    rc = screen_create_window_buffers(win, 2);
    if (rc != 0) {
        fprintf(stderr, "linuxview: create buffers: %s\n", strerror(errno));
        return 1;
    }
    screen_set_window_property_iv(win, SCREEN_PROPERTY_VISIBLE, &one);
    screen_set_window_property_iv(win, SCREEN_PROPERTY_ZORDER, &zorder);
    fprintf(stderr, "linuxview: window ready (WM context, visible)\n");

    for (;;) {
        uint32_t seq;
        int y, x;

        while ((seq = hdr->seq) == last_seq)
            usleep(16000);
        last_seq = seq;

        rc = screen_get_window_property_pv(win, SCREEN_PROPERTY_RENDER_BUFFERS,
                                           (void **)&buf);
        if (rc != 0 || !buf)
            continue;
        rc = screen_get_buffer_property_pv(buf, SCREEN_PROPERTY_POINTER, &ptr);
        if (rc != 0 || !ptr)
            continue;
        rc = screen_get_buffer_property_iv(buf, SCREEN_PROPERTY_STRIDE, &stride);
        if (rc != 0 || stride <= 0)
            continue;

        for (y = 0; y < SCREEN_H; y++) {
            int sy = y * FB_H / SCREEN_H;
            const uint8_t *src = map + HDR_SIZE + (size_t)sy * hdr->stride;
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
        screen_post_window(win, buf, 1, rect, 0);
        frames++;
        if ((frames % 60) == 0) {
            screen_set_window_property_iv(win, SCREEN_PROPERTY_VISIBLE, &one);
            screen_set_window_property_iv(win, SCREEN_PROPERTY_ZORDER, &zorder);
            fprintf(stderr, "linuxview: %d frames seq=%u\n", frames, seq);
        }
    }
    return 0;
}
