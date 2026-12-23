#include "common.h"

s32 DIntr(void);
s32 EIntr(void);
s32 iSetTimerHandler(s32 id, u32 schedule, u64 (*handler)(s32, u64, u64, void *, void *), void *arg);

s32 SetTimerHandler(s32 id, u32 schedule, u64 (*handler)(s32, u64, u64, void *, void *), void *arg)
{
    s32 oldIntr = DIntr();
    s32 ret = iSetTimerHandler(id, schedule, handler, arg);
    if (oldIntr) {
        EIntr();
    }
    return ret;
}
