#include "common.h"
#include "m2c_macros.h"

void func_0044F2EC(void *arg0) {
    f32 *temp_t7;
    f32 temp_f0;
    f32 temp_f1;

    temp_t7 = M2C_FIELD(arg0, f32 **, 8);
    temp_f0 = *temp_t7 - M2C_FIELD(arg0, f32 *, 0x14);
    *temp_t7 = temp_f0;
    temp_f1 = M2C_FIELD(arg0, f32 *, 0xC);
    if (temp_f0 < temp_f1) {
        *temp_t7 = temp_f1;
    }
}
