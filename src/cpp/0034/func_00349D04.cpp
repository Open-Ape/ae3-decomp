#include "common.h"

extern s32 D_00697640[];
extern "C" s32 func_0037052C(s32);
extern "C" void func_00362730(s32, s32);

extern "C" void func_00349D04(void *, int index, f32 value)
{
    s32 *slot = (s32 *)((index << 2) + (s32)D_00697640);
    s32 volume = (s32)(value * 127.0f);
    if (func_0037052C(*slot) & 0xFF)
        func_00362730(*slot, volume);
}
