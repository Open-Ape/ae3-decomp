#include "common.h"
#include "m2c_macros.h"

s32 func_003AA488(void *arg0, s32 arg1) {
    return M2C_FIELD(M2C_FIELD(arg0, void **, 8), s32 *, 0xF8) + (arg1 * 0x10);
}
