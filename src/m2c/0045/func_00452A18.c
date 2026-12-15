#include "common.h"

typedef struct {
    u8 m0[0x40];
    u8 m40[0x40];
} Pair;

void func_00441F40(void *);
void func_0036F5F4(Pair *, u128, u128, u128, s32);

void func_00452A18(Pair *p, u128 a, u128 b, u128 c, s32 d)
{
    func_00441F40(p);
    func_00441F40(p->m40);
    func_0036F5F4(p, a, b, c, d);
}
