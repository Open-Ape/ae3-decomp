#include "common.h"

/* File info filled by the lookup: mode 0x2000 = regular file, size in bytes. */
typedef struct {
    s32 mode;
    s32 pad;
    s32 size;
    s32 rest[13];
} Info;

s32 vfi_openFile(void *, s32);
s32 vfi_getFilePosition(void *, s32, s32 *, s32 *);
void *memset(void *, s32, u32);

/* Tells the size in bytes of a file of the archive; the result is 0, or -2 if there is no such file. */
s32 CdvdFile_getInfo(void **arg0, s32 *result, s32 name, Info *info) {
    s32 off;
    s32 size;
    s32 *po = &off;
    s32 *ps = &size;
    s32 ret;

    *result = vfi_openFile(*arg0, name);
    if (*result < 0) {
        *result = -2;
        return 1;
    }
    ret = vfi_getFilePosition(*arg0, *result, po, ps);
    *result = ret ? -2 : 0;
    memset(info, 0, sizeof(Info));
    if (*result < 0) {
        return 1;
    }
    info->mode = 0x2000;
    info->size = size;
    return 1;
}
