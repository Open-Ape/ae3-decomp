#include "common.h"
#include "m2c_macros.h"

s32 func_0026E984(void **arg0) {
    void *temp_t6;

    temp_t6 = *arg0;
    return ((s32) (M2C_FIELD(temp_t6, s32 *, 0x34) - M2C_FIELD(temp_t6, s32 *, 0x30)) >> 4) * 0xAAAAAAAB;
}
