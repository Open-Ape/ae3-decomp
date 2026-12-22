#include "common.h"
#include "m2c_macros.h"

void func_001E26AC(void *arg0, f32 fparg0, f32 fparg1) {
    M2C_FIELD(arg0, f32 *, 0x18) = fparg0;
    M2C_FIELD(arg0, f32 *, 0x1C) = fparg1;
}
