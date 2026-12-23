#include "common.h"
#include "m2c_macros.h"

s32 func_00400900(s32);
s32 *func_00400920();

void func_003FF240(s32 arg0, f32 fparg0, f32 fparg1) {
    s32 *temp_s1;

    temp_s1 = func_00400920(arg0);
    if (func_00400900(arg0) != 0) {
        M2C_FIELD(temp_s1, f32 *, 0xC0) = fparg0;
        M2C_FIELD(temp_s1, f32 *, 0xBC) = fparg1;
        M2C_FIELD(temp_s1, s32 *, 0) |= 0x40;
    }
}
