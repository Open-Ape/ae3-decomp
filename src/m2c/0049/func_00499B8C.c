#include "common.h"
#include "m2c_macros.h"

s32 (***func_0015DCDC(s32, s32))(M2C_UNK);          /* extern */
M2C_UNK func_001F0268();                         /* extern */
M2C_UNK func_00288530();                     /* extern */
s32 func_003704E8();                             /* extern */
s32 func_0037052C();                             /* extern */
M2C_UNK func_0038D4FC();                  /* extern */
M2C_UNK func_0041A3B0();                  /* extern */

void func_00499B8C(M2C_UNK **arg0) {
    M2C_UNK **var_s0;
    M2C_UNK **var_s2;
    s32 var_s1;

    var_s0 = arg0;
    var_s1 = 7;
    var_s2 = arg0;
loop_1:
    if (!(func_0037052C(M2C_FIELD(var_s0, s32 *, 0x18)) & 0xFF)) {
        goto block_3;
    }
    func_001F0268(func_003704E8(M2C_FIELD(var_s0, s32 *, 0x18)));
block_3:
    var_s1 -= 1;
    var_s0 += 1;
    if (var_s1 >= 0) {
        goto loop_1;
    }
    var_s0 = *var_s2;
    if (var_s0 == NULL) {
        goto block_6;
    }
    func_0038D4FC(var_s0);
    func_0041A3B0(var_s0);
block_6:
    func_00288530(0x11);
    return;
}
