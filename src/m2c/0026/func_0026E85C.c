#include "common.h"
#include "m2c_macros.h"

s32 func_0026E85C(void **arg0) {
    void *temp_t6;

    temp_t6 = *arg0;
    return ((s32) (M2C_FIELD(temp_t6, s32 *, 4) - M2C_FIELD(temp_t6, s32 *, 0)) >> 4) * 0xAAAAAAAB;
}
