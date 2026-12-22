#include "common.h"
#include "m2c_macros.h"

s32 func_003A75F0(void *arg0, s32 arg1) {
    return M2C_FIELD(M2C_FIELD(arg0, void **, 0x10), s32 *, 0x10) + (arg1 << 6);
}
