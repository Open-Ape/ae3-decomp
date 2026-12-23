#include "common.h"

s32 DIntr(void);
s32 EIntr(void);
s32 iStartTimerCounter(s32);
s32 EIntr(void);
s32 iFreeTimerCounter(s32);



s32 FreeTimerCounter(s32 id) {
    s32 intr;
    s32 ret;

    intr = DIntr();
    ret = iFreeTimerCounter(id);
    if (intr) {
        EIntr();
    }
    return ret;
}
