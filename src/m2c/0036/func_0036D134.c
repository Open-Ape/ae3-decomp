#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0041A3B0();                         /* extern */
M2C_UNK func_005B9E6C();                         /* extern */

void func_0036D134(s32 *arg0) {
    s32 temp_s0;

    temp_s0 = *arg0;
    if (temp_s0 != 0) {
        func_005B9E6C(temp_s0 + 0x200);
        func_0041A3B0(temp_s0);
    }
}
