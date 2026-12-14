#include "common.h"

s32 func_001F7C88(s32, s32);

f32 func_001F7094(s32 base, s32 index, f32 offset)
{
    double angle = (func_001F7C88(base + index * 28 + 28, base) + offset) * 0.2243994623f;
    return (f32)(angle - (s32)(angle * 0.15915493866300567) * 6.2831854820251465);
}
