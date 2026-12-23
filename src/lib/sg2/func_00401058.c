#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_003F9118();
s32 func_00401348();
extern s32 D_0074E440;

s32 func_00401058(s32 arg0) {
    void *var_s0;

    if (arg0 >= 0) {
        var_s0 = (u8 *)&D_0074E440 + (arg0 << 7);
        if (M2C_FIELD(var_s0, s32 *, 0) != 0) {
            func_00401348(arg0);
        }
        func_003F9118(M2C_FIELD(var_s0, s32 *, 8));
        M2C_FIELD(var_s0, s32 *, 0) = 0;
    }
    return 0;
}
