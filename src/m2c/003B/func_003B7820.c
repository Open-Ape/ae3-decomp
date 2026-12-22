#include "common.h"
#include "m2c_macros.h"

u32 func_003B88B8(void *arg0, s32 arg1, s32 arg2); /* static */

u32 func_003B7820(void *arg0) {
    return func_003B88B8(M2C_FIELD(arg0, void **, 0x81C), 0, 0);
}
