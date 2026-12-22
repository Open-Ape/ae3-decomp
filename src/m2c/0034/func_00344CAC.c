#include "common.h"
#include "m2c_macros.h"

s32 func_003439A0();              /* extern */

s32 func_00344CAC(void *arg0) {
    s32 var_a1;
    s32 temp_t6;
    s32 var_v0;

    temp_t6 = M2C_FIELD(arg0, s32 *, 0x84C);
    var_v0 = 0;
    if (temp_t6 == 1) {
        goto block_5;
    }
    var_a1 = 4;
    if (temp_t6 == 2) {
        goto block_4;
    }
    if (temp_t6 == 0) {
        goto block_5;
    }
    if (temp_t6 == 5) {
        goto block_5;
    }
    var_a1 = 5;
block_4:
    var_v0 = func_003439A0(arg0, var_a1);
block_5:
    return var_v0;
}
