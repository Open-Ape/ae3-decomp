#include "common.h"
#include "m2c_macros.h"

s128 func_00196F14(void *arg0) {
    return M2C_FIELD(*(s32 *)((M2C_FIELD(arg0, s32 *, 8) * 4) + M2C_FIELD(M2C_FIELD(arg0, void **, 4), s32 *, 0x87C)), s128 *, 0x20);
}
