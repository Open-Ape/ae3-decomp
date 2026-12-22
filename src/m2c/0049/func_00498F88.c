#include "common.h"
#include "m2c_macros.h"

s32 (***func_0015DCDC(s32, s32))(M2C_UNK);          /* extern */
M2C_UNK func_001F0268();                         /* extern */
M2C_UNK func_00288530();                     /* extern */
s32 func_003704E8();                             /* extern */
s32 func_0037052C();                             /* extern */
M2C_UNK func_0038D4FC();                  /* extern */
M2C_UNK func_0041A3B0();                  /* extern */

void func_00498F88(M2C_UNK **arg0) {
    M2C_UNK **var_s0;
    M2C_UNK **var_s1;
    s32 i;

    var_s1 = arg0;
    func_0038D4FC(*arg0);
    var_s0 = *var_s1;
    if (var_s0 == NULL) {
        goto block_2;
    }
    func_0038D4FC(var_s0);
    func_0041A3B0(var_s0);
block_2:
    var_s0 = var_s1;
    i = 5;
loop_3:
    if (!(func_0037052C(M2C_FIELD(var_s0, s32 *, 0x3C)) & 0xFF)) {
        goto block_5;
    }
    func_001F0268(func_003704E8(M2C_FIELD(var_s0, s32 *, 0x3C)));
block_5:
    i -= 1;
    var_s0 += 1;
    if (i >= 0) {
        goto loop_3;
    }
    func_00288530(0x11);
    return;
}
