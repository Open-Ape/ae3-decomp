#include "common.h"
#include "m2c_macros.h"

s32 func_002BD32C(s32);

s128 func_002BD1B4(s32 object)
{
    return M2C_FIELD((void *)func_002BD32C(object), s128 *, 0x30);
}
