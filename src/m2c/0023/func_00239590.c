#include "common.h"

f32 func_00239590(f32 a, f32 b, f32 x)
{
    f32 v;
    if (x < 0)
        return 0;
    if (x < a) {
        v = x / a;
        return v * v;
    }
    if (x < b) {
        v = 1.0f - (x - a) / (b - a);
        return v * v;
    }
    return 0;
}
