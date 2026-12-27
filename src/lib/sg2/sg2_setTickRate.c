#include "common.h"

s32 D_0072C608;

s32 sg2_setTickRate(s32 arg0) {
    s32 old = D_0072C608;
    D_0072C608 = arg0;
    return old;
}
