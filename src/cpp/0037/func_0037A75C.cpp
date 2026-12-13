#include "common.h"

extern "C" {

void func_0037A75C(f32 *p, f32 lo, f32 hi)
{
    *p = (*p >? lo) <? hi;
}
}
