#include "common.h"
#include "m2c_macros.h"

int func_0029157C();

void func_002AEFE0(void *arg0, s32 arg1) {
    u8 *temp_v0;

    temp_v0 = (u8 *)func_0029157C();
    M2C_FIELD(arg0, s8 *, 4) = 0;
    M2C_FIELD(arg0, f32 *, 8) = 240.0f;
    *temp_v0 = arg1;
}
