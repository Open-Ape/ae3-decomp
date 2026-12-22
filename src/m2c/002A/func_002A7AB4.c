#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0041A3B0(s32);                         /* extern */
M2C_UNK func_0053CE68(s32);                         /* extern */

void func_002A7AB4(s32 *arg0) {
    s32 temp_s0;

    temp_s0 = *arg0;
    if (temp_s0 != 0) {
        func_0053CE68(temp_s0);
        func_0041A3B0(temp_s0);
    }
}
