#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001151C0(s32, s32);                    /* extern */
M2C_UNK func_00116320(s32, s32);                    /* extern */
M2C_UNK func_00116970(s32, s32);                    /* extern */
extern void *D_006A59F8;
extern s32 D_006A5AA0;
extern s32 D_006A5AA4;
extern s32 D_006A5AB0;

void func_0013089C(s32 arg0, s32 arg1) {
    s32 temp_f1;
    s32 temp_t7;
    s32 var_s0;
    void **var_s1;

    var_s1 = &D_006A59F8;
    var_s0 = arg1;
    temp_t7 = M2C_FIELD(D_006A59F8, s32 *, 0xC) - 1;
    var_s0 = (arg1 >= temp_t7) ? temp_t7 : var_s0;
    func_001151C0(D_006A5AA0, var_s0);
    func_00116970(D_006A5AA4, var_s0);
    func_00116320(D_006A5AB0, var_s0);
    temp_f1 = var_s0 + 2;
    var_s0 += 1;
    M2C_FIELD(D_006A59F8, s32 *, 0x10) = var_s0;
    M2C_FIELD(D_006A59F8, f32 *, 4) = (f32) ((f32) temp_f1 * 0.016666666f);
#ifndef VERSION_SCPS_15096
    M2C_FIELD(D_006A59F8, f32 *, 0x18) = (f32) var_s0;
#endif
}
