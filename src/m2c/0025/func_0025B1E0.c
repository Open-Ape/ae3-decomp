#include "common.h"
#include "m2c_macros.h"

s32 func_0025B1E0(void *arg0) {
    s32 temp_t7;

    temp_t7 = M2C_FIELD(arg0, s32 *, 0x40);
    return M2C_FIELD(((((temp_t7 * 8) + M2C_FIELD(((temp_t7 * 4) + arg0), s32 *, 0x44)) * 4) + arg0), s32 *, 0x64);
}
