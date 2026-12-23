#include "common.h"
#include "m2c_macros.h"

s32 func_00160ADC(void *arg0, f32 fparg0) {
    s32 temp_v0;

    temp_v0 = M2C_FIELD(M2C_FIELD(arg0, void **, 0), s32 (**)(void *, f32), 8)(arg0, fparg0);
    if (temp_v0 != 2) {
        M2C_FIELD(arg0, f32 *, 0x10) = (f32) (M2C_FIELD(arg0, f32 *, 0x10) + fparg0);
    }
    return temp_v0;
}
