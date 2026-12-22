#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0026B524(s32, s32);                         /* extern */
M2C_UNK func_0026B594(s32);                         /* extern */

void func_0033A980(void *arg0, s32 arg1) {
    s32 temp_a0;

    temp_a0 = M2C_FIELD(arg0, s32 *, 0);
    if (temp_a0 != 0) {
        if (arg1 < 0) {
            func_0026B594(temp_a0);
        } else {
            func_0026B524(temp_a0, arg1);
        }
        M2C_FIELD(arg0, s32 *, 0x24) = arg1;
    }
}
