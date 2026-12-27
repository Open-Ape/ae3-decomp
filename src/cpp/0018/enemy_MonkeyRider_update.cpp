#include "common.h"
#include "game/enemies/enemy_MonkeyRider.h"

typedef int v4si __attribute__((vector_size(16)));
struct Name { v4si a, b; };
struct Matrix_00277E6C {
    s128 r[4];
    Matrix_00277E6C(void *, const void *);
};
struct A;
struct O { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual void f6(); virtual s32 f7(A *, s32); };
struct A { s32 h0; O *o; };

extern "C" {
extern Name D_006D0280;
Matrix_00277E6C Puppet_markMatrixByName(void *, const Name &);
void enemyEffect_updateMatrix(void *, Matrix_00277E6C *);
void Puppet_update(void *);

/* Steps the rider state and, if a puppet exists, aligns the lamp effect to its mark and advances the puppet. */
s32 enemy_MonkeyRider_update(enemy_MonkeyRider *p, A *a)
{
    a->o->f7(a, a->h0);
    if (p->anim != NULL) {
        Matrix_00277E6C m = Puppet_markMatrixByName(p->anim, Name(D_006D0280));
        enemyEffect_updateMatrix((u8 *)&p->a2F0, &m);
        Puppet_update(p->anim);
    }
    return 0;
}
}
