#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_003BDDB0();                      /* extern */
M2C_UNK func_003BDF30();                 /* extern */

void func_003B0098(s32 arg0, s32 arg1, s32 arg2) {
    u8 sp[0x10];
    func_003BDDB0(sp, arg1, arg2);
    func_003BDF30(arg0, sp);
}
