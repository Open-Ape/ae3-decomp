#include "common.h"

extern u8 D_0072BFB4, D_00713928[];
void func_00358388(void *, void *, void *);

void func_005B49C4(void *p, u8 **src)
{
    u8 *q = *src;
    q[((int *)q)[-3]] = D_0072BFB4;
    func_00358388(p, D_00713928, *src);
}
