#include "common.h"
#include "m2c_macros.h"

void func_00267DC0(void *arg0, s32 arg1, f32 fparg0, f32 fparg1) {
    void *temp_t7;

    temp_t7 = M2C_FIELD(arg0, s32 *, 0x3C) + (arg1 << 7);
    M2C_FIELD(temp_t7, f32 *, 0x30) = fparg0;
    M2C_FIELD(temp_t7, f32 *, 0x34) = fparg1;
}
