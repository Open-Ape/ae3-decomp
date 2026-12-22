#include "common.h"
#include "m2c_macros.h"

s32 func_00400E50(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x60) = (s32) (M2C_FIELD(arg0, s32 *, 0x60) + 8);
    return 0;
}
