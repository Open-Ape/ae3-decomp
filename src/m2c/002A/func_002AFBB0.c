#include "common.h"
#include "m2c_macros.h"

void func_002AFBB0(s32 arg0, s32 arg1) {
    M2C_FIELD(arg0, s8 *, 0x31) = (s8) arg1;
    M2C_FIELD(arg0, s8 *, 0x30) = 1;
}
