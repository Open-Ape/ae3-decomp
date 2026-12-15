#include "common.h"

extern s32 func_0021B404(s32 a, s32 i);

s32 func_00221104(s32 **o, s32 n)
{
    s32 a = (*o)[n];
    s32 b = *(s32 *)(((u32)(n + 1) << 2) + (u32)*o);
    s32 i;
    for (i = 0; i < 3; i++) {
        if (func_0021B404(a, i) == b) {
            return i;
        }
    }
    return 0;
}
