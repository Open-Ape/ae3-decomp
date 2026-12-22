#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0035AB88();                      /* extern */
M2C_UNK func_0036D6F4();                 /* extern */

void func_003607CC(s32 arg0) {
    u8 sp[0x20];
    func_0035AB88(sp);
    func_0036D6F4(arg0 + 8, sp);
}
