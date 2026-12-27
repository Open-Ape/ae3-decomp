#include "common.h"

typedef struct {
    u8 trycount;
    u8 spindlctrl;
    u8 datapattern;
    u8 pad;
} CdRMode;

typedef struct {
    u8 *buf;
    u8 *sector;
    void *iop;
    u32 lsn;
} CdvdFile;

extern "C" {
s32 vfi_openFile(u8 *buf, const char *name);
s32 vfi_getFilePosition(u8 *buf, s32 idx, s32 *lsn, s32 *size);
void FlushCache(s32 mode);
s32 sceCdRead(u32 lsn, u32 sectors, void *buf, CdRMode *mode);
s32 sceCdReadIOPm(u32 lsn, u32 sectors, void *buf, CdRMode *mode);
s32 sceCdSync(s32 mode);
s32 sceCdGetError(void);
void *memcpy(void *d, const void *s, u32 n);
}

/* Reads the start of a file of the archive into the memory of either processor and waits for the disc; the result is
 * the size asked for, or -2. */
extern "C" bool CdvdFile_readFileTo(CdvdFile *self, s32 *result, const char *name, u8 *dst, s32 unused, u32 size, bool iop)
{
    s32 (*readFn)(u32, u32, void *, CdRMode *);
    CdRMode mode;
    s32 lsn;
    s32 fsize;
    s32 idx;
    u32 n;

    if (iop)
        readFn = sceCdReadIOPm;
    else
        readFn = sceCdRead;
    idx = vfi_openFile(self->buf, name);
    *result = idx;
    if (idx < 0) {
        *result = -2;
        return true;
    }
    *result = vfi_getFilePosition(self->buf, idx, &lsn, &fsize) == 0 ? (s32)size : -2;
    if (*result < 0)
        return true;
    FlushCache(0);
    mode.trycount = 0;
    mode.spindlctrl = 1;
    mode.datapattern = 0;
    if (size >= 0x800) {
        n = size >> 11;
        do {
            while (!readFn(self->lsn + lsn, n, dst, &mode))
                ;
            sceCdSync(0);
        } while (sceCdGetError());
        dst += n << 11;
        size &= 0x7FF;
        lsn += n;
    }
    if (iop)
        return true;
    if (size == 0)
        return true;
    do {
        while (!readFn(self->lsn + lsn, 1, self->sector, &mode))
            ;
        sceCdSync(0);
    } while (sceCdGetError());
    memcpy(dst, self->sector, size);
    return true;
}
