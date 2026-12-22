#include "common.h"
#include "m2c_macros.h"

s32 func_003F6FF0(void *arg0) {
    return M2C_FIELD(arg0, s32 *, 0x2D8) + ((u32) M2C_FIELD(arg0, u32 *, 0x248) >> 0xB);
}
