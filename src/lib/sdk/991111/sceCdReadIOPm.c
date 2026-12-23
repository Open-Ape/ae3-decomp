#include "common.h"

typedef struct {
    u8 trycount;
    u8 spindlctrl;
    u8 datapattern;
    u8 pad;
} sceCdRMode;

typedef struct {
    u32 lbn;
    u32 sectors;
    void *buf;
    sceCdRMode mode;
    void *eeaddr1;
    void *eeaddr2;
} CdReadArg;

extern u32 D_0069A538;
extern CdReadArg D_0069A600;
extern u8 D_0069B600[];
extern u8 D_0069B6C0[];
extern u8 D_0069B6D0[];
extern volatile s32 D_0069A560;
extern volatile s32 D_0069A534;
extern s32 D_0069A528;
extern s32 D_0069A510;
extern char D_00721AA8[];

s32 sceCdNcmdDiskReady(void);
s32 _sceCd_ncmd_prechk(s32);
void sceSifWriteBackDCache(void *, s32);
s32 sceSifCallRpc(void *, s32, s32, void *, s32, void *, s32, void (*)(void *), volatile void *);
void _sceCd_cd_callback(void *);
s32 SignalSema(s32);
void scePrintf(const char *, ...);

s32 sceCdReadIOPm(u32 lbn, u32 sectors, void *buf, sceCdRMode *mode)
{
    CdReadArg *p = &D_0069A600;

    if (!(D_0069A538 & 1)) {
        if (sceCdNcmdDiskReady() == 6) {
            return 0;
        }
    }
    if (_sceCd_ncmd_prechk(5) == 0) {
        return 0;
    }
    p->lbn = lbn;
    p->sectors = sectors;
    p->buf = buf;
    p->mode.trycount = mode->trycount;
    p->mode.spindlctrl = mode->spindlctrl;
    p->mode.datapattern = mode->datapattern;
    p->eeaddr1 = D_0069B600;
    p->eeaddr2 = D_0069B6C0;
    sceSifWriteBackDCache(p, 0x18);
    D_0069A560 = 1;
    D_0069A534 = 1;
    if (sceSifCallRpc(D_0069B6D0, 0xD, 1, p, 0x18, 0, 0, _sceCd_cd_callback, &D_0069A560) < 0) {
        s32 *sema = &D_0069A528;

        D_0069A560 = 0;
        D_0069A534 = 0;
        do {
            SignalSema(*sema);
        } while (0);
        return 0;
    }
    if (D_0069A510 > 0) {
        scePrintf(D_00721AA8);
    }
    return 1;
}
