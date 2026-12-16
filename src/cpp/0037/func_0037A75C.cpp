#include "common.h"

extern "C" {

f32 func_0037A75C(f32 *p, f32 lo, f32 hi)
{
    return *p = (*p >? lo) <? hi;
}
}
