#include "common.h"
#include "m2c_macros.h"

void func_002B18D8(void *arg0, f32 fparg0, f32 fparg1, f32 fparg2) {
    M2C_FIELD(arg0, f32 *, 0x7C) = fparg0;
    M2C_FIELD(arg0, s8 *, 0x68) = 1;
    M2C_FIELD(arg0, f32 *, 0) = fparg1;
    M2C_FIELD(arg0, f32 *, 4) = fparg2;
}
