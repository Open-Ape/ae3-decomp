#include "common.h"
#include "m2c_macros.h"

M2C_UNK (***func_00108280())(M2C_UNK, M2C_UNK);     /* extern */
void func_00109174(s32, void *, s32);            /* extern */
s32 func_0023C168();                     /* extern */
M2C_UNK func_0035AB88();           /* extern */

s32 func_001092E0(s32 arg0, void *arg1, M2C_UNK *arg2) {
    u8 sp[0x20];
    s32 temp_s0;

    temp_s0 = M2C_FIELD(arg1, s32 *, 0xFC);
    func_0035AB88(sp, arg2);
    func_00109174(arg0, arg1, func_0023C168(temp_s0, sp));
    return arg0;
}
