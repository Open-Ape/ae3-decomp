#include "common.h"
#include "m2c_macros.h"

s32 func_001A9060(void *arg0) {
    return M2C_FIELD(M2C_FIELD(arg0, void **, 4), u8 *, 0x7D2) ^ 1;
}
