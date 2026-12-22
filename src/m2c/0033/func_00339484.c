#include "common.h"

typedef struct {
    u128 a;
    u128 b;
    s32 c;
    f32 d;
    f32 e;
    s32 f;
} Arg;

u128 func_003544E0(void *);
u128 func_003392F8(void *);
void func_003531A4(void *, Arg *, s32, s32);

void func_00339484(u8 *self, s32 a1)
{
    Arg arg;
    u128 b = func_003544E0(self);

    arg.a = func_003392F8(self);
    arg.b = b;
    arg.c = 4;
    arg.d = 350.0f;
    arg.e = 0x1.ACEE9Cp-5f;
    arg.f = 0;
    func_003531A4(self + 0x80, &arg, a1, 0);
}
