#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00626C68();                       /* extern */
M2C_UNK func_00626C70();                      /* extern */
M2C_UNK func_00626D48();                 /* extern */

void func_004CE0BC(s32 *arg0) {
    u8 sp[0x10];
    func_00626D48(*arg0 - 0xC, sp);
    func_00626C70(sp);
    func_00626C68(arg0);
}
