#include "common.h"

typedef struct {
    s16 inter;
    s16 omode;
    s16 ffmode;
    u16 version;
    s32 x8;
    s32 xC;
} GParam;

GParam *sceGsGetGParam(void);
u64 GsPutIMR(u64);
s32 DisableIntc(s32);
s32 RemoveIntcHandler(s32, s32);
s32 SetGsCrt(s32, s32, s32);

#define GS_CSR ((volatile u64 *)0x12001000)

void sceGsResetGraph(s16 mode, s16 inter, s16 omode, s16 ffmode)
{
    GParam *p;

    switch (mode) {
    case 0:
        p = sceGsGetGParam();
        *GS_CSR = 0x200;
        p->inter = inter;
        p->omode = omode;
        p->version = (u16)((*GS_CSR >> 16) & 0xff);
        GsPutIMR(0xff00);
        p->ffmode = ffmode != 0;
        if (p->x8) {
            DisableIntc(2);
            RemoveIntcHandler(2, p->xC);
            p->x8 = 0;
            p->xC = 0;
        }
        SetGsCrt(inter & 1, omode & 0xff, ffmode & 1);
        break;
    case 1:
        *GS_CSR = 0x100;
        break;
    case 5:
        p = sceGsGetGParam();
        p->ffmode = ffmode != 0;
        p->inter = inter;
        p->omode = omode;
        p->version = (u16)((*GS_CSR >> 16) & 0xff);
        SetGsCrt(inter & 1, omode & 0xff, ffmode & 1);
        break;
    }
}
