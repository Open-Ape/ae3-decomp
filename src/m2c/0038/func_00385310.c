#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0035AB88();              /* extern */
s32 func_003713F8();                  /* extern */
s32 func_006175C4();                             /* extern */
extern s32 *D_00699A0C;

s32 func_00385310(s32 arg0) {
    u8 sp[0x20];
    s32 temp_s0;

    temp_s0 = func_006175C4(*D_00699A0C);
    func_0035AB88(sp, arg0);
    return func_003713F8(temp_s0, sp) & 0xFF;
}
