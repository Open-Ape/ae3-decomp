#include "common.h"

s32 D_0072C608;
s32 D_0072C680;



s32 Sg2Slot_setOutputMode(s32 arg0) {
    s32 old = D_0072C680;
    D_0072C680 = arg0;
    return old;
}
