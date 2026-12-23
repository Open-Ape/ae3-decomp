#include "common.h"
#include "m2c_macros.h"

M2C_UNK Deci2Call();

void sceDeci2Close(s32 arg0) {
    s32 sp0 = arg0;
    Deci2Call(2, &sp0);
}
