#include "common.h"
#include "m2c_macros.h"

s32 func_0020B470();                             /* extern */

void func_00452274(void *arg0) {
    f32 *temp_t7;
    f32 temp_f0;
    f32 temp_f1;

    if (func_0020B470(arg0 + 8) != 0) {
        temp_t7 = M2C_FIELD(arg0, f32 **, 0x10);
        temp_f0 = *temp_t7 + M2C_FIELD(arg0, f32 *, 0x1C);
        *temp_t7 = temp_f0;
        temp_f1 = M2C_FIELD(arg0, f32 *, 0x18);
        if (temp_f1 < temp_f0) {
            *temp_t7 = temp_f1;
        }
    }
}
