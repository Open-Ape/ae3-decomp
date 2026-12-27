#include "common.h"

/* Number of monkeys of the wanted kinds that are still free. */
s32 MonkeyCounts_getRemaining(void *arg0, s32 arg1) {
    s32 temp_s0;

    temp_s0 = MonkeyCounts_getTotal(arg0, arg1);
    return temp_s0 - MonkeyCounts_getCaught(arg0, arg1);
}
