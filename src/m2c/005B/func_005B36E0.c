#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00626C68();                       /* extern */
M2C_UNK func_00626C70();                      /* extern */
M2C_UNK func_00626D48();                 /* extern */

void func_005B36E0(void *arg0) {
    u8 sp[0x10];
    s32 *temp_s0;
    s32 *temp_t6;

    temp_t6 = M2C_FIELD(arg0, s32 **, 0x18);
    temp_s0 = temp_t6 - 1;
    if (temp_t6 != M2C_FIELD(arg0, s32 *, 0x1C)) {
        M2C_FIELD(arg0, s32 **, 0x18) = temp_s0;
        func_00626D48((u8 *)M2C_FIELD(temp_t6, s32 *, -4) - 0xC, sp);
        func_00626C70(sp);
        func_00626C68(temp_s0);
    } else {
        func_005B33F0(arg0);
    }
}
