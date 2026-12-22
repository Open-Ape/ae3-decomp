#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_003F7708();                 /* extern */
M2C_UNK func_003F7D58();                      /* extern */

s32 func_0035E190(s32 *arg0, s32 arg1) {
    s32 temp_a1;
    s32 var_v0;
    void *var_s0;

    temp_a1 = arg1 & 0xFF;
    var_v0 = 0;
    if (*arg0 != 9) {
        goto block_4;
    }
    if (temp_a1 == 0) {
        goto block_5;
    }
    var_s0 = (u8 *)arg0 + 0x90;
    *arg0 = 0xC;
    func_003F7708(var_s0, temp_a1);
    func_003F7D58(var_s0);
block_3:
    var_v0 = 1;
block_4:
    return var_v0;
block_5:
    *arg0 = 0xB;
    goto block_3;
}
