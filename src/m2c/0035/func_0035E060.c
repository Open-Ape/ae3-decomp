#include "common.h"
#include "m2c_macros.h"

M2C_UNK Sg2ExStAdpcmOpenFake(s32);                  /* extern */
M2C_UNK func_003F7CC8(s32);                         /* extern */

s32 func_0035E060(s32 arg0) {
    s32 temp_s0;

    temp_s0 = arg0 + 0x90;
    Sg2ExStAdpcmOpenFake(temp_s0);
    func_003F7CC8(temp_s0);
    return 1;
}
