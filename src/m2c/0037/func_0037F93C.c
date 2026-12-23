#include "common.h"

void Timer_set(f32 *, f32);

void func_0037F93C(f32 **p, f32 x)
{
    f32 *q = *p;
    f32 out[4];
    Timer_set(out, x);
    q[69] = out[0];
}
