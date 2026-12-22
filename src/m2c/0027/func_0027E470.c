#include "common.h"
#include "m2c_macros.h"

s32 func_00280190(void *arg0, void *);              /* static */

s32 func_0027E470(void *arg0, void *arg1) {
    if (M2C_FIELD(arg0, s32 *, 0x50) == 0) {
        M2C_FIELD(arg0, s32 *, 0x50) = func_00280190(arg1, arg0 + 0x30);
    }
    return M2C_FIELD(arg0, s32 *, 0x50);
}
