#include "common.h"

extern char D_00727F90[];
s32 sceOpen(const char *, s32, ...);
s32 sceRead(s32, void *, s32);
s32 sceClose(s32);
s32 atoi(const char *);

s32 checkModelVersion(void)
{
    char buf[256];
    s32 fd;
    u32 i;
    char *p;

    fd = sceOpen(D_00727F90, 1);
    if (fd < 0) {
        return -1;
    }

    for (i = 0, p = buf; i < 256; i++) {
        sceRead(fd, p, 1);
        if (*p++ == 0) {
            break;
        }
    }
    sceClose(fd);
    return atoi(&buf[i - 9]) > 20010608;
}
