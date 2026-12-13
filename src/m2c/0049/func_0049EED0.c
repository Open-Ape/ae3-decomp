#include "common.h"
#include "m2c_macros.h"

s32 func_001650E8(s32);                             /* extern */

f32 func_0049EED0(void *arg0) {
    return (f32) func_001650E8(*M2C_FIELD(arg0, s32 **, 0x38));
}
