#include "common.h"
#include "m2c_macros.h"

void func_00132708(void *arg0) {
    M2C_FIELD(arg0, s32 *, 4) = 0;
    M2C_FIELD(arg0, s32 *, 0x10) = 0;
    M2C_FIELD(arg0, f32 *, 8) = 15.0f;
    M2C_FIELD(arg0, s32 *, 0xC) = 0x384;
    M2C_FIELD(arg0, s32 *, 0) = 0;
#ifndef VERSION_SCPS_15096
    M2C_FIELD(arg0, s32 *, 0x18) = 0;
#endif
}
