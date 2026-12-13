#include "common.h"

void func_003A9320(u32 *p)
{
    if (p[2])
        p[2] -= (u32)p;
    if (p[3])
        p[3] -= (u32)p;
    if (p[4])
        p[4] -= (u32)p;
}
