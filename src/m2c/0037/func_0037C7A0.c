#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0035AB88();           /* extern */
M2C_UNK func_0037DFD8();                 /* extern */
extern M2C_UNK D_007194A0;

s32 func_0037C7A0(s32 arg0) {
    u8 sp[0x20];
    func_0035AB88(sp, &D_007194A0);
    return func_0037DFD8(arg0, sp);
}
