#include "common.h"
#include "m2c_macros.h"
#include "mmi.h"
s32 func_00362178();

void func_00237DF0(void *arg0, void *arg1)
{
    s32 var_t7;

    if (M2C_FIELD(arg0, s32 *, 0x20) == 0) {
        func_00362178(arg1);
        M2C_FIELD(arg0, s32 *, 0x20) = 8;
    } else {
        var_t7 = 0;
        if (EQ128_ZERO((s128)M2C_FIELD(arg0, s128 *, 0)) != 0) {
            var_t7 = (EQ128_ZERO((s128)M2C_FIELD(arg0, s128 *, 0x10)) != 0);
        }
        if ((var_t7 & 255) != 0) {
            M2C_FIELD(arg0, s128 *, 0) = (s128)M2C_FIELD(arg1, s128 *, 0);
            M2C_FIELD(arg0, s128 *, 0x10) = (s128)M2C_FIELD(arg1, s128 *, 0x10);
        }
    }
}
