#include "common.h"

void func_0033A950(u8 **p, u8 x)
{
    u8 *q = *p;
    if (q) {
        ((u8 *)p)[32] = x;
        q[48] = (x & ((u8 *)p)[16]) != 0;
    }
}
