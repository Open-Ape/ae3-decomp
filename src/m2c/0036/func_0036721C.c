#include "common.h"
#include "m2c_macros.h"

void *func_001D2144();                   /* extern */
M2C_UNK func_0035AB88(); /* extern */
s32 func_00367180();                             /* extern */

f32 func_0036721C(s32 arg0, u8 *arg1) {
    u8 sp[0x20];
    s32 temp_s1;

    temp_s1 = func_00367180();
    func_0035AB88(sp, arg1);
    return M2C_FIELD(func_001D2144(temp_s1, sp), f32 *, 0x40);
}
