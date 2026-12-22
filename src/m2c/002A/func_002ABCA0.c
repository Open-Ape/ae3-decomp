#include "common.h"
#include "m2c_macros.h"

void func_002ABCA0(void *arg0, f32 fparg0, f32 fparg1) {
    M2C_FIELD(arg0, f32 *, 4) = fparg0;
    M2C_FIELD(arg0, s8 *, 0) = 1;
    M2C_FIELD(arg0, f32 *, 8) = fparg1;
}
