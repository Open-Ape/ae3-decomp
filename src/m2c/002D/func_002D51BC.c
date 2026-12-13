#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0038D9CC(s32, M2C_UNK);                /* extern */
M2C_UNK func_0038F440(s32, s32, f32);               /* extern */

void func_002D51BC(void *arg0, s32 arg1, void *arg2) {
    s32 temp_t7;
    s32 temp_t7_2;
    s32 var_s1;
    s32 var_s3;
    s32 var_t6;
    void *var_s0;
    void *var_s2;

    var_s0 = arg2;
    var_s1 = arg1;
    var_s2 = arg0;
    var_s3 = 0xB4;
    func_0038F440(var_s1, M2C_FIELD(arg2, s32 *, 0x10), (f32) M2C_FIELD(arg2, s32 *, 0x18));
    temp_t7 = M2C_FIELD(var_s0, s32 *, 0x18) + 1;
    M2C_FIELD(var_s0, s32 *, 0x18) = temp_t7;
    if (temp_t7 >= 0xB4) {
        M2C_FIELD(var_s0, s32 *, 0x18) = 0xB4;
    }
    func_0038F440(var_s1, M2C_FIELD(var_s0, s32 *, 0), (f32) M2C_FIELD(var_s0, s32 *, 8));
    temp_t7_2 = M2C_FIELD(var_s0, s32 *, 8) + 1;
    M2C_FIELD(var_s0, s32 *, 8) = temp_t7_2;
    var_t6 = 1;
    if (temp_t7_2 >= 0xB4) {
        M2C_FIELD(var_s0, s32 *, 8) = 0xB4;
    } else {
        var_t6 = 0;
    }
    if (var_t6 != 0) {
        M2C_FIELD(var_s2, s32 *, 0x124) = (s32) (M2C_FIELD(var_s2, s32 *, 0x124) | 0x8000);
    }
    func_0038D9CC(var_s1, 8);
}
