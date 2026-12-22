#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00180668(s32);                         /* extern */

s32 func_001AB46C(s32 arg0) {
    s32 temp_a0;
    s32 var_s0;

    var_s0 = 0;
    do {
        temp_a0 = arg0 + (var_s0 * 0x1E0);
        var_s0 += 1;
        func_00180668(temp_a0 + 0x1B00);
    } while (var_s0 < 0x13);
    return 0;
}
