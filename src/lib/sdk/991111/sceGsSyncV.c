#include "common.h"

/* libgraph: wait for the next vertical blank and return the current field (interlaced) or 1. */

typedef struct {
    s16 sceGsInterMode;
    s16 sceGsOutMode;
    s16 sceGsFFMode;
    s16 sceGsVersion;
    s32 (*sceGsVSCfunc)(s32);
} sceGsGParam;

sceGsGParam *sceGsGetGParam(void);
s32 VSync(void);
s64 VSync2(void);

#define GS_CSR ((volatile u64 *)0x12001000)

s32 sceGsSyncV(s32 mode) {
    sceGsGParam *gp = sceGsGetGParam();

    if (gp->sceGsVSCfunc == 0) {
        VSync();
        if (gp->sceGsInterMode == 1) {
            return (*GS_CSR >> 13) & 1;
        }
    } else {
        s64 field = (VSync2() >> 13) & 1;
        if (gp->sceGsInterMode == 1) {
            return field;
        }
    }
    return 1;
}
