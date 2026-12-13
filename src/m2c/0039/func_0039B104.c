#include "common.h"

void func_0039B104(u8 *p, u8 flag)
{
    p[4] = flag;
    if (flag)
        *(f32 *)(p + 8) = 0;
    else {
        *(f32 *)(p + 8) = 0.5f;
        *(int *)(p + 12) = 0;
    }
}
