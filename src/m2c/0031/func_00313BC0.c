#include "common.h"
#include "m2c_macros.h"

extern f32 D_00635488;

s32 func_00313BC0(void *self, s32 index)
{
    void *p = *(void **)self;
    f32 start = M2C_FIELD(self + (index << 2), f32 *, 4);
    f32 pos = M2C_FIELD(p, f32 *, 0x100);
    f32 span = D_00635488 * M2C_FIELD(p, f32 *, 0xF8);
    s32 result = 0;
    if (start <= pos && pos < start + span)
        result = 1;
    return result;
}
