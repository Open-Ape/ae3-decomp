#include "common.h"
#include "m2c_macros.h"

M2C_UNK **func_0041B800();                   /* extern */
M2C_UNK func_004E3EB4();          /* extern */

void func_0021F604(void *arg0, s32 arg1) {
    u8 sp[0x10];
    M2C_UNK **temp_v0;

    M2C_FIELD(arg0, s32 *, 0) = arg1;
    temp_v0 = func_0041B800(4);
    func_004E3EB4(temp_v0, sp);
    M2C_FIELD(arg0, M2C_UNK ***, 4) = temp_v0;
}
