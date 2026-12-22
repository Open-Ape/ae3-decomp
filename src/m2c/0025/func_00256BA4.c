#include "common.h"
#include "m2c_macros.h"

s32 func_0042BDA0(void *, M2C_UNK, M2C_UNK *, s32); /* extern */
extern M2C_UNK D_006EB8C8;

s32 func_00256BA4(void *arg0, s32 arg1) {
    s32 var_v0;

    var_v0 = 0;
    if (M2C_FIELD(arg0, s32 *, 0xC) == 0) {
        func_0042BDA0(arg0 + 0x164, 0x100, &D_006EB8C8, arg1);
        M2C_FIELD(arg0, s8 *, 0x10) = 0;
        M2C_FIELD(arg0, s32 *, 0xC) = 6;
        var_v0 = 1;
    }
    return var_v0;
}
