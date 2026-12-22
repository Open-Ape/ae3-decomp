#include "common.h"
#include "m2c_macros.h"

s32 func_0038AA78();              /* extern */
extern M2C_UNK D_00699D38;

s32 func_0054835C(void *arg0) {
    s32 var_a0;

    if (func_0038AA78(&D_00699D38, 4) == 4) {
        M2C_FIELD(arg0, s32 *, 0xAC) = 1;
        goto block_2;
    }
    if (func_0038AA78(&D_00699D38, 4) == 3) {
        M2C_FIELD(arg0, s32 *, 0xAC) = 0;
        goto block_2;
    }
    if (func_0038AA78(&D_00699D38, 0) == 5) {
        var_a0 = M2C_FIELD(arg0, s32 *, 0xAC);
    } else {
        var_a0 = 1;
        if (func_0038AA78(&D_00699D38, 0) != 6) {
block_2:
            var_a0 = -1;
        }
    }
    return var_a0;
}
