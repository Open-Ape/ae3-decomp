#include "m2c_ee_packed.h"
#include "common.h"
#include "m2c_macros.h"

s32 func_00324CB4(void *);                          /* extern */
s32 func_00324DE4(void *);                          /* extern */
s32 func_00324E5C(void *);                          /* extern */
M2C_UNK func_00325138(void *);                      /* extern */
s32 func_003396B0(void *);                          /* extern */
s32 func_00339890(void *);                          /* extern */
s32 func_0033F6B0(void *);                          /* extern */
s32 func_003439A0(void *, M2C_UNK);                 /* extern */
M2C_UNK func_0034683C(void *);                      /* extern */
s32 func_00350988(void);                                /* extern */
s32 func_0035127C(void *, s32);                     /* extern */
extern s32 D_00635470;
extern s128 D_00709BF0;
extern s128 D_00709C00;
extern s128 D_00709C10;
extern s128 D_00709C20;

s32 func_00324A90(void *arg0) {
    s128 temp_t6;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 temp_v0_4;
    s32 temp_v0_5;
    s32 var_t7;
    void *var_s0;
    void *var_s1;
    void *var_s2;

    var_s0 = arg0;
    var_s1 = M2C_FIELD(arg0, void **, 0x20);
    if (func_00350988() != 0) {
        if (M2C_FIELD(var_s1, s32 *, 0x410) == 1) {
            if ((M2C_FIELD(var_s1, s32 *, 0x840) ^ 0xF) != 0) {
                M2C_FIELD(var_s1, s32 *, 0x418) = func_00350988();
                M2C_FIELD(var_s1, s32 *, 0x414) = 4;
                func_0034683C(var_s1);
            }
        }
    }
    temp_v0 = func_0035127C(var_s0, func_00324DE4(var_s0));
    var_t7 = temp_v0;
    if (temp_v0 == 0) {
        if (M2C_FIELD(var_s1, u8 *, 0x47D) == 0) {
            if (M2C_FIELD(var_s1, u8 *, 0x47E) != 0) {
                func_00325138(var_s0);
            }
            if (func_00339890(var_s1) != 0) {
                temp_v0_2 = func_0035127C(var_s0, func_003396B0(var_s1));
                var_t7 = temp_v0_2;
                if (temp_v0_2 == 0) {
                    goto block_10;
                }
                return var_t7;
            }
block_10:
            if (func_00350988() != 0) {
                temp_v0_3 = func_0035127C(var_s0, func_00324CB4(var_s0));
                var_t7 = temp_v0_3;
                if (temp_v0_3 == 0) {
                    goto block_12;
                }
                return var_t7;
            }
block_12:
            temp_v0_4 = func_0035127C(var_s0, M2C_FIELD(M2C_FIELD(var_s0, void **, 0), s32 (**)(void *), 0x18)(var_s0));
            var_t7 = temp_v0_4;
            if (temp_v0_4 == 0) {
                temp_v0_5 = func_0035127C(var_s0, func_00324E5C(var_s0));
                var_t7 = temp_v0_5;
                if (temp_v0_5 == 0) {
                    goto block_15;
                }
                return var_t7;
            }
            return var_t7;
        }
block_15:
        if (D_00635470 != 2) {
            var_s2 = M2C_FIELD(var_s0, void **, 0x24);
            if (func_003439A0(var_s1, 0x1E) != 0) {
                temp_t6 = M2C_FIELD(var_s2, s128 *, 0x10);
                var_t7 = 0;
                if (m2c_ee_eq128(temp_t6, D_00709BF0) == 0) {
                    var_t7 = 0;
                    if (m2c_ee_eq128(temp_t6, D_00709C00) == 0) {
                        var_t7 = 0;
                        if (m2c_ee_eq128(temp_t6, D_00709C10) == 0) {
                            var_t7 = 0;
                            if (m2c_ee_eq128(temp_t6, D_00709C20) == 0) {
                                return func_0035127C(var_s0, func_0033F6B0(var_s1));
                            }
                            return var_t7;
                        }
                        return var_t7;
                    }
                    return var_t7;
                }
                return var_t7;
            }
            goto block_23;
        }
block_23:
        var_t7 = 0;
        return var_t7;
    }
    return var_t7;
}
