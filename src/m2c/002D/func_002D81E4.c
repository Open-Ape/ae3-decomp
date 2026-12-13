#include "common.h"
#include "m2c_macros.h"

void func_0038F028(s32, s32, f32);
M2C_UNK func_0038DA38(s32, s32, M2C_UNK);           /* extern */

s32 func_002D81E4(s32 arg0, void *arg1) {
    s32 temp_t7;
    s32 temp_t7_2;
    s32 var_s2;

    func_0038F028(arg0, M2C_FIELD(arg1, s32 *, 0), (f32) M2C_FIELD(arg1, s32 *, 8));
    temp_t7 = M2C_FIELD(arg1, s32 *, 8) + 1;
    M2C_FIELD(arg1, s32 *, 8) = temp_t7;
    if (temp_t7 > 0) {
        M2C_FIELD(arg1, s32 *, 8) = 0;
        var_s2 = 1;
    } else {
        var_s2 = 0;
    }
    func_0038F028(arg0, M2C_FIELD(arg1, s32 *, 0x10), (f32) M2C_FIELD(arg1, s32 *, 0x18));
    temp_t7_2 = M2C_FIELD(arg1, s32 *, 0x18) + 1;
    M2C_FIELD(arg1, s32 *, 0x18) = (s32) ((temp_t7_2 > 0) ? 0 : temp_t7_2);
    func_0038DA38(arg0, M2C_FIELD(arg1, s32 *, 0), 8);
    func_0038DA38(arg0, M2C_FIELD(arg1, s32 *, 0x10), 8);
    return var_s2;
}
