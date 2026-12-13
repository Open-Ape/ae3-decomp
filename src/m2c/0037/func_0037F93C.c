#include "common.h"

void func_0037A6DC(f32 *, f32);

void func_0037F93C(f32 **p, f32 x)
{
    f32 *q = *p;
    f32 out[4];
    func_0037A6DC(out, x);
    q[69] = out[0];
}
