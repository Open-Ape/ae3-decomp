#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0023A108(s32);                         /* extern */
s32 func_0041B800(M2C_UNK);                         /* extern */

void func_00239804(s32 *arg0) {
    s32 temp_v0;

    temp_v0 = func_0041B800(0x10);
    func_0023A108(temp_v0);
    *arg0 = temp_v0;
}
