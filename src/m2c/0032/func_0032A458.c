#include "common.h"
#include "m2c_macros.h"

void *func_0031AF8C(void *, void *, s32, f32);   /* extern */
void *func_0032A434();                     /* extern */
M2C_UNK func_00350FA8();  /* extern */
s32 func_00351498(); /* extern */
M2C_UNK *func_003514D8(); /* extern */

void func_0032A458(M2C_UNK *arg0, M2C_UNK *arg1, s32 arg2, s32 arg3, f32 fparg0) {
    s128 storage[5];
    u8 *sp = (u8 *)storage;
    M2C_UNK *temp_v0;
    M2C_UNK *var_s0;
    M2C_UNK *var_s1;
    f32 var_f20;
    s32 var_s2;
    s32 var_s3;
    void *temp_t6;
    void *temp_v0_2;

    var_s0 = arg1;
    var_s1 = arg0;
    var_s2 = arg3;
    var_s3 = arg2;
    var_f20 = fparg0;
    temp_t6 = M2C_FIELD(M2C_FIELD(M2C_FIELD(M2C_FIELD(M2C_FIELD(arg0, void **, 0x68), void **, 4), void **, 4), void **, 8), void **, 0x148);
    M2C_FIELD(sp, s128 *, 0) = M2C_FIELD(temp_t6, s128 *, 0);
    M2C_FIELD(sp, s128 *, 0x10) = M2C_FIELD(temp_t6, s128 *, 0x10);
    if (func_00351498(sp, 0xF, arg1) == 0) {
        temp_v0 = func_003514D8(sp, 0xF, var_s0, 1);
        var_s0 = (sp + 0x20);
        func_00350FA8(var_s0, temp_v0);
        temp_v0_2 = func_0031AF8C(func_0032A434(var_s1), var_s0, var_s3, var_f20);
        if (var_s2 > 0) {
            M2C_FIELD(M2C_FIELD(temp_v0_2, void **, 0x140), s32 *, 0x40) = var_s2;
            goto block_3;
        }
    } else {
        M2C_FIELD(M2C_FIELD(M2C_FIELD(M2C_FIELD(M2C_FIELD(M2C_FIELD(var_s1, void **, 0x68), void **, 4), void **, 4), void **, 8), void **, 0x148), f32 *, 0x34) = var_f20;
block_3:
        return;
    }
}
