#include "common.h"

s32 DIntr(void);
s32 EIntr(void);
s32 iStartTimerCounter(s32);
s32 EIntr(void);
u64 iGetTimerBaseTime(s32);



u64 GetTimerBaseTime(s32 id) {
    s32 intr;
    u64 ret;

    intr = DIntr();
    ret = iGetTimerBaseTime(id);
    if (intr) {
        EIntr();
    }
    return ret;
}
