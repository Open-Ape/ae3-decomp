#include "common.h"
#include "m2c_macros.h"

void *func_001D2144();                /* extern */
M2C_UNK func_0035AB88();              /* extern */

s32 func_00384444(s32 arg0, s32 arg1) {
    u8 sp[0x20];
    s32 temp_s1;

    temp_s1 = func_0038435C();
    func_0035AB88(sp, arg1);
    return M2C_FIELD(func_001D2144(temp_s1, sp), s32 *, 0x44);
}
