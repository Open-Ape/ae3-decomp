/* matching device: -fno-gcse preserves the instruction order. */
#include "common.h"
#include "m2c_macros.h"

s32 func_0022827C(s8 *);
s32 func_00228CB8(s32 *, s32);

s32 func_00229058(void *arg0, s8 *arg1, s32 arg2) {
    s32 *temp_a0_2;
    s32 temp_a0;
    s32 temp_v0;
    s32 var_v0;
    u32 var_t6;

    temp_v0 = func_0022827C(arg1);
    var_t6 = 0;
loop_1:
    temp_a0 = M2C_FIELD(arg0, s32 *, 0);
    if (var_t6 >= (u32) ((s32) (M2C_FIELD(arg0, s32 *, 4) - temp_a0) >> 4)) {
        /* matching device: keep the surrounding instructions in order. */
        __asm__ volatile("" ::: "memory");
        var_v0 = 0;
    } else {
        temp_a0_2 = (s32 *)(temp_a0 + (var_t6 * 0x10));
        var_t6 += 1;
        if (*temp_a0_2 == temp_v0) {
            var_v0 = func_00228CB8(temp_a0_2, arg2);
        } else {
            goto loop_1;
        }
    }
    return var_v0;
}
