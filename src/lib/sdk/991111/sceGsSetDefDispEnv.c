#include "common.h"

/* libgraph (EE GCC 2.9-991111, -O2 -G0) */

typedef struct {
    short sceGsInterMode;
    short sceGsOutMode;
    short sceGsFFMode;
    short sceGsVersion;
} sceGsGParam;

typedef struct {
    u64 pmode;
    u64 smode2;
    u64 dispfb;
    u64 display;
    u64 bgcolor;
} sceGsDispEnv;

sceGsGParam *sceGsGetGParam(void);
int checkModelVersion(void);
int _GetGsDxDyOffset(int mode, int *dx, int *dy, int *dw, int *dh);
void scePrintf(const char *fmt, ...); /* printf */
extern char D_00727FA0[];

/* horizontal magnification: smallest factor that fills 2560 VCK */
#define MAGH(w) (((w) + 2559) / (w))

/* DISPLAY register (DX, DY, MAGH, DW, DH); the term order is what the retail code needs */
#define SET_DISPLAY(dxv, dyv, magh, dw, dh) \
    (((u64)(magh) << 23) | ((u64)(dh) << 44) | ((u64)(dxv)) | ((dyv) << 12) | ((u64)(dw) << 32))

void sceGsSetDefDispEnv(sceGsDispEnv *disp, short psm, short w, short h, short dx, short dy)
{
    sceGsGParam *gp;
    int off[4];

    gp = sceGsGetGParam();
    if (gp->sceGsOutMode != 2 && gp->sceGsOutMode != 3 && checkModelVersion()) {
        _GetGsDxDyOffset(gp->sceGsOutMode, &off[0], &off[1], &off[2], &off[3]);
    } else {
        off[3] = 0;
        off[2] = 0;
        off[1] = 0;
        off[0] = 0;
    }

    disp->pmode = 0x66;
    if (gp->sceGsInterMode) {
        if (gp->sceGsFFMode) {
            disp->smode2 = 3;
        } else {
            disp->smode2 = 1;
        }
    } else {
        disp->smode2 = 2;
    }
    disp->dispfb = ((u64)(psm & 0xF) << 15) | ((u64)(((w + 63) >> 6) & 0x3F) << 9);

    if (gp->sceGsOutMode == 2) {
        if (gp->sceGsInterMode == 1) {
            disp->display = SET_DISPLAY(((u64)(dx * MAGH(w)) + 636 + off[0]) & 0xFFF,
                                        (dy + off[1] + 50) & 0xFFF, MAGH(w) - 1, MAGH(w) * w - 1,
                                        (gp->sceGsFFMode ? h * 2 : h) - 1);
        } else {
            disp->display = SET_DISPLAY(((u64)(dx * MAGH(w)) + 636 + off[0]) & 0xFFF,
                                        (dy + off[1] + 25) & 0xFFF, MAGH(w) - 1, MAGH(w) * w - 1, h - 1);
        }
    } else if (gp->sceGsOutMode == 3) {
        if (gp->sceGsInterMode == 1) {
            disp->display = SET_DISPLAY(((u64)(dx * MAGH(w)) + 656 + off[0]) & 0xFFF,
                                        (dy + off[1] + 72) & 0xFFF, MAGH(w) - 1, MAGH(w) * w - 1,
                                        (gp->sceGsFFMode ? h * 2 : h) - 1);
        } else {
            disp->display = SET_DISPLAY(((u64)(dx * MAGH(w)) + 656 + off[0]) & 0xFFF,
                                        (dy + off[1] + 36) & 0xFFF, MAGH(w) - 1, MAGH(w) * w - 1, h - 1);
        }
    } else if (gp->sceGsOutMode == 0x50) {
        disp->display = SET_DISPLAY(((u64)(((720 - w) / 2) * 2) + off[0] + 232 + dx * 2) & 0xFFF,
                                    (dy + off[1] + 35) & 0xFFF, 1, w * 2 - 1, h - 1);
    } else {
        scePrintf(D_00727FA0);
    }
    disp->bgcolor = 0;
}
