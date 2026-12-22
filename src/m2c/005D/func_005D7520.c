#include "common.h"
#include "m2c_macros.h"

void func_005D7520(void *arg0)
{
    if (4.0f < M2C_FIELD(arg0, f32 *, 0x84)) {
        M2C_FIELD(arg0, s8 *, 0x50) = 1;
    }
}
