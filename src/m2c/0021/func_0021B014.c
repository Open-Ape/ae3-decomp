#include "common.h"
#include "m2c_macros.h"

s32 func_0021B014(void *arg0) {
    s32 temp_t7;

    temp_t7 = M2C_FIELD(M2C_FIELD(arg0, void **, 4), s32 *, 0xC);
    if (M2C_FIELD(arg0, s32 *, 0xC) != temp_t7) {
        M2C_FIELD(arg0, s32 *, 0xC) = temp_t7;
        M2C_FIELD(arg0, s32 *, 8) = 0;
    }
    return M2C_FIELD(arg0, s32 *, 8);
}
