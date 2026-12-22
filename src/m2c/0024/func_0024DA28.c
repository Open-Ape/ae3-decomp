#include "common.h"
#include "m2c_macros.h"

M2C_UNK *func_0041B800();                    /* extern */
M2C_UNK func_0050AE80();           /* extern */

void func_0024DA28(M2C_UNK **arg0) {
    u8 sp[0x10];
    M2C_UNK *temp_v0;

    temp_v0 = func_0041B800(0x10);
    func_0050AE80(temp_v0, sp);
    *arg0 = temp_v0;
    M2C_FIELD(temp_v0, s32 *, 0xC) = 0;
}
