#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));

struct O { virtual void f0(); };
struct P { u8 pad[0xA1]; bool bA1; };
struct Q { u128 a, b, c; };
struct S { u8 pad[4]; P *h4; O *o8; bool bC; s32 i10; u8 pad3[0xC]; u128 v20, v30, v40; v4sf v50; };

extern "C" {
Q *Puppet_getMatrix(P *);

/* Notifies the optional listener, saves the puppet orientation, disables automatic model placement and resets roll
 * before accepting the attack. */
s32 enemy_FlyingAttack_tryStart(S *p)
{
    /* matching device: use the VU constant vector. */
    register v4sf vz asm("vf0");
    Q *q;
    if (p->o8 != 0) {
        p->o8->f0();
    }
    q = Puppet_getMatrix(p->h4);
    p->v20 = q->a;
    /* matching device: reserve the result before finishing the vector copy. */
    register s32 done asm("v0") = 1;
    __asm__("" : "+r"(done));
    p->bC = p->h4->bA1;
    p->v30 = q->b;
    p->i10 = 0;
    /* matching device: preserve the neighboring load and store order. */
    __asm__ volatile("");
    u128 c = q->c;
    p->h4->bA1 = false;
    p->v40 = c;
    p->v50 = vz;
    return done;
}
}
