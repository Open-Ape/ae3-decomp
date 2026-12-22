#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00347F6C();                  /* extern */
M2C_UNK func_0035AB88();                      /* extern */
s32 func_00362178();                          /* extern */

void func_00349BDC(s32 arg0, s32 arg1, s32 arg2) {
    u8 sp[0x20];
    s32 sp20;

    func_0035AB88(sp);
    sp20 = func_00362178(sp);
    func_00347F6C(&sp20, arg2);
}
