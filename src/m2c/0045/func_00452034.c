#include "common.h"
#include "m2c_macros.h"

s32 EntityHandle_isValid(s32);

void func_00452034(void *arg0) {
    s32 *temp_t5;
    s32 temp_a0;
    s32 temp_t7;

    if (EntityHandle_isValid(arg0 + 8) != 0) {
        temp_t5 = M2C_FIELD(arg0, s32 **, 0x10);
        temp_t7 = *temp_t5 + M2C_FIELD(arg0, s32 *, 0x1C);
        *temp_t5 = temp_t7;
        temp_a0 = M2C_FIELD(arg0, s32 *, 0x18);
        if (temp_a0 < temp_t7) {
            *temp_t5 = temp_a0;
        }
    }
}
