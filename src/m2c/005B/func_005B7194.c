#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00626C68();
M2C_UNK func_00626C70();
M2C_UNK func_00626D48();

void func_005B7194(s32 *arg0) {
    u8 sp[0x10];
    func_00626D48(*arg0 - 0xC, sp);
    func_00626C70(sp);
    func_00626C68(arg0);
}
