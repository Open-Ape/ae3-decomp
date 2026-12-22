#include "common.h"
#include "m2c_macros.h"

s32 func_0020B470();                                /* extern */

void func_0020B3B8(void **arg0) {
    void *temp_t6;

    if (func_0020B470(arg0) != 0) {
        temp_t6 = *arg0;
        M2C_FIELD(temp_t6, s32 *, 0x54) = (s32) (M2C_FIELD(temp_t6, s32 *, 0x54) - 1);
    }
}
