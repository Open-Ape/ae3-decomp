#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0041A3B0();                   /* extern */
M2C_UNK func_005B559C();                   /* extern */
M2C_UNK func_005B55E0();     /* extern */
M2C_UNK func_005B5608();                         /* extern */

void func_0035B6E4(M2C_UNK **arg0) {
    M2C_UNK *var_s0;

    var_s0 = *arg0;
    if (var_s0 == NULL) {
        goto block_3;
    }
    func_005B5608((u8 *)var_s0 + 0xC);
    func_005B55E0(M2C_FIELD(var_s0, M2C_UNK **, 0), M2C_FIELD(var_s0, s32 *, 4), 0);
    func_005B559C(var_s0);
    func_0041A3B0(var_s0);
    return;
block_3:
    return;
}
