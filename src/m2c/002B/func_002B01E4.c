#include "common.h"
#include "m2c_macros.h"

void func_002B01E4(void *arg0, s32 arg1)
{
    if (!(arg1 & 0xFF)) {
        M2C_FIELD(arg0, s8 *, 0x14) = 0;
        M2C_FIELD(arg0, s8 *, 0x15) = 0;
        M2C_FIELD(arg0, s32 *, 8) = 0;
        M2C_FIELD(arg0, f32 *, 0x18) = 1.0f;
    }
}
