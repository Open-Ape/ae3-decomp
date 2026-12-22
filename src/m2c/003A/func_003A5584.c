#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0041A3B0();                      /* extern */
M2C_UNK func_005B7468();                         /* extern */
M2C_UNK func_00619D2C();                         /* extern */
M2C_UNK func_00619D70();           /* extern */

void func_003A5584(void **arg0) {
    s32 var_s1;
    void *var_s0;

    var_s0 = *arg0;
    var_s1 = var_s0 + 0xC;
    if (var_s0 == NULL) {
        goto block_3;
    }
    func_005B7468(var_s0 + 0x18);
    func_00619D70(M2C_FIELD(var_s0, s32 *, 0xC), M2C_FIELD(var_s0, s32 *, 0x10), 0);
    func_00619D2C(var_s1);
    func_0041A3B0(var_s0);
    return;
block_3:
    return;
}
