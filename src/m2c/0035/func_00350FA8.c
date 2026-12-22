#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0031AD24();                      /* extern */
M2C_UNK func_00350D5C();            /* extern */

s32 func_00350FA8(s32 arg0, s32 arg1) {
    u8 sp[0x10];
    func_0031AD24(arg0 + 0x20);
    func_0031AD24(sp);
    func_00350D5C(arg0, arg1, sp);
    return arg0;
}
