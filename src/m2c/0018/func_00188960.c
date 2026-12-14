#include "common.h"
#include "m2c_macros.h"
extern f32 D_00635488;

s32 func_00188960(void *arg0) {
    f32 temp_f0;

    temp_f0 = M2C_FIELD(arg0, f32 *, 0x2A0) - D_00635488;
    M2C_FIELD(arg0, f32 *, 0x2A0) = temp_f0;
    if (temp_f0 <= 0.0f) {
        M2C_FIELD(arg0, f32 *, 0x2A0) = (f32) 0.1f;
    }
    return 0;
}
