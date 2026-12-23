#include "common.h"
#include "m2c_macros.h"
#include "cinema_clock.h"

M2C_UNK func_001151C0(s32, s32);
M2C_UNK func_00116320(s32, s32);
M2C_UNK func_00116970(s32, s32);
extern s32 D_006A5AA0;
extern s32 D_006A5AA4;
extern s32 D_006A5AB0;

void func_0013089C(s32 arg0, s32 arg1) {
    s32 temp_t7;
    s32 var_s0;

    var_s0 = arg1;
    temp_t7 = D_006A59F8->frames - 1;
    var_s0 = (arg1 >= temp_t7) ? temp_t7 : var_s0;
    func_001151C0(D_006A5AA0, var_s0);
    func_00116970(D_006A5AA4, var_s0);
    func_00116320(D_006A5AB0, var_s0);
    set_clock(var_s0 + 1);
}
