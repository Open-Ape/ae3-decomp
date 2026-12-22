#include "common.h"
#include "m2c_macros.h"

s32 func_002775BC(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 0x44) != 0) {
        goto block_2;
    }
    goto block_4;
block_2:
    return M2C_FIELD(M2C_FIELD(arg0, void **, 8), s32 *, 4);
block_4:
    return M2C_FIELD(arg0, s32 *, 0) + 0x20;
}
