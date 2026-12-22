#include "common.h"
#include "m2c_macros.h"

s32 func_0028598C(void **arg0) {
    void *temp_t7;

    temp_t7 = *arg0;
    return (s32) (M2C_FIELD(temp_t7, s32 *, 4) - M2C_FIELD(temp_t7, s32 *, 0)) >> 2;
}
