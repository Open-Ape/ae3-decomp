#include "common.h"
#include "m2c_macros.h"

void func_004D4184(s32 arg0) {
    s32 temp_t7;
    s32 var_t5;
    void *temp_t6;

    var_t5 = 0;
    do {
        temp_t6 = (var_t5 * 0x30) + arg0;
        var_t5 += 1;
        if (M2C_FIELD(temp_t6, s32 *, 0x1E4) >= 0) {
            temp_t7 = M2C_FIELD(temp_t6, s32 *, 0x1E0) - 1;
            M2C_FIELD(temp_t6, s32 *, 0x1E0) = temp_t7;
            if (temp_t7 == 0) {
                M2C_FIELD(temp_t6, s32 *, 0x1E4) = 0;
            }
        }
    } while (var_t5 < 0x10);
}
