/*
 * splash.h - BB10 card startup screen for the Linux player.
 *
 * Drawn into the card's own Screen buffer until the guest framebuffer has
 * real content.  This keeps the Store/app cards from flashing black while
 * the emulated guest boots or while an app is still starting.
 */
#ifndef LINUXPLAYER_SPLASH_H
#define LINUXPLAYER_SPLASH_H

#include <stddef.h>
#include <stdint.h>

#define SPLASH_W 1440
#define SPLASH_H 1440

static void splash_rect(uint32_t *dst, int stride, int x0, int y0,
                        int x1, int y1, uint32_t color)
{
    int x, y;

    if (x0 < 0) x0 = 0;
    if (y0 < 0) y0 = 0;
    if (x1 > SPLASH_W) x1 = SPLASH_W;
    if (y1 > SPLASH_H) y1 = SPLASH_H;
    for (y = y0; y < y1; y++) {
        uint32_t *row = (uint32_t *)((char *)dst + (size_t)y * stride);
        for (x = x0; x < x1; x++)
            row[x] = color;
    }
}

static void splash_ellipse(uint32_t *dst, int stride, int cx, int cy,
                           int rx, int ry, uint32_t color)
{
    int x, y;
    long long rx2 = (long long)rx * rx;
    long long ry2 = (long long)ry * ry;
    long long lim = rx2 * ry2;
    int x0 = cx - rx, x1 = cx + rx;
    int y0 = cy - ry, y1 = cy + ry;

    if (x0 < 0) x0 = 0;
    if (y0 < 0) y0 = 0;
    if (x1 > SPLASH_W) x1 = SPLASH_W;
    if (y1 > SPLASH_H) y1 = SPLASH_H;
    for (y = y0; y < y1; y++) {
        long long dy = y - cy;
        uint32_t *row = (uint32_t *)((char *)dst + (size_t)y * stride);
        for (x = x0; x < x1; x++) {
            long long dx = x - cx;
            if (dx * dx * ry2 + dy * dy * rx2 <= lim)
                row[x] = color;
        }
    }
}

static void splash_draw(uint32_t *dst, int stride, int phase)
{
    int y;

    /* Light vertical gradient, matching the Store's light UI. */
    for (y = 0; y < SPLASH_H; y++) {
        int t = y * 255 / (SPLASH_H - 1);
        int r = 244 - (244 - 223) * t / 255;
        int g = 246 - (246 - 228) * t / 255;
        int b = 249 - (249 - 234) * t / 255;
        splash_rect(dst, stride, 0, y, SPLASH_W, y + 1,
                    0xff000000u | ((uint32_t)b << 16) |
                    ((uint32_t)g << 8) | (uint32_t)r);
    }

    /* Tux: flippers, body, belly, eyes, beak, feet. */
    splash_ellipse(dst, stride, 510, 760, 55, 170, 0xff0a0d12u);
    splash_ellipse(dst, stride, 930, 760, 55, 170, 0xff0a0d12u);
    splash_ellipse(dst, stride, 720, 700, 230, 300, 0xff0a0d12u);
    splash_ellipse(dst, stride, 720, 760, 145, 200, 0xffffffffu);
    splash_ellipse(dst, stride, 650, 570, 55, 65, 0xffffffffu);
    splash_ellipse(dst, stride, 790, 570, 55, 65, 0xffffffffu);
    splash_ellipse(dst, stride, 655, 580, 20, 26, 0xff0a0d12u);
    splash_ellipse(dst, stride, 785, 580, 20, 26, 0xff0a0d12u);
    splash_ellipse(dst, stride, 720, 640, 55, 30, 0xff23a6f5u);
    splash_ellipse(dst, stride, 640, 990, 70, 35, 0xff23a6f5u);
    splash_ellipse(dst, stride, 800, 990, 70, 35, 0xff23a6f5u);

    /* Animated progress bar. */
    splash_rect(dst, stride, 520, 1120, 920, 1142, 0xffd8cec7u);
    splash_rect(dst, stride, 520, 1120, 520 + 80 + phase, 1142,
                0xffff9e4au);
}

/* True when the guest framebuffer has more than a stray cursor pixel. */
static int splash_frame_has_content(const uint8_t *base, int width, int height,
                                    int stride)
{
    int x, y, nz = 0, samples = 0;

    for (y = 0; y < height; y += 8) {
        const uint8_t *row = base + (size_t)y * stride;
        for (x = 0; x < width; x += 8) {
            const uint8_t *p = row + (size_t)x * 4;
            if (p[0] || p[1] || p[2])
                nz++;
            samples++;
        }
    }
    return nz > samples / 200;
}

#endif
