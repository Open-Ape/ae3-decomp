#include "common.h"
#include "m2c_macros.h"

s64 func_003B7940(s32 arg0, s32 arg1) {
    return M2C_FIELD(((arg1 * 0x10) + arg0), s64 *, 0x840);
}
