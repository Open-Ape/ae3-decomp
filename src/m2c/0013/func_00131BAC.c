#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00131C10();         /* extern */
M2C_UNK func_00362178();                   /* extern */
s32 func_0042CE60();                       /* extern */

void func_00131BAC(s32 arg0, s32 arg1) {
    u8 sp[0x20];
    u8 sp20[0x20];

    func_00131C10(sp, arg0, arg1);
    if (func_0042CE60(sp) != 0) {
        func_00131C10(sp20, arg0, arg1);
        func_00362178(sp20);
    }
}
