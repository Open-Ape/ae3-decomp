#include "common.h"

void sdpr2_computePan(s32, s32, s32 *, s32 *, s32 *, s32 *);

void sdpr2_getSignedPan(s32 arg0, s32 *arg1, s32 *arg2) {
    s32 a;
    s32 b;

    sdpr2_computePan(0x80, arg0, arg1, arg2, &a, &b);
    *arg1 *= a;
    *arg2 *= b;
}
