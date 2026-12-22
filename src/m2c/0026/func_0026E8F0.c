#include "common.h"
#include "m2c_macros.h"

s32 func_0026E8F0(void **arg0) {
    void *temp_t6;

    temp_t6 = *arg0;
    return ((s32) (M2C_FIELD(temp_t6, s32 *, 0x1C) - M2C_FIELD(temp_t6, s32 *, 0x18)) >> 4) * 0xAAAAAAAB;
}
