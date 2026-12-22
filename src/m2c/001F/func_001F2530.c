#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0041A3B0();                  /* extern */
M2C_UNK func_004D000C();                  /* extern */
void func_001F26B8();                  /* static */

void func_001F2530(M2C_UNK **arg0) {
    M2C_UNK **var_s0;

    var_s0 = arg0;
    func_001F26B8(var_s0, 1);
    var_s0 = *var_s0;
    if (var_s0 == NULL) {
        goto block_3;
    }
    func_004D000C(var_s0);
    func_0041A3B0(var_s0);
    return;
block_3:
    return;
}
