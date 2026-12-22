#include "common.h"
#include "m2c_macros.h"

void func_003559B0(void *arg0) {
    f32 t = M2C_FIELD(arg0, f32 *, 0x20);
    M2C_FIELD(arg0, f32 *, 0x28) = t;
    M2C_FIELD(arg0, s32 *, 0x14) = 0;
    M2C_FIELD(arg0, f32 *, 0x24) = t;
    M2C_FIELD(arg0, s32 *, 0x10) = 0;
}
