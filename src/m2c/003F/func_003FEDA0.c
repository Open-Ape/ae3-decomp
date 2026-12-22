#include "common.h"
#include "m2c_macros.h"

s32 func_00400900();                             /* extern */
s32 *func_00400920();                            /* static */

void func_003FEDA0(u64 arg0, s32 arg1) {
    s32 *temp_v0;
    s32 var_s0;
    u64 var_s1;

    var_s0 = arg1;
    var_s1 = arg0;
    if (func_00400900(arg0) != 0) {
        if (var_s0 != 0) {
            temp_v0 = func_00400920(var_s1);
            M2C_FIELD(temp_v0, s32 *, 0x90) = var_s0;
            M2C_FIELD(temp_v0, s32 *, 0x94) = (s32) (var_s0 + 0x3C);
            M2C_FIELD(temp_v0, s32 *, 0x8C) = var_s0;
        }
    }
}
