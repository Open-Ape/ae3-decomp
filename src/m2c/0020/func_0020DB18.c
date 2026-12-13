#include "common.h"

void func_0035AB88(void *, void *);
u128 *func_0020D514(void *);
u128 func_0020D49C(u128);
int func_002EA4D8(void *, u128, u128);

void func_0020DB18(int a, void *p, int c, void *q)
{
    u128 name[2];
    func_0035AB88(name, q);
    u128 *r = func_0020D514(name);
    u128 x = func_0020D49C(r[3]);
    u128 v = r[2];
    func_0035AB88(name, p);
    func_002EA4D8(name, v, x);
}
