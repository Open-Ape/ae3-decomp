#include "common.h"
#include "m2c_macros.h"

void func_00236024(void *arg0, f32 fparg0, f32 fparg1) {
    M2C_FIELD(arg0, f32 *, 0) = fparg0;
    M2C_FIELD(arg0, s8 *, 8) = 1;
    M2C_FIELD(arg0, f32 *, 4) = fparg1;
}
