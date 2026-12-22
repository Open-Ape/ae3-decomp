#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_002802F8();                 /* extern */
M2C_UNK func_0051C9B0();                      /* extern */

void func_00280364(s32 arg0, s32 arg1) {
    u8 sp[0x370];
    func_0051C9B0(sp);
    func_002802F8(arg0, sp);
    func_00280328(arg0, arg1, sp);
}
