#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00254FF0(s32);                         /* extern */
M2C_UNK func_0041A3B0(s32);                         /* extern */

void func_00118EDC(void *arg0) {
    s32 temp_s0;

    if (M2C_FIELD(arg0, u8 *, 3) != 0) {
        temp_s0 = M2C_FIELD(arg0, s32 *, 0x10);
        if (temp_s0 != 0) {
            func_00254FF0(temp_s0);
            func_0041A3B0(temp_s0);
        }
        M2C_FIELD(arg0, u8 *, 3) = 0U;
    }
}
