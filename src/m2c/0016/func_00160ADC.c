#include "common.h"
#include "m2c_macros.h"

void func_00160ADC(void *arg0, f32 fparg0) {
    if (M2C_FIELD(M2C_FIELD(arg0, void **, 0), s32 (**)(), 8)() != 2) {
        M2C_FIELD(arg0, f32 *, 0x10) = (f32) (M2C_FIELD(arg0, f32 *, 0x10) + fparg0);
    }
}
