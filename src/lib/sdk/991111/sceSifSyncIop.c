#include "common.h"

u32 sceSifGetReg(u32 reg);
s32 sceResetttyinit(void);
s32 sceSifExecNotifyHandler(s32 a, s32 b);

s32 sceSifSyncIop(void) {
    if (sceSifGetReg(4) & 0x40000) {
        sceResetttyinit();
        sceSifExecNotifyHandler(1, 1);
        sceSifExecNotifyHandler(0, 1);
        return 1;
    }
    return 0;
}
