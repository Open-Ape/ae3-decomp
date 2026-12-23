#include "common.h"

extern "C" {

f32 Timer_clamp(f32 *p, f32 lo, f32 hi)
{
    return *p = (*p >? lo) <? hi;
}
}
