#include "common.h"
#include "m2c_macros.h"

s32 func_0027F804(void *arg0) {
    void *temp_t7;

    temp_t7 = M2C_FIELD(arg0, void **, 0x24);
    return (s32) (M2C_FIELD(temp_t7, s32 *, 4) - M2C_FIELD(temp_t7, s32 *, 0)) >> 2;
}
