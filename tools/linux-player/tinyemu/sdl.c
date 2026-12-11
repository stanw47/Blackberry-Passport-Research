/*
 * QNX framebuffer backend for TinyEMU (replaces the SDL driver).
 *
 * The guest's simple-framebuffer is plain RAM.  This backend copies the
 * dirty rectangles into a shared-memory file, /dev/shmem/linuxfb, with a
 * small header.  A native BB10 player maps that file and blits it into its
 * QNX Screen window.  Input is not wired here yet; the console still uses
 * stdio, which is enough for the boot/display gate.
 */
#include <stdlib.h>
#include <stdio.h>
#include <stdarg.h>
#include <string.h>
#include <inttypes.h>
#include <assert.h>
#include <fcntl.h>
#include <errno.h>
#include <unistd.h>
#include <sys/mman.h>
#include <sys/stat.h>

#include "cutils.h"
#include "virtio.h"
#include "machine.h"

#define QNXFB_PATH "/dev/shmem/linuxfb"
#define QNXFB_MAGIC 0x4c464258u /* "XFLB" */

typedef struct {
    uint32_t magic;
    uint32_t width;
    uint32_t height;
    uint32_t stride;
    volatile uint32_t seq;
    uint32_t reserved;
} QNXFBHeader;

static int fb_fd = -1;
static uint8_t *fb_map;
static size_t fb_map_size;
static QNXFBHeader *fb_hdr;
static int screen_width, screen_height;

static void qnxfb_update(FBDevice *fb_dev, void *opaque,
                         int x, int y, int w, int h)
{
    uint8_t *dst;
    int row;

    if (!fb_map || w <= 0 || h <= 0)
        return;
    dst = fb_map + sizeof(QNXFBHeader) + (size_t)y * fb_dev->stride + (size_t)x * 4;
    for (row = 0; row < h; row++) {
        memcpy(dst, fb_dev->fb_data + (size_t)(y + row) * fb_dev->stride + (size_t)x * 4,
               (size_t)w * 4);
        dst += fb_dev->stride;
    }
    fb_hdr->seq++;
}

void sdl_refresh(VirtMachine *m)
{
    if (!m->fb_dev)
        return;
    m->fb_dev->refresh(m->fb_dev, qnxfb_update, NULL);
}

void sdl_init(int width, int height)
{
    int rc;

    screen_width = width;
    screen_height = height;
    fb_map_size = sizeof(QNXFBHeader) + (size_t)width * height * 4;

    fb_fd = open(QNXFB_PATH, O_RDWR | O_CREAT | O_TRUNC, 0666);
    if (fb_fd < 0) {
        fprintf(stderr, "qnxfb: cannot open %s: %s\n", QNXFB_PATH, strerror(errno));
        exit(1);
    }
    rc = ftruncate(fb_fd, (off_t)fb_map_size);
    if (rc < 0) {
        fprintf(stderr, "qnxfb: ftruncate failed: %s\n", strerror(errno));
        exit(1);
    }
    fb_map = mmap(NULL, fb_map_size, PROT_READ | PROT_WRITE, MAP_SHARED, fb_fd, 0);
    if (fb_map == MAP_FAILED) {
        fprintf(stderr, "qnxfb: mmap failed: %s\n", strerror(errno));
        exit(1);
    }
    fchmod(fb_fd, 0666);

    fb_hdr = (QNXFBHeader *)fb_map;
    fb_hdr->magic = QNXFB_MAGIC;
    fb_hdr->width = width;
    fb_hdr->height = height;
    fb_hdr->stride = width * 4;
    fb_hdr->seq = 0;
    fb_hdr->reserved = 0;
}
