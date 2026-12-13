#include "common.h"

void func_005C72D8(u8 *p, int value)
{
    u8 *q;
    p[20] = value;
    q = *(u8 **)(p + 24);
    if (q[296])
        q[1164] = 1;
}
