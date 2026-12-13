#include "common.h"
#include "m2c_macros.h"

s32 func_002368C0();                                /* extern */

void func_002B3354(void *arg0) {
    f32 temp_f1;

    if (func_002368C0() != 0) {
        temp_f1 = M2C_FIELD(arg0, f32 *, 8);
        if (M2C_FIELD(arg0, f32 *, 4) <= temp_f1) {
            M2C_FIELD(arg0, f32 *, 8) = 0.0f;
        } else {
            M2C_FIELD(arg0, f32 *, 8) = (f32) (temp_f1 + 1.0f);
        }
    }
}
