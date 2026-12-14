#include "common.h"

extern "C" f32 func_001065E0(f32 x, f32 lo, f32 hi)
{
    return (((x - lo) / (hi - lo)) >? 0.0f) <? 1.0f;
}
