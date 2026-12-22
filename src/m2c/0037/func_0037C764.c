#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0035AB88();           /* extern */
M2C_UNK func_0037D820();                 /* extern */
extern M2C_UNK D_007194A0;

void func_0037C764(s32 arg0) {
    u8 sp[0x20];
    func_0035AB88(sp, &D_007194A0);
    func_0037D820(arg0, sp);
}
