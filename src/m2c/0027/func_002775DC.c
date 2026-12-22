#include "common.h"
#include "m2c_macros.h"

s32 func_002775DC(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 0x44) != 0) {
        goto block_2;
    }
    goto block_4;
block_2:
    return M2C_FIELD(M2C_FIELD(arg0, void **, 0xC), s32 *, 4);
block_4:
    return M2C_FIELD(arg0, s32 *, 4) + 0x20;
}
