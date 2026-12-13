#include "common.h"
#include "m2c_macros.h"

f32 func_0038DDF0(void *arg0, s32 arg1) {
    return (f32) M2C_FIELD(((arg1 * 0x18) + M2C_FIELD(arg0, s32 *, 8)), u8 *, 7) * 0.0078125f;
}
