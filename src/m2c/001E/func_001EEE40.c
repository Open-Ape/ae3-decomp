#include "common.h"
#include "m2c_macros.h"

s32 func_00370488();

s32 func_001EEE40(void *arg0) {
    return M2C_FIELD(arg0, s32 *, 0xC) = func_00370488(arg0);
}
