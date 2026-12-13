#include "common.h"

void func_003A8860(u32 *p)
{
    if (p[2])
        p[2] -= (u32)p;
    if (p[4])
        p[4] -= (u32)p;
    if (p[6])
        p[6] -= (u32)p;
}
