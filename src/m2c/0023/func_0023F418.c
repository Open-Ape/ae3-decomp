#include "common.h"
#include "m2c_macros.h"

s32 func_0041B800(M2C_UNK);                         /* extern */
M2C_UNK func_004FDA28(s32, M2C_UNK);                /* extern */

void func_0023F418(s32 *arg0) {
    s32 temp_v0;

    temp_v0 = func_0041B800(0x24);
    func_004FDA28(temp_v0, 0x40);
    *arg0 = temp_v0;
}
