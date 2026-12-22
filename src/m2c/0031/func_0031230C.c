#include "common.h"
#include "m2c_macros.h"

struct Name;
M2C_UNK func_00311318(s32, M2C_UNK);                /* extern */

void func_0031230C(void *arg0) {
    s32 temp_a0;
    s32 var_s0;

    var_s0 = 0;
    if (M2C_FIELD(arg0, s32 *, 4) > 0) {
        do {
            temp_a0 = M2C_FIELD(arg0, s32 *, 0) + (var_s0 * 0x1C);
            var_s0 += 1;
            func_00311318(temp_a0, 1);
        } while (var_s0 < M2C_FIELD(arg0, s32 *, 4));
    }
}
