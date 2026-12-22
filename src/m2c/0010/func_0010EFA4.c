#include "common.h"
#include "m2c_macros.h"

s32 func_0010EFA4(void *arg0, s32 arg1) {
    return M2C_FIELD(((arg1 * 0x10) + M2C_FIELD(arg0, s32 *, 0x1D4)), s32 *, 4);
}
