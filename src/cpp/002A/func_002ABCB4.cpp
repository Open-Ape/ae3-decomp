#include "common.h"
extern "C" int func_0029157C();
extern "C" f32 func_0038DDF0(void *, s32);

extern "C" f32 func_002ABCB4(u8 *self)
{
    u8 *flags = (u8 *)func_0029157C();
    if (flags[2])
        return func_0038DDF0(*(void **)(self + 0x58), 0);
    return func_0038DDF0(*(void **)(self + 0x40), 0);
}
