#include "common.h"

s32 D_0072C604;

s32 sg2_setTickCount(s32 arg0) {
    s32 old = D_0072C604;
    D_0072C604 = arg0;
    return old;
}
