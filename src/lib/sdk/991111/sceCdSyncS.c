#include "common.h"

extern s32 D_0069A510;
extern char D_00721998[];
extern s32 D_0069C080;

void scePrintf(const char *fmt, ...);
s32 sceSifCheckStatRpc(void *);
s32 DelayThread(s32);

s32 sceCdSyncS(s32 mode)
{
    if (mode == 0) {
        if (D_0069A510 > 0)
            scePrintf(D_00721998);
        while (sceSifCheckStatRpc(&D_0069C080))
            DelayThread(4000);
        return 0;
    }
    return sceSifCheckStatRpc(&D_0069C080);
}
