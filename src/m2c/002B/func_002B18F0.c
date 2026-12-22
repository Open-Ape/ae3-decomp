#include "common.h"
#include "m2c_macros.h"

void func_002B18F0(void *arg0, f32 fparg0, f32 fparg1, f32 fparg2) {
    M2C_FIELD(arg0, f32 *, 8) = fparg0;
    M2C_FIELD(arg0, f32 *, 0xC) = fparg1;
    M2C_FIELD(arg0, f32 *, 0x10) = fparg2;
}
