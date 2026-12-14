#include "common.h"
extern f32 D_00635488;

void func_00619918(f32 *values)
{
    values[0] += D_00635488;
    values[1] += values[2];
    if (values[1] > 1.0f)
        values[1] = 1.0f;
    else if (values[1] < 0.0f)
        values[1] = 0.0f;
}
