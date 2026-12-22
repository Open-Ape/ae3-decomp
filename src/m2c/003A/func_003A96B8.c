#include "common.h"
#include "m2c_macros.h"

s32 func_003A96B8(void *arg0, s32 arg1) {
    return M2C_FIELD(M2C_FIELD(arg0, void **, 8), s32 *, 0x38) + (arg1 * 0x10);
}
