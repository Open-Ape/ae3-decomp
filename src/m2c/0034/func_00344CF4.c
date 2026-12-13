#include "common.h"
#include "m2c_macros.h"

s32 func_003439A0(void *, M2C_UNK);

s32 func_00344CF4(void *arg0) {
    s32 var_a0;

    var_a0 = 0;
    if (func_003439A0(arg0, 5) != 0) {
        var_a0 = M2C_FIELD(arg0, u8 *, 0x850) != 0;
    }
    return var_a0;
}
