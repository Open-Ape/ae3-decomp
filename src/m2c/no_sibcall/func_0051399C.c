/* matching device: -fno-optimize-sibling-calls preserves the retail instruction order. */
#include "common.h"
#include "m2c_macros.h"
void func_00513BA8();
void func_00513E08();
s32 func_00513FC8();

void func_0051399C(void *arg0, u32 arg1, s32 arg2) {
    s32 temp_s0;
    s32 temp_s1;
    s32 temp_t4;
    u32 temp_t7;

    temp_s1 = M2C_FIELD(arg0, s32 *, 4);
    temp_t4 = M2C_FIELD(arg0, s32 *, 0);
    temp_t7 = ((s32) (temp_s1 - temp_t4) >> 4) * 0xAAAAAAAB;
    if (arg1 < temp_t7) {
        temp_s0 = temp_t4 + (arg1 * 0x30);
        /* matching device: widen the returned iterator during argument setup. */
        func_00513E08((s64)func_00513FC8(temp_s1, temp_s1, temp_s0, 0), M2C_FIELD(arg0, s32 *, 4), 0);
        M2C_FIELD(arg0, s32 *, 4) = (s32) (M2C_FIELD(arg0, s32 *, 4) - (((s32) (temp_s1 - temp_s0) >> 4) * 0x10));
    } else {
        func_00513BA8(arg0, temp_s1, arg1 - temp_t7, arg2);
    }
}
