#include "common.h"
#include "m2c_macros.h"
extern f32 D_00635488;

s32 func_001B9E30(void *arg0) {
    f32 temp_f0;

    temp_f0 = M2C_FIELD(arg0, f32 *, 0x10) - D_00635488;
    M2C_FIELD(arg0, f32 *, 0x10) = temp_f0;
    if (temp_f0 <= 0.0f) {
        M2C_FIELD(arg0, f32 *, 0x10) = (f32) 0.1f;
    }
    return 0;
}
