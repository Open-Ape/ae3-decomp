#include "common.h"
#include "m2c_macros.h"

void func_002B0810(void *arg0, s32 arg1, f32 fparg0) {
    if (M2C_FIELD(arg0, f32 *, 0x24) <= 0.0f) {
        M2C_FIELD(arg0, f32 *, 0x28) = 0.0f;
        M2C_FIELD(arg0, f32 *, 0x24) = 0.12f;
    }
    M2C_FIELD(arg0, s32 *, 0) = arg1;
    M2C_FIELD(arg0, f32 *, 8) = fparg0;
}
