/* a11screencap.c - capture the QNX display to a PPM file.
 *
 * Used only for verification of the A11 player's visible output.  Run with
 * WM context (root or the screencapture service uid), then convert the PPM
 * on the host.
 */
#include <screen/screen.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

int main(int argc, char **argv)
{
    const char *out = argc > 1 ? argv[1] : "/accounts/devuser/a11shot.ppm";
    screen_context_t ctx = 0;
    screen_display_t *displays = 0;
    screen_display_t disp = 0;
    screen_pixmap_t pix = 0;
    screen_buffer_t buf = 0;
    int nd = 0, size[2] = { 0, 0 };
    int fmt = SCREEN_FORMAT_RGBA8888;
    int usage = SCREEN_USAGE_READ | SCREEN_USAGE_WRITE;
    void *ptr = 0;
    int stride = 0;
    int rc, x, y;
    FILE *f;

    rc = screen_create_context(&ctx, SCREEN_WINDOW_MANAGER_CONTEXT);
    if (rc != 0) {
        fprintf(stderr, "ctx rc=%d errno=%d (%s)\n", rc, errno,
                strerror(errno));
        return 1;
    }
    rc = screen_get_context_property_iv(ctx, SCREEN_PROPERTY_DISPLAY_COUNT,
                                        &nd);
    fprintf(stderr, "display count rc=%d n=%d\n", rc, nd);
    if (rc != 0 || nd <= 0)
        return 2;
    displays = calloc((size_t)nd, sizeof(*displays));
    if (!displays)
        return 2;
    rc = screen_get_context_property_pv(ctx, SCREEN_PROPERTY_DISPLAYS,
                                        (void **)displays);
    fprintf(stderr, "displays rc=%d first=%p\n", rc, (void *)displays[0]);
    if (rc != 0)
        return 3;
    disp = displays[0];
    rc = screen_get_display_property_iv(disp, SCREEN_PROPERTY_SIZE, size);
    fprintf(stderr, "size rc=%d %dx%d\n", rc, size[0], size[1]);
    if (rc != 0 || size[0] <= 0 || size[1] <= 0)
        return 4;

    rc = screen_create_pixmap(&pix, ctx);
    fprintf(stderr, "pixmap rc=%d\n", rc);
    if (rc != 0)
        return 5;
    screen_set_pixmap_property_iv(pix, SCREEN_PROPERTY_FORMAT, &fmt);
    screen_set_pixmap_property_iv(pix, SCREEN_PROPERTY_BUFFER_SIZE, size);
    screen_set_pixmap_property_iv(pix, SCREEN_PROPERTY_USAGE, &usage);
    rc = screen_create_pixmap_buffer(pix);
    fprintf(stderr, "pixmap buffer rc=%d errno=%d\n", rc, errno);
    if (rc != 0)
        return 6;
    rc = screen_get_pixmap_property_pv(pix, SCREEN_PROPERTY_RENDER_BUFFERS,
                                       (void **)&buf);
    fprintf(stderr, "render buffer rc=%d buf=%p\n", rc, (void *)buf);
    if (rc != 0 || !buf)
        return 7;
    rc = screen_get_buffer_property_pv(buf, SCREEN_PROPERTY_POINTER, &ptr);
    screen_get_buffer_property_iv(buf, SCREEN_PROPERTY_STRIDE, &stride);
    fprintf(stderr, "pointer rc=%d ptr=%p stride=%d\n", rc, ptr, stride);
    if (rc != 0 || !ptr || stride <= 0)
        return 8;

    rc = screen_read_display(disp, buf, 0, 0, 0);
    fprintf(stderr, "read display rc=%d errno=%d (%s)\n", rc, errno,
            strerror(errno));
    if (rc != 0)
        return 9;

    f = fopen(out, "wb");
    if (!f) {
        fprintf(stderr, "open %s failed errno=%d\n", out, errno);
        return 10;
    }
    fprintf(f, "P6\n%d %d\n255\n", size[0], size[1]);
    for (y = 0; y < size[1]; y++) {
        const unsigned char *row =
            (const unsigned char *)ptr + (size_t)y * (size_t)stride;
        for (x = 0; x < size[0]; x++) {
            unsigned char rgb[3];
            rgb[0] = row[x * 4 + 0];
            rgb[1] = row[x * 4 + 1];
            rgb[2] = row[x * 4 + 2];
            fwrite(rgb, 1, 3, f);
        }
    }
    fclose(f);
    fprintf(stderr, "wrote %s\n", out);
    return 0;
}
