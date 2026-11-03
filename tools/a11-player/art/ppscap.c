/* ppscap.c - ask the BB10 screencapture PPS service for a screen photo.
 *
 * Usage: ppscap <output.png> [format] [key] [mode]
 *   key:  "cmd" (default) or "command"
 *   mode: flat (default), json, obj
 */
#include <fcntl.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/pps.h>

int main(int argc, char **argv)
{
    const char *path = "/pps/services/multimedia/screencapture/control";
    const char *file = (argc > 1) ? argv[1]
                                  : "/accounts/devuser/a11art/qnxscreen.png";
    const char *fmt = (argc > 2) ? argv[2] : "png";
    const char *key = (argc > 3) ? argv[3] : "cmd";
    const char *mode = (argc > 4) ? argv[4] : "flat";
    pps_encoder_t enc;
    const char *buf;
    int len, fd, rc;

    pps_encoder_initialize(&enc, strcmp(mode, "json") == 0);
    if (strcmp(mode, "obj") == 0) {
        if (pps_encoder_start_object(&enc, "@control") != PPS_ENCODER_OK) {
            fprintf(stderr, "start_object failed\n");
            return 1;
        }
    }
    pps_encoder_add_string(&enc, key, "screenPhotoSave");
    if (file && file[0])
        pps_encoder_add_string(&enc, "filename", file);
    if (fmt && fmt[0])
        pps_encoder_add_string(&enc, "format", fmt);

    len = pps_encoder_length(&enc);
    buf = pps_encoder_buffer(&enc);
    if (!buf || len <= 0) {
        fprintf(stderr, "encoder empty\n");
        return 1;
    }
    fprintf(stderr, "mode=%s key=%s len=%d msg=%.200s\n", mode, key, len, buf);
    fd = open(path, O_WRONLY);
    if (fd < 0) {
        perror("open screencapture control");
        return 1;
    }
    rc = (int)write(fd, buf, (size_t)len);
    close(fd);
    pps_encoder_cleanup(&enc);
    printf("sent %d/%d bytes\n", rc, len);
    return (rc == len) ? 0 : 1;
}
