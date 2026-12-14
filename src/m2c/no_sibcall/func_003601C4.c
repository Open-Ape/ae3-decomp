#include "common.h"

void func_00370560(void *, void *);
void *func_003704E8(void *);
void func_001F0268(void *);

extern u8 D_007140C0[];

void func_003601C4(void *unused, void *x)
{
    func_00370560(x, D_007140C0);
    func_001F0268(func_003704E8(x));
}
