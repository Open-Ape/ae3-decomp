#include "common.h"
#include "m2c_macros.h"

M2C_UNK Deci2Call();

void sceDeci2ExUnLock(s32 arg0) {
    s32 sp = arg0;
    Deci2Call(-9, &sp);
}
