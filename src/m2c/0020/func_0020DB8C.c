#include "common.h"

void func_0035AB88(void *, void *);
u128 *func_0020D514(void *);
u128 func_0020D49C(u128);
void *func_002D2E58(s32, s128, s128);

void func_0020DB8C(int a, void *p, void *q)
{
    u128 name[2];
    func_0035AB88(name, q);
    u128 *r = func_0020D514(name);
    u128 x = func_0020D49C(r[3]);
    u128 v = r[2];
    func_0035AB88(name, p);
    func_002D2E58((s32)name, v, x);
}
