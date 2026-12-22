#include "common.h"
#include "m2c_macros.h"

s32 func_0027F81C(void *arg0) {
    void *temp_t7;

    temp_t7 = M2C_FIELD(arg0, void **, 0x24);
    return (s32) (M2C_FIELD(temp_t7, s32 *, 0x10) - M2C_FIELD(temp_t7, s32 *, 0xC)) >> 2;
}
