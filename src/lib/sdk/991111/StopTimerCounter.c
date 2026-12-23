#include "common.h"

s32 DIntr(void);
s32 EIntr(void);
s32 iStartTimerCounter(s32);
s32 EIntr(void);
s32 iStopTimerCounter(s32);



s32 StopTimerCounter(s32 id) {
    s32 intr;
    s32 ret;

    intr = DIntr();
    ret = iStopTimerCounter(id);
    if (intr) {
        EIntr();
    }
    return ret;
}
