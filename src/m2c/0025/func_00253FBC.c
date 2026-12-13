#include "common.h"

void func_00253FBC(f32 **p, int x, int y)
{
    f32 *q = *p;
    q[8] = 0;
    q[9] = x - 1;
    q[10] = 0;
    q[11] = y - 1;
    q[12] = 2048 - x / 2;
    q[13] = 2048 - y / 2;
}
