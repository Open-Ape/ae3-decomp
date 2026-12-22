#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0038D4FC(s32);                         /* extern */
M2C_UNK func_0041A3B0(s32);                         /* extern */

void func_002B38A4(void *arg0) {
    s32 temp_s0;
    s32 temp_s0_2;

    if (M2C_FIELD(arg0, u8 *, 0) != 0) {
        temp_s0 = M2C_FIELD(arg0, s32 *, 4);
        if (temp_s0 != 0) {
            func_0038D4FC(temp_s0);
            func_0041A3B0(temp_s0);
        }
        temp_s0_2 = M2C_FIELD(arg0, s32 *, 8);
        if (temp_s0_2 != 0) {
            func_0038D4FC(temp_s0_2);
            func_0041A3B0(temp_s0_2);
        }
    }
}
