#include "common.h"
#include "m2c_macros.h"

void func_001E26B8(void *arg0, f32 fparg0, f32 fparg1) {
    M2C_FIELD(arg0, f32 *, 0x20) = fparg0;
    M2C_FIELD(arg0, f32 *, 0x24) = fparg1;
}
