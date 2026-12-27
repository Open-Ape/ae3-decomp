#include "common.h"
#include "m2c_macros.h"

s32 (***DebugMenuItems_get(s32, s32))(M2C_UNK);
M2C_UNK std_throw_length_error();
void *memcpy();
M2C_UNK string_M_mutate();
extern u32 D_0072BFB0;
extern M2C_UNK D_006DC0E8;

/* Replaces an iterator range with another iterator range whose source stays valid while the string changes. */
s32 *string_M_replace_safe_iteratorRange(s32 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    s32 temp_s2;
    u32 temp_s0;

    s32 len;
    temp_s0 = (arg4) - arg3;
    len = arg2 - arg1;
    if (temp_s0 >= (u32) D_0072BFB0) {
        std_throw_length_error(&D_006DC0E8);
    }
    temp_s2 = arg1 - *arg0;
    string_M_mutate(arg0, temp_s2, len, temp_s0);
    if (temp_s0 != 0) {
        memcpy(*arg0 + temp_s2, arg3, temp_s0);
    }
    return arg0;
}
