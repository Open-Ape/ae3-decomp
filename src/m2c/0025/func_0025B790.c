#include "common.h"

void func_0025B66C(void *, u128 *);
void func_0025B790(u8 *p, u128 *v, int i)
{
    *(u128 *)(p + 0x220) = *v;
    *(u8 **)(p + 0x230) = p + 4 + i * 16;
    *(int *)(p + 0x214) = 1;
    func_0025B66C(p, v);
}
