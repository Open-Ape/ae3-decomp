#include "common.h"
#include "m2c_macros.h"

void func_002B19B8(void *arg0, f32 fparg0) {
    M2C_FIELD(arg0, f32 *, 0x70) = fparg0;
    M2C_FIELD(arg0, s8 *, 0x65) = 1;
}
