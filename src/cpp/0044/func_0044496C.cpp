#include "common.h"

extern "C" s32 func_002460BC();
extern "C" void func_002464B0(void *, s32, f32, f32);

extern "C" void func_0044496C(u8 *self, f32 value)
{
    if (*(s32 *)(self + 0x68) == 0x10)
        return;
    if (value >= 10.0f)
        func_002464B0(self + 0x1CA0, func_002460BC(), 0.7f, 1.25f);
    else
        func_002464B0(self + 0x1CA0, func_002460BC(), 0.5f, 1.0f);
}
