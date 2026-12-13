#include "common.h"
#include "m2c_macros.h"

s32 func_0025F478(void **arg0, s32 arg1, s32 arg2)
{
    return M2C_FIELD(M2C_FIELD(*(s32 *)((arg1 * 4) + M2C_FIELD(*arg0, s32 *, 0x14)), void **, 4), s32 *, 0x2C) +
           (arg2 * 0x30) + 0x10;
}
