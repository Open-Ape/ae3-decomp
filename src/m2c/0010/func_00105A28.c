#include "common.h"
#include "m2c_macros.h"

s32 func_00105A28(s32 arg0, s32 arg1) {
    return M2C_FIELD(((arg1 * 4) + arg0), s32 *, 0x0);
}
