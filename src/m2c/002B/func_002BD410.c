#include "common.h"
#include "m2c_macros.h"

extern void *D_00692720;

void func_002BD410(s128 arg0)
{
    if (D_00692720 != NULL) {
        M2C_FIELD(D_00692720, s128 *, 0x120) = arg0;
        M2C_FIELD(D_00692720, f32 *, 0x13C) = (f32)5.0f;
    }
}
