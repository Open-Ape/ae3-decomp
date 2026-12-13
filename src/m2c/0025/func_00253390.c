#include "common.h"
#include "m2c_macros.h"

s32 func_00253390(void **arg0, s32 arg1, s32 arg2)
{
    return M2C_FIELD(((arg2 * 0xC) + M2C_FIELD(*(s32 *)((arg1 * 4) + M2C_FIELD(*arg0, s32 *, 0x14)), s32 *, 4)),
                     s32 *, 0x28);
}
