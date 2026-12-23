#include "common.h"
#include "m2c_macros.h"
s32 func_0037A8AC();

void CannonEntity_onTouch(void *arg0, s32 arg1, s32 arg2, s32 arg3)
{
    u32 temp_s0;

    if (func_0037A8AC(arg1) != 0) {
        temp_s0 = arg3 - 0x64;
        if (temp_s0 < 6U) {
            M2C_FIELD(arg0, u32 *, 0x9E0) = temp_s0;
        }
        M2C_FIELD(arg0, s8 *, 0x484) = 1;
    }
}
