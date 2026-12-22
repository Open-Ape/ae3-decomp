#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_003A4750(s32, s32);                    /* extern */
s32 func_0041B800(M2C_UNK);                         /* extern */

void func_003A5534(s32 *arg0, s32 arg1) {
    s32 temp_v0;

    temp_v0 = func_0041B800(0x24);
    func_003A4750(temp_v0, arg1);
    *arg0 = temp_v0;
}
