#include "common.h"
#include "m2c_macros.h"
s32 func_0024CE28();
s64 func_0031A514();
extern u8 D_00635548;

void func_00508778(void *arg0)
{
    s32 var_s1;

    var_s1 = 0;
    if (M2C_FIELD(arg0, s64 *, 8) != 0) {
        var_s1 = (s32)(func_0031A514() - M2C_FIELD(arg0, s64 *, 8));
    }
    M2C_FIELD(arg0, s64 *, 8) = func_0031A514();
    if ((D_00635548 == 0) && (var_s1 != 0)) {
        func_0024CE28(var_s1);
    }
}
