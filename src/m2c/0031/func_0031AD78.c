#include "common.h"
#include "m2c_macros.h"

extern f32 D_00697004;

void func_0031AD78(void *arg0, f32 fparg0) {
    M2C_FIELD(arg0, f32 *, 0) = (f32) D_00697004;
    M2C_FIELD(arg0, f32 *, 8) = fparg0;
    M2C_FIELD(arg0, f32 *, 4) = 99999.0f;
}
