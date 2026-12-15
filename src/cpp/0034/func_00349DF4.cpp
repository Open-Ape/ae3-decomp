#include "common.h"

extern "C" {
extern s32 D_00697640[];
s32 func_0037052C(s32);
void func_00362688(s32, u128, s32, s32, f32);
}

extern "C" void func_00349DF4(void *self, u128 name, s32 i)
{
    s32 *slot = &D_00697640[i];

    if (func_0037052C(*slot) & 0xFF)
        func_00362688(*slot, name, 0x40, 0x40, 1.0f);
}
