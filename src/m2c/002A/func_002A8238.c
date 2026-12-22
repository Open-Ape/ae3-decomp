#include "common.h"
#include "m2c_macros.h"

void func_002A8238(s32 arg0, s32 arg1, f32 fparg0, f32 fparg1) {
    void *temp_a0;

    temp_a0 = arg0 + (arg1 * 8);
    M2C_FIELD(temp_a0, f32 *, 0x60) = fparg0;
    M2C_FIELD(temp_a0, f32 *, 0x64) = fparg1;
}
