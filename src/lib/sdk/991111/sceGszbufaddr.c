#include "common.h"

typedef struct {
    s16 sceGsInterMode;
    s16 sceGsOutMode;
    s16 sceGsFFMode;
    s16 sceGsVersion;
    s32 (*sceGsVSCfunc)(s32);
    s32 sceGsVSCid;
} __attribute__((aligned(16))) sceGsGParam;

extern sceGsGParam *sceGsGetGParam(void);

s16 sceGszbufaddr(s16 psm, s16 w, s16 h)
{
    sceGsGParam *p;
    s32 bw, bh;

    p = sceGsGetGParam();
    bw = (w + 63) / 64;
    if (psm & 2) {
        bh = (h + 63) / 64;
    } else {
        bh = (h + 31) / 32;
    }
    if (p->sceGsInterMode == 1 && p->sceGsFFMode == 0) {
        return bw * bh;
    }
    return bw * bh * 2;
}
