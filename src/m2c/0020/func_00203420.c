#include "common.h"
#include "m2c_macros.h"

f32 func_0035E6B8();
extern void *D_006477E8;

f32 func_00203420(void)
{
    s32 temp_t7;

    temp_t7 = M2C_FIELD(D_006477E8, s32 *, 0x48);
    if (temp_t7 >= 0) {
        return func_0035E6B8(temp_t7);
    }
    return -1.0f;
}
