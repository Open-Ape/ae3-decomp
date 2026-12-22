#include "common.h"
#include "m2c_macros.h"

void func_002B1924(void *arg0, f32 fparg0, f32 fparg1) {
    M2C_FIELD(arg0, f32 *, 0x3C) = fparg0;
    M2C_FIELD(arg0, s8 *, 0x66) = 1;
    M2C_FIELD(arg0, f32 *, 0x40) = fparg1;
}
