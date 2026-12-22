#include "common.h"
#include "m2c_macros.h"

s32 func_002E4E1C(void *arg0, s32 arg1) {
    return ((u32) M2C_FIELD(arg0, u32 *, 0x6E0) >> arg1) & 1;
}
