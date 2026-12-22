#include "common.h"
#include "m2c_macros.h"

s32 func_0037052C();                             /* extern */

void func_0025ECCC(void *arg0) {
    s32 *temp_a0;
    s32 temp_s0;
    s32 var_s1;

    var_s1 = 0;
    if (M2C_FIELD(arg0, s32 *, 0xC) > 0) {
        do {
            temp_s0 = var_s1 << 6;
            temp_a0 = temp_s0 + M2C_FIELD(arg0, s32 *, 8);
            var_s1 += 1;
            if ((M2C_FIELD(temp_a0, s32 *, 4) != 0) && !(func_0037052C(M2C_FIELD(temp_a0, s32 *, 0)) & 0xFF)) {
                M2C_FIELD((temp_s0 + M2C_FIELD(arg0, s32 *, 8)), s32 *, 4) = 0;
            }
        } while (var_s1 < M2C_FIELD(arg0, s32 *, 0xC));
    }
}
