#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0031AD24();                      /* extern */
s32 func_00350D5C(s32, s32, void *);            /* extern */

s32 func_00350F10(s32 arg0, s32 arg1) {
    u8 sp[0x10];
    func_0031AD24(sp);
    return func_00350D5C(arg0, arg1, sp);
}
