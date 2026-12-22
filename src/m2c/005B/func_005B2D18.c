#include "common.h"
#include "m2c_macros.h"

void func_005B2D18(void *arg0, void *arg1)
{
    void *p = M2C_FIELD(arg0, void **, 0xC);
    p = M2C_FIELD(p, void **, 0x34);
    if (M2C_FIELD(p, s32 *, 0x58) == 2) {
        M2C_FIELD(arg1, f32 *, 0x230) = 3.141592264f;
        M2C_FIELD(arg1, s32 *, 0x21C) &= ~0x40;
    }
}
