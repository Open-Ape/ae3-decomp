#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef struct { u8 pad[0x40]; v4si q40; v4si q50; u8 pad2[0x20]; v4si q80; } X;
typedef struct { u8 pad[0x14]; s32 h14; u8 pad2[0x1C]; X *x; u8 pad3[0x6D9]; u8 b711; u8 pad4[0x1BE]; u8 a8D0[4]; } T;
typedef struct { u8 pad[4]; T *t; } S;
s32 enemy_MonkeyRider_initialize(void *, s32, s32, s32, v4si *, v4si *, v4si *, s32);
int zak_ape_ufo_Machine_dispatch(T *, s32);

/* Attempts to place the rider using the UFO transform, marks it aboard and requests boot. */
void enemy_MonkeyUfoRidePart_board(S *p, s32 a, s32 b) {
    T *t = p->t;
    s32 id = t->h14;
    void *out = t->a8D0;
    X *x = t->x;
    struct { v4si m80; v4si m50; v4si m40; } m;
    m.m80 = x->q80;
    m.m50 = x->q50;
    m.m40 = x->q40;
    enemy_MonkeyRider_initialize(out, id, a, b, &m.m40, &m.m50, &m.m80, 0);
    T *owner = p->t;
    owner->b711 = 1;
    zak_ape_ufo_Machine_dispatch(owner, 1);
}
