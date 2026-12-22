#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00276598(s32, f32);                    /* extern */
M2C_UNK func_002767F4(s32);                         /* extern */
s32 func_00276B68(s32, s32, M2C_UNK, M2C_UNK, f32); /* extern */
f32 func_002773D4(s32, M2C_UNK, M2C_UNK);           /* extern */
s32 func_00558AB0();                                /* extern */
extern f32 D_00635488;

s32 func_00558460(void *arg0) {
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f2;
    f32 var_f20;
    s32 var_s1;
    s32 var_v0;
    void *var_s0;

    var_s0 = arg0;
    var_f20 = 0.0f;
    var_s1 = M2C_FIELD(M2C_FIELD(arg0, void **, 4), s32 *, 0x14);
    if (M2C_FIELD(arg0, f32 *, 0x5C) < 0.0f) {
        if (func_00276B68(var_s1, func_00558AB0(arg0), 0, 0, 0.0f) != 0) {
            func_002767F4(var_s1);
        }
        temp_f0 = func_002773D4(var_s1, 0, 0);
        M2C_FIELD(var_s0, f32 *, 0x5C) = 0.0f;
        M2C_FIELD(var_s0, f32 *, 0x60) = temp_f0;
    }
    temp_f2 = M2C_FIELD(var_s0, f32 *, 0x60);
    temp_f0_2 = M2C_FIELD(var_s0, f32 *, 0x5C) + D_00635488;
    M2C_FIELD(var_s0, f32 *, 0x5C) = temp_f0_2;
    if (temp_f0_2 < temp_f2) {
        func_00276598(var_s1, M2C_FIELD(var_s0, f32 *, 0x50) + ((temp_f0_2 / temp_f2) * M2C_FIELD(var_s0, f32 *, 0x58)));
        var_v0 = 0;
    } else {
        func_00276598(var_s1, M2C_FIELD(var_s0, f32 *, 0x54));
        var_v0 = 2;
    }
    return var_v0;
}
