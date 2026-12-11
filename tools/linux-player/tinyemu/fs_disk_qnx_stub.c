/*
 * QNX port: 9P disk filesystem is not yet ported (dirent/stat/utimensat
 * differences).  Keep the symbol so the emulator links; configuring an fsN
 * device reports a clear error instead of failing the build.
 */
#include <stdio.h>
#include <stdint.h>
#include <stddef.h>
#include "fs.h"

FSDevice *fs_disk_init(const char *root_path)
{
    fprintf(stderr, "fs_disk: 9P disk filesystem is not supported in this QNX build yet\n");
    return NULL;
}
