#include "common.h"

s32 DIntr(void);
s32 iAllocTimerCounter(void);
s32 EIntr(void);

s32 AllocTimerCounter(void) {
    s32 intr = DIntr();
    s32 ret = iAllocTimerCounter();
    if (intr) {
        EIntr();
    }
    return ret;
}
