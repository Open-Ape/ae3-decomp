#include "common.h"

extern "C" s32 func_002460BC();
extern "C" void func_002464B0(void *, s32, f32, f32);

extern "C" void boss_TomoukiTestRobo_virtual_48(u8 *self, f32 value)
{
    if (*(s32 *)(self + 0x58) == 0x7)
        return;
    if (value >= 10.0f)
        func_002464B0(self + 0x1AE0, func_002460BC(), 0.65f, 1.0f);
    else
        func_002464B0(self + 0x1AE0, func_002460BC(), 0.5f, 1.0f);
}
