#include <screen/screen.h>
#include <errno.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

int main(void)
{
    screen_context_t ctx = 0;
    screen_window_t win = 0;
    screen_buffer_t buf = 0;
    void *ptr = 0;
    int size[2] = {1280, 720};
    int format = SCREEN_FORMAT_RGBA8888;
    int usage = SCREEN_USAGE_WRITE | SCREEN_USAGE_READ;
    int stride = 0;
    int rect[4] = {0, 0, 1280, 720};
    int rc, y, x;

    rc = screen_create_context(&ctx, SCREEN_APPLICATION_CONTEXT);
    printf("screen_create_context rc=%d errno=%d\n", rc, errno);
    if (rc != 0)
        return 1;

    rc = screen_create_window(&win, ctx);
    printf("screen_create_window rc=%d errno=%d\n", rc, errno);
    if (rc != 0)
        return 2;

    rc = screen_set_window_property_iv(win, SCREEN_PROPERTY_SIZE, size);
    printf("set SIZE rc=%d errno=%d\n", rc, errno);
    rc = screen_set_window_property_iv(win, SCREEN_PROPERTY_FORMAT, &format);
    printf("set FORMAT rc=%d errno=%d\n", rc, errno);
    rc = screen_set_window_property_iv(win, SCREEN_PROPERTY_USAGE, &usage);
    printf("set USAGE rc=%d errno=%d\n", rc, errno);

    rc = screen_create_window_buffers(win, 2);
    printf("create buffers rc=%d errno=%d\n", rc, errno);
    if (rc != 0)
        return 3;

    rc = screen_get_window_property_pv(win, SCREEN_PROPERTY_RENDER_BUFFERS,
                                       (void **)&buf);
    printf("get render buffer rc=%d buf=%p errno=%d\n", rc, buf, errno);
    if (rc != 0 || !buf)
        return 4;

    rc = screen_get_buffer_property_pv(buf, SCREEN_PROPERTY_POINTER, &ptr);
    printf("get pointer rc=%d ptr=%p errno=%d\n", rc, ptr, errno);
    rc = screen_get_buffer_property_iv(buf, SCREEN_PROPERTY_STRIDE, &stride);
    printf("get stride rc=%d stride=%d errno=%d\n", rc, stride, errno);
    if (!ptr || stride <= 0)
        return 5;

    for (y = 0; y < 720; y++) {
        uint32_t *row = (uint32_t *)((char *)ptr + (size_t)y * stride);
        for (x = 0; x < 1280; x++)
            row[x] = 0xFFFFFFFFu;
    }
    rc = screen_post_window(win, buf, 1, rect, 0);
    printf("screen_post_window rc=%d errno=%d\n", rc, errno);
    sleep(5);
    screen_destroy_window(win);
    screen_destroy_context(ctx);
    printf("SCREENTEST done\n");
    return 0;
}
