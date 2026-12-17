#include "common.h"

extern s32 func_003439A0(void *, s32);

s32 func_00325DB8(u8 *self)
{
    s32 ok = 0;
    if ((*(f32 *)(self + 0xFC) < 0.15f && func_003439A0(*(void **)(self + 0x20), 4)) ||
        func_003439A0(*(void **)(self + 0x20), 5))
        ok = 1;
    return ok;
}
