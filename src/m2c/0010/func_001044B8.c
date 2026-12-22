#include "common.h"
#include "m2c_macros.h"

f32 func_001044B8(void *arg0, s32 arg1) {
    if (arg1 != 0) {
        return M2C_FIELD(arg0, f32 *, 0x68);
    }
    return M2C_FIELD(arg0, f32 *, 0x64);
}
