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
void Elephant_MonkeyRider_initialize(E *, s32, s32, s32, Vec, Vec, Vec) asm("Elephant_MonkeyRider_initialize");
extern "C" void zak_zou_Machine_dispatch(s32, s32);

/* Puts a monkey on the next free seat of the elephant robot; when both seats are taken the state machine gets event 3. */
extern "C" void Elephant_board(T *p, s32 a1, s32 a2, s32 a3)
{
    s32 n = p->h6E0;
    if (n < 2) {
        O *o = p->h28;
        Elephant_MonkeyRider_initialize(&p->e[n], p->h4, a2, a3, o->q40, o->q50, o->q80);
        if (++p->h6E0 == 2) {
            zak_zou_Machine_dispatch(a1, 3);
        }
    }
}
