#include "common.h"
#include "m2c_macros.h"

s32 func_00292DDC();                                /* extern */
void func_00344EA4(void *, f32);

void func_00344F3C(M2C_UNK **arg0) {
    M2C_UNK **var_s0;
    s32 temp_t6;
    s32 temp_t7;

    var_s0 = arg0;
    if ((M2C_FIELD(arg0, u8 *, 0x47D) == 0) && (func_00292DDC() == 0)) {
        temp_t7 = M2C_FIELD(var_s0, s32 *, 0x830);
        temp_t6 = temp_t7 - 1;
        if (temp_t7 > 0) {
            M2C_FIELD(var_s0, s32 *, 0x830) = temp_t6;
            if (temp_t6 == 0) {
                func_00344EA4(var_s0, 0.0f);
            }
        }
    }
}
