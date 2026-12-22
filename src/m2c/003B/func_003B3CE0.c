#include "common.h"
#include "m2c_macros.h"

s32 func_003B3CE0(void *arg0, s32 arg1) {
    return M2C_FIELD(arg0, s32 *, 0x18) = (s32) ((M2C_FIELD(arg0, s32 *, 0x18) - (arg1 * 0x10)) & ~0xF);
    return;
}
