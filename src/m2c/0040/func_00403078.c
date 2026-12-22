#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00402FF8(s32);                         /* extern */

s32 func_00403078(void) {
    s32 var_s0;

    var_s0 = 0;
    do {
        func_00402FF8(var_s0);
        var_s0 += 1;
    } while (var_s0 < 0x20);
    return 0;
}
