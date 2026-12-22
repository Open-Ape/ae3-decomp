#include "common.h"
#include "m2c_macros.h"

s32 func_0027757C(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 0x44) != 0) {
        return *M2C_FIELD(arg0, s32 **, 8);
    }
    return M2C_FIELD(arg0, s32 *, 0);
}
