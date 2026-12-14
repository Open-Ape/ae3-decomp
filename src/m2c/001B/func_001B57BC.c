#include "common.h"
#include "m2c_macros.h"
extern f32 D_00635488;

s32 func_001B57BC(void *arg0) {
    f32 temp_f0;
    f32 temp_f1;

    temp_f1 = M2C_FIELD(arg0, f32 *, 0x6D0);
    if (temp_f1 != 0.0f) {
        temp_f0 = temp_f1 - D_00635488;
        M2C_FIELD(arg0, f32 *, 0x6D0) = temp_f0;
        if (temp_f0 <= 0.0f) {
            M2C_FIELD(arg0, f32 *, 0x6D0) = (f32) 1.0f;
        }
    }
    return 0;
}
