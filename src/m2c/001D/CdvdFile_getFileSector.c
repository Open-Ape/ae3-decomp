#include "common.h"

extern s32 vfi_openFile(void *, char *);
extern s32 vfi_getFilePosition(s32, s32, s32 *, s32 *);

typedef struct {
    s32 fd;
    s32 pad[2];
    s32 base;
} S_001D92FC;

/* Sector on the disc where a file of the archive begins, 0 if there is no such file; used at the start for the file
 * debug.sdb. */
s32 CdvdFile_getFileSector(S_001D92FC *s, char *arg1)
{
    s32 buf[2];
    s32 r = vfi_openFile(s->fd, arg1);

    if (r < 0)
        return 0;
    if (vfi_getFilePosition(s->fd, r, &buf[0], &buf[1]) != 0)
        return 0;
    return s->base + buf[0];
}
