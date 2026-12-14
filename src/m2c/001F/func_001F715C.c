#include "common.h"

extern double D_006DD040, D_006DD048;
s32 func_001F7C88(s32, s32);

f32 func_001F715C(s32 base, s32 index, f32 offset)
{
    double angle = (func_001F7C88(base + index * 28 + 28, base) + offset) * 0.1903995425f;
    return (f32)(angle - (s32)(angle * D_006DD040) * D_006DD048);
}
