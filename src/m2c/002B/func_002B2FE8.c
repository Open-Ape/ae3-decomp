#include "common.h"
#include "m2c_macros.h"

void func_002B2FE8(void *arg0) {
    f32 temp_f0;
    f32 temp_f1;

    temp_f1 = M2C_FIELD(arg0, f32 *, 8);
    temp_f0 = M2C_FIELD(arg0, f32 *, 4);
    if (temp_f0 <= temp_f1) {
        M2C_FIELD(arg0, f32 *, 8) = temp_f0;
        M2C_FIELD(arg0, s8 *, 0xC) = 0;
        return;
    }
    M2C_FIELD(arg0, f32 *, 8) = (f32) (temp_f1 + 1.0f);
}
