#include "common.h"

void func_003A8738(u32 *p)
{
    if (p[8])
        p[8] -= (u32)p;
    if (p[9])
        p[9] -= (u32)p;
    if (p[10])
        p[10] -= (u32)p;
}
