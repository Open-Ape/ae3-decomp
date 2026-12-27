#include "common.h"
#include "m2c_macros.h"

extern s32 D_006468D0[];

/* Finds the star sign of a date, 0 to 11 from Aries to Pisces, or -1 if the month is not valid. */
s32 FortuneReading_getStarSign(s32 arg0, s32 *arg1) {
    s32 i = arg1[1];
    s32 *p;
    s32 v = -1;

    if ((u32)(i - 1) < 12U) {
        p = &D_006468D0[i * 2];
        if (p[-2] >= arg1[2]) {
            v = p[-1];
        } else {
            v = p[1];
        }
    }
    return v;
}
