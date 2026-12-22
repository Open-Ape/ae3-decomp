#include "common.h"
#include "m2c_macros.h"

s32 func_001DC5E4(s32 arg0, void *arg1, s32 *arg2) {
    if (M2C_FIELD(arg1, s32 *, 8) < 0) {
        *arg2 = M2C_FIELD(arg1, s32 *, 0xC);
        return 1;
    }
    return 0;
}
