#include "common.h"

typedef struct { u128 a, b; } N;
typedef int v4si __attribute__((vector_size(16)));
typedef v4si R;
typedef struct { u8 pad[0x10]; u8 h10[0x790]; R q7A0; u8 pad2[0xC]; u8 h7BC; } T;
typedef struct { u8 pad[4]; T *t; } A;
extern N D_006D0E50;
s32 *getStageValues(void);
N *Variables_getText(N *, s32 *, N *);
void enemy_Butanko_enterMesh(void *, s32);
int zak_btk_Machine_dispatch(T *, s32);

/* Reads the landing point and requests appearance if configured, otherwise attempts to start navigation and requests
 * idle. */
void ButankoEnemyPart_start(A *a) {
    T *s = a->t;
    T *t;
    s32 *x = getStageValues();
    N n = D_006D0E50;
    N r;
    Variables_getText(&r, x, &n);
    v4si v = (v4si)r.a;
    /* matching device: load the key before reloading the target pointer. */
    asm("" : "+r"(v) : : "memory");
    t = a->t;
    /* matching device: delay the member address calculation. */
    asm("" : "+r"(t));
    s->q7A0 = v;
    if (t->h7BC == 0) {
        enemy_Butanko_enterMesh(t->h10, 1);
        zak_btk_Machine_dispatch(a->t, 9);
    } else {
        zak_btk_Machine_dispatch(t, 1);
    }
}
