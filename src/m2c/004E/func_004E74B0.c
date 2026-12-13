#include "common.h"
#include "m2c_macros.h"

void func_004E74B0(void *arg0) {
    s32 *var_t7;
    s32 var_t6;

    var_t6 = 3;
    var_t7 = arg0 + 0x20;
    do {
        *var_t7 = 0;
        var_t6 -= 1;
        var_t7 += 1;
    } while (var_t6 >= 0);
    M2C_FIELD(arg0, s8 *, 0x3D) = 0;
    M2C_FIELD(arg0, s8 *, 0x34) = 1;
    M2C_FIELD(arg0, s8 *, 0x35) = 0;
    M2C_FIELD(arg0, s8 *, 0x3C) = 0;
    M2C_FIELD(arg0, f32 *, 0x38) = 0.001f;
}
