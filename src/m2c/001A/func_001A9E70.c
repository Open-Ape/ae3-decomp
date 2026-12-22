#include "common.h"
#include "m2c_macros.h"

s32 func_001A9E70(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x7A4) = (s32) (M2C_FIELD(arg0, s32 *, 0x34) + 0x1A0);
    return 0;
}
