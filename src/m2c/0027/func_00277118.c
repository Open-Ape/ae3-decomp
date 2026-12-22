#include "common.h"
#include "m2c_macros.h"

void func_00277118(void *arg0, u32 arg1, f32 fparg0) {
    if (arg1 < 2U) {
        M2C_FIELD(((arg1 * 0x4C) + arg0), f32 *, 0xF8) = fparg0;
    }
}
