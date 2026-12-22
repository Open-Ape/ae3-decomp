#include "common.h"
#include "m2c_macros.h"

u8 func_00275ED4(void *arg0, s32 arg1) {
    u8 var_v0;

    if (!(arg1 & 0xFF)) {
        goto block_2;
    }
    goto block_4;
block_2:
    return M2C_FIELD(arg0, u8 *, 0x175);
block_4:
    var_v0 = 0;
    if (M2C_FIELD(arg0, u8 *, 0x175) == 0) {
        goto block_6;
    }
    var_v0 = M2C_FIELD(arg0, s32 *, 0xD4) != 0;
block_6:
    return var_v0;
}
