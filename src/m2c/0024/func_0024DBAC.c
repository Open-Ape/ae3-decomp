#include "common.h"
#include "m2c_macros.h"

s32 func_0024DBAC(void **arg0) {
    void *temp_t7;

    temp_t7 = *arg0;
    return (u32) M2C_FIELD(temp_t7, u32 *, 0xC) >= (u32) ((s32) (M2C_FIELD(temp_t7, s32 *, 4) - M2C_FIELD(temp_t7, s32 *, 0)) >> 4);
}
