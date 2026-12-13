#include "common.h"
#include "m2c_macros.h"
s32 func_00325E2C();
s32 func_00326030();
s32 func_0033CD88();
s32 func_00344E14();
void func_00348C24();

s32 func_005A6C6C(void *arg0)
{
    s32 temp_t7;
    s32 var_v0;
    void *temp_s0;
    void *temp_s1;

    temp_s1 = M2C_FIELD(arg0, void **, 0x20);
    if ((func_00344E14(temp_s1) != 0) ||
        (temp_t7 = M2C_FIELD(arg0, s32 *, 0x44) - 1, M2C_FIELD(arg0, s32 *, 0x44) = temp_t7, (temp_t7 == 0))) {
        func_00348C24(temp_s1 + 0x3D0, 3);
        return func_0033CD88(temp_s1, 8);
    }
    temp_s0 = M2C_FIELD(arg0, void **, 0x20);
    if (func_00325E2C(temp_s0) != 0) {
        var_v0 = func_00326030(temp_s0);
    } else {
        var_v0 = 0;
    }
    return var_v0;
}
