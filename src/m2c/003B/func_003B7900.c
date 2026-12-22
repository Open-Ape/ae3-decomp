#include "common.h"
#include "m2c_macros.h"

s32 func_003B7900(s32 arg0, s32 arg1, s64 arg2) {
    M2C_FIELD(((arg1 * 0x10) + arg0), s64 *, 0x838) = arg2;
    return 0;
}
