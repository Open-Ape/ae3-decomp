#include "common.h"
#include "m2c_macros.h"

s32 func_006223B0(s32 *arg0) {
    return (s32) (M2C_FIELD(arg0, s32 *, 4) - M2C_FIELD(arg0, s32 *, 0)) >> 2;
}
