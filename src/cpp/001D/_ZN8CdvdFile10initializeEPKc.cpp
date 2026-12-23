#include "common.h"

typedef struct {
    u32 lsn;
    u32 size;
    char name[16];
    u8 date[8];
    u32 flag;
} CdlFILE;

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
extern char D_006DB138[];
extern char D_006DB110[];

s32 sceCdSearchFile(CdlFILE *file, const char *name);
void *func_0036EDAC(s32 size, const char *file, const char *func);
s32 func_0036EDE8(void *p);
void FlushCache(s32 mode);
s32 func_001008E0(u8 *sector, s32 *count, s32 *other);
s32 sceSifFreeSysMemory(void *p);
s32 sceCdRead(u32 lsn, u32 sectors, void *buf, CdRMode *mode);
s32 sceCdReadIOPm(u32 lsn, u32 sectors, void *buf, CdRMode *mode);
s32 sceCdSync(s32 mode);
s32 sceCdGetError(void);
void *sceSifAllocSysMemory(s32 type, s32 size, void *addr);
s32 sceSifGetOtherData(void *rd, void *src, void *dest, s32 size, s32 mode);

}
extern "C" bool _ZN8CdvdFile10initializeEPKc(CdvdFile *self, const char *name)
{
    CdlFILE file;
    CdRMode mode;
    u8 rd[0x20];
    s32 count;
    s32 other;

    while (!sceCdSearchFile(&file, name))
        ;
    self->lsn = file.lsn;
    self->sector = (u8 *)func_0036EDAC(0x800, D_006DB138, D_006DB110);
    FlushCache(0);
    mode.trycount = 0;
    mode.spindlctrl = 1;
    mode.datapattern = 0;
    do {
        while (!sceCdRead(self->lsn, 1, self->sector, &mode))
            ;
        sceCdSync(0);
    } while (sceCdGetError());
    if (func_001008E0(self->sector, &count, &other) == 0) {
        if ((self->iop = sceSifAllocSysMemory(0, count << 11, 0)) != 0) {
            do {
                while (!sceCdReadIOPm(self->lsn, count, self->iop, &mode))
                    ;
                sceCdSync(0);
            } while (sceCdGetError());
            if ((self->buf = (u8 *)func_0036EDAC(count << 11, D_006DB138, D_006DB110)) != 0)
                goto ok;
            sceSifFreeSysMemory(self->iop);
            self->iop = 0;
        }
    }
    func_0036EDE8(self->sector);
    self->sector = 0;
    return false;
ok:
    FlushCache(0);
    do {
    } while (sceSifGetOtherData(rd, self->iop, self->buf, count << 11, 0));
    return true;
}

extern "C" bool func_001D8D58(CdvdFile *self)
{
    if (self->iop)
        sceSifFreeSysMemory(self->iop);
    if (self->buf)
        func_0036EDE8(self->buf);
    if (self->sector)
        func_0036EDE8(self->sector);
    self->sector = 0;
    self->buf = 0;
    self->iop = 0;
    return true;
}
