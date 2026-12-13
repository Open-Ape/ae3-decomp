#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00202DE8(f32, f32);                    /* extern */
s32 func_0026CC60();                                /* extern */
M2C_UNK func_0026CCF0(f32);                         /* extern */
M2C_UNK func_0026CDE0(f32);                         /* extern */
M2C_UNK func_004D6E3C();                            /* extern */
s32 func_004D6EEC();                                /* extern */
M2C_UNK func_004D6F84(void *);                      /* extern */
extern f32 D_00635488;

s32 func_004D6D2C(void *arg0) {
    f32 temp_f1;
    f32 var_f20;
    s32 temp_t6;
    s32 var_s1;
    void *var_s0;

    var_f20 = 0.0f;
    var_s0 = arg0;
    if (M2C_FIELD(arg0, f32 *, 0xC) == 0.0f) {
        if (M2C_FIELD(arg0, s32 *, 8) == 1) {
            func_004D6E3C();
        }
        if (func_004D6EEC() != 0) {
            func_00202DE8(0.0f, 1.0f);
        }
    }
    temp_f1 = M2C_FIELD(var_s0, f32 *, 0xC) + D_00635488;
    M2C_FIELD(var_s0, f32 *, 0xC) = temp_f1;
    if (M2C_FIELD(var_s0, u8 *, 0x10) != 0) {
        if (func_0026CC60() == 0) {
            func_004D6F84(var_s0);
        }
    } else {
        temp_t6 = M2C_FIELD(var_s0, s32 *, 8);
        var_s1 = 1;
        if (temp_t6 == 2) {
            func_0026CDE0(15.0f);
            M2C_FIELD(var_s0, u8 *, 0x10) = 1U;
        } else if (temp_t6 != 1) {
            if (temp_f1 > 2.0f) {
                goto block_13;
            }
        } else {
block_13:
            func_0026CCF0(1.0f);
            M2C_FIELD(var_s0, u8 *, 0x10) = 1U;
        }
    }
    return 0;
}
