#include "common.h"

s32 DIntr(void);
s32 iGetTimerUsedUnusedCounters(u32 *used_counters, u32 *unused_counters);
s32 func_0043FBF0(void);

s32 GetTimerUsedUnusedCounters(u32 *used_counters, u32 *unused_counters) {
    s32 intr = DIntr();
    s32 ret = iGetTimerUsedUnusedCounters(used_counters, unused_counters);
    if (intr) {
        func_0043FBF0();
    }
    return ret;
}
