#include "common.h"
#include "m2c_macros.h"

void func_002464B0(void *, s32, f32, f32);
int func_00350988(void);
void func_0035AB88(void *, void *);
M2C_UNK func_00237DF0(M2C_UNK *, void *);           /* extern */
s32 func_00246218(void);                                /* extern */
M2C_UNK func_00324044(void *, f32);                 /* extern */
f32 func_00324184(void);                                /* extern */
M2C_UNK func_003241F8(void *, f32);                 /* extern */
extern f32 D_00649928;
extern M2C_UNK D_006970F0;
extern M2C_UNK D_00709B58;
extern M2C_UNK D_00709B70;

void func_00324260(void *arg0, s32 arg1) {
    u8 sp[32];
    M2C_UNK *var_a1;
    f32 temp_f20;
    f32 var_f12;
    f32 var_f21;
    f32 var_f22;
    s32 temp_s1;
    s32 temp_s2;
    s32 var_t7;
    void *temp_s0;
    void *temp_s3;

    temp_s2 = arg1 & 0xFF;
    temp_s3 = M2C_FIELD(arg0, void **, 4);
    temp_f20 = D_00649928 * 0.01f;
    temp_s1 = func_00350988() != 0;
    if (temp_s2 != 0) {
        var_f21 = 1.0f;
        var_f12 = 100.0f;
        var_f22 = 1.0f;
        var_t7 = 1;
    } else {
        var_f12 = 10.0f;
        var_f22 = 0.1f;
        var_t7 = 0;
        var_f21 = 0.65f;
    }
    if ((temp_s1 == 0) || ((var_t7 != 0) && (temp_f20 >= 1.0f))) {
        func_00324044(arg0, var_f12);
    }
    if (temp_s1 != 0) {
        func_003241F8(arg0, func_00324184() * var_f22);
    }
    if (temp_s2 != 0) {
        var_a1 = &D_00709B58;
    } else {
        var_a1 = &D_00709B70;
    }
    func_0035AB88(sp, var_a1);
    func_00237DF0(&D_006970F0, sp);
    temp_s0 = M2C_FIELD(M2C_FIELD(M2C_FIELD(temp_s3, void **, 0x2E4), void **, 4), void **, 8);
    func_002464B0(temp_s0, func_00246218(), 1.0f, var_f21);
}
