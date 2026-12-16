/* matching device: -fforce-addr for instruction scheduling and register allocation. */
#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
struct Vec {
    v4si q;
    Vec() {}
    Vec(v4si a) : q(a) {}
    Vec(const Vec &o) : q(o.q) {}
};
struct N { u128 a, b; };
struct C { u8 pad[8]; s32 h8; };
struct B { u8 pad[0x38]; C *h38; s32 h3C; };
struct Q { u8 pad[0x40]; v4si q40; };
struct T { u8 pad[0x14]; Q *h14; B *h18; u8 pad1C[0xBF8]; u8 hC14[4]; };
extern "C" {
extern N D_006D2350;
void func_00276DF4(void *, s32, s32, s32);
}
extern "C" s32 func_0018C12C(void *, N *, v4si *, f32);

extern "C" s32 func_00197ECC(T *p)
{
    s32 lim = 2;
    B *b = p->h18;
    s32 a;
    if (lim < b->h3C) {
        a = b->h38->h8;
    } else {
        a = 0;
    }
    func_00276DF4(p->h14, a, 0, 0);
    {
        N n;
        v4si q;
        q = p->h14->q40;
        n = D_006D2350;
        func_0018C12C(p->hC14, &n, &q, 1.0f);
    }
    return 0;
}
