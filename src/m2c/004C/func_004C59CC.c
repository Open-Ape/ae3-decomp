#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00626C68();                       /* extern */
M2C_UNK func_00626C70();                      /* extern */
M2C_UNK func_00626D48();                 /* extern */

void func_004C59CC(s32 *arg0, s32 arg1) {
    u8 sp[0x10];
    s32 *var_s0;

    var_s0 = arg0;
    if (arg0 != (s32 *)arg1) {
        do {
            func_00626D48(*var_s0 - 0xC, sp);
            func_00626C70(sp);
            func_00626C68(var_s0);
            var_s0 += 1;
        } while (var_s0 != (s32 *)arg1);
    }
}
