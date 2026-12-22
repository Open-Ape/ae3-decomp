#include "common.h"
#include "m2c_macros.h"

s32 func_001651E4();                          /* extern */

void func_0025EAD8(void *arg0) {
    s32 temp_s0;
    s32 var_s1;
    void *temp_t6;

    var_s1 = 0;
    if (M2C_FIELD(arg0, s32 *, 4) > 0) {
        do {
            temp_s0 = var_s1 * 0xD0;
            temp_t6 = temp_s0 + M2C_FIELD(arg0, s32 *, 0);
            var_s1 += 1;
            if ((M2C_FIELD(temp_t6, s32 *, 4) != 0) && (func_001651E4(temp_t6) == 0)) {
                M2C_FIELD((temp_s0 + M2C_FIELD(arg0, s32 *, 0)), s32 *, 4) = 0;
            }
        } while (var_s1 < M2C_FIELD(arg0, s32 *, 4));
    }
}
