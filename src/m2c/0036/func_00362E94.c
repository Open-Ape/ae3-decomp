#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0035D658(s32, s32);
s32 func_003704E8(s32);
s32 func_0037052C(s32);

s32 func_00362E94(s32 arg0, u8 arg1) {
    s32 var_v0;

    var_v0 = func_0037052C(arg0) & 0xFF;
    if (var_v0 != 0) {
        var_v0 = func_0035D658(func_003704E8(arg0), arg1);
    }
    return var_v0;
}
