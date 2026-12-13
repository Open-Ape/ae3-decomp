#include "common.h"
#include "m2c_macros.h"

void func_002B1238(void *arg0, f32 fparg0)
{
    M2C_FIELD(arg0, s8 *, 0x20) = 1;
    M2C_FIELD(arg0, f32 *, 8) = (f32)(1.0f - fparg0);
}
