#include "common.h"

void func_00344728(u8 *);
void func_00344760(u8 *);

void func_0033F8F0(u8 ***p, u8 x)
{
    u8 *q = p[1][16];
    q[1143] = x;
    if (x)
        func_00344728(q);
    else
        func_00344760(q);
}
