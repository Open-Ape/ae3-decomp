#include "common.h"

extern f32 func_0023CAC8(s32, s32);
extern f32 func_0023CAE8(s32, s32);
extern f32 D_00635488;

s32 func_0037F044(void *self)
{
    s32 id = (**(s32 ***)self)[0xFC / 4];
    if (id) {
        f32 a = func_0023CAC8(id, 0);
        f32 b = func_0023CAE8(id, 0);
        if (b - 2.0f * D_00635488 <= a)
            return 1;
    }
    return 0;
}
