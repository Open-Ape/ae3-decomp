#include "common.h"
#include "m2c_macros.h"

s32 func_0010E310(s32 *arg0, s32 arg1) {
    return M2C_FIELD(((arg1 * 4) + *arg0), s32 *, 0x20);
}
