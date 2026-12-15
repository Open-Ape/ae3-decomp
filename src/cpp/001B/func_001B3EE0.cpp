#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
struct Vec {
    v4si q;
    Vec() {}
    Vec(v4si a) : q(a) {}
    Vec(const Vec &o) : q(o.q) {}
};
struct O { u8 pad[0x40]; v4si q40; v4si q50; u8 pad60[0x20]; v4si q80; };
struct E { u8 pad[0x60]; };
struct T { u8 pad[4]; s32 h4; u8 pad8[0x20]; O *h28; u8 pad2C[0x6B4]; s32 h6E0; u8 pad6E4[0x81C]; E e[2]; };
void func_001B992C(E *, s32, s32, s32, Vec, Vec, Vec) asm("func_001B992C");
extern "C" void func_00180CD4(s32, s32);

extern "C" void func_001B3EE0(T *p, s32 a1, s32 a2, s32 a3)
{
    s32 n = p->h6E0;
    if (n < 2) {
        O *o = p->h28;
        func_001B992C(&p->e[n], p->h4, a2, a3, o->q40, o->q50, o->q80);
        if (++p->h6E0 == 2) {
            func_00180CD4(a1, 3);
        }
    }
}
