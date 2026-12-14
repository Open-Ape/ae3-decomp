#include "common.h"

extern s32 D_00698E48;
s32 func_0036F508(void *rng, s32 min, s32 max);

/* Weighted pick: draws a number in [1, sum of weights] and returns the index of the weight that covers it. */
s32 func_00105B30(s32 *arg0, s32 arg1) {
    s32 r;
    s32 sum;
    s32 i;
    s32 j;

    sum = 0;
    for (j = 0; j < arg1; j++) {
        sum += arg0[j];
    }
    r = func_0036F508(&D_00698E48, 0, sum) + 1;
    for (i = 0; i < arg1; i++) {
        r -= arg0[i];
        if (r <= 0) {
            return i;
        }
    }
    return -1;
}
