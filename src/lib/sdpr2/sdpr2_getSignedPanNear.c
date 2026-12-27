#include "common.h"

s32 sdpr2_nearestAngle(s32 a0, s32 a1);
void sdpr2_computePan(s32 a0, s32 a1, s32 *a2, s32 *a3, s32 *a4, s32 *a5);

void sdpr2_getSignedPanNear(s32 arg0, s32 arg1, s32 *arg2, s32 *arg3) {
    s32 x;
    s32 y;

    sdpr2_computePan(0x80, sdpr2_nearestAngle(arg0 % 360, arg1), arg2, arg3, &x, &y);
    *arg2 *= x;
    *arg3 *= y;
}
