#include "common.h"
#include "m2c_macros.h"

void func_0025343C(void **arg0, s32 arg1, s32 arg2, f32 *arg3, f32 *arg4) {
    void *temp_a2;

    temp_a2 = (void *)((arg2 * 0xC) + M2C_FIELD(*(void **)((arg1 * 4) + M2C_FIELD(*arg0, s32 *, 0x14)), s32 *, 4));
    *arg3 = M2C_FIELD(temp_a2, f32 *, 0x2C);
    *arg4 = M2C_FIELD(temp_a2, f32 *, 0x30);
}
