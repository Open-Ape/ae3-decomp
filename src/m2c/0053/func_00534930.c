#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001F0268();                         /* extern */
s32 func_003704E8();                             /* extern */
s32 func_0037052C();                             /* extern */

void func_00534930(void *arg0) {
    s32 var_s1;
    void *var_s0;

    var_s0 = arg0;
    var_s1 = 6;
loop_1:
    if (!(func_0037052C(M2C_FIELD(var_s0, s32 *, 0x14C)) & 0xFF)) {
        goto block_3;
    }
    func_001F0268(func_003704E8(M2C_FIELD(var_s0, s32 *, 0x14C)));
block_3:
    if (!(func_0037052C(M2C_FIELD(var_s0, s32 *, 0x150)) & 0xFF)) {
        goto block_5;
    }
    func_001F0268(func_003704E8(M2C_FIELD(var_s0, s32 *, 0x150)));
block_5:
    var_s1 -= 1;
    var_s0 += 8;
    if (var_s1 >= 0) {
        goto loop_1;
    }
    return;
}
