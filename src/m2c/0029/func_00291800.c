#include "common.h"
#include "m2c_macros.h"

void func_00291800(void *arg0, f32 fparg0) {
    M2C_FIELD(arg0, f32 *, 0xC) = fparg0;
    if (!(fparg0 < 0.0f)) {
        goto block_2;
    }
    M2C_FIELD(arg0, f32 *, 0xC) = 0.0f;
block_2:
    return;
}
