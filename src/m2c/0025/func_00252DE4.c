#include "common.h"
#include "m2c_macros.h"

s32 func_00252DE4(void **arg0) {
    void *temp_t7;

    temp_t7 = *arg0;
    return M2C_FIELD(temp_t7, s32 *, 0x2C) == M2C_FIELD(temp_t7, s32 *, 0x1C);
}
