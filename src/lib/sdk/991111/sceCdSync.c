#include "common.h"

extern s32 D_0069A510;
extern s32 D_0069A534;
extern char D_00721988[];
extern u8 D_0069B6D0[];

void scePrintf(const char *fmt, ...);
s32 sceSifCheckStatRpc(void *cd);
s32 DelayThread(s32 usec);

s32 sceCdSync(s32 mode)
{
    if (mode == 0) {
        if (D_0069A510 > 0)
            scePrintf(D_00721988);
        while (D_0069A534 != 0 || sceSifCheckStatRpc(D_0069B6D0) != 0)
            DelayThread(4000);
        return 0;
    }
    if (D_0069A534 != 0 || sceSifCheckStatRpc(D_0069B6D0) != 0)
        return 1;
    return 0;
}
