#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0031B2B8(s32, f32);                    /* extern */
s32 (***func_0032161C())(M2C_UNK);                  /* extern */

void func_0031BC24(void *arg0) {
    s32 temp_a0;
    s32 var_s1;

    var_s1 = 0;
    if (M2C_FIELD(arg0, s32 *, 4) > 0) {
        do {
            temp_a0 = M2C_FIELD(arg0, s32 *, 8) + (var_s1 * 0x160);
            var_s1 += 1;
            func_0031B2B8(temp_a0, M2C_FIELD(arg0, f32 *, 0xC));
        } while (var_s1 < M2C_FIELD(arg0, s32 *, 4));
    }
    M2C_FIELD(arg0, s8 *, 0x10) = 1;
}
