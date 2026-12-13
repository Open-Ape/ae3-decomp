#include "common.h"

extern "C" {

void func_005ED720(f32 *p, f32 target, f32 step)
{
    f32 delta = target - p[108];
    if (delta > step)
        delta = step;
    else
        delta = delta >? -step;
    p[108] += delta;
}
}
