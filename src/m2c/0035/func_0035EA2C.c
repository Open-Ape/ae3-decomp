#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0036EDE8();                   /* extern */
M2C_UNK func_0041A3B0();                   /* extern */

void func_0035EA2C(M2C_UNK **arg0) {
    M2C_UNK *var_s0;
    s32 var_s1;
    M2C_UNK **ep;

    var_s1 = 0;
loop_1:
    ep = arg0 + var_s1;
#ifdef VERSION_SCPS_15096
    var_s0 = ep[9];
#else
    var_s0 = ep[25];
#endif
    var_s1 += 1;
    if (var_s0 == NULL) {
        goto block_3;
    }
    func_0036EDE8(M2C_FIELD(var_s0, M2C_UNK **, 0xC));
    func_0041A3B0(var_s0);
block_3:
    if (var_s1 < 2) {
        goto loop_1;
    }
    return;
}
