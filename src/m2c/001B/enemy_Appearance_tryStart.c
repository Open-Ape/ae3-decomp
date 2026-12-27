#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef struct { v4si a; v4si b; } L;
typedef struct { s32 x; s32 y; s32 z; s32 w; } R;
typedef struct { u8 pad[0x40]; v4si q40; } Q;
typedef struct { u8 pad[4]; Q *q; u8 pad2[8]; f32 f10; u8 pad3[0xC]; v4si q20; } S;
extern L D_006D5390;
void Puppet_show(Q *, s32);
void effects_playAt(R *, L *, v4si);

/* Starts the action in which an enemy comes out of the water: hides it and lets bubbles rise for one second. */
s32 enemy_Appearance_tryStart(S *p) {
    R out;
    L first;
    L copy;
    v4si q;
    Puppet_show(p->q, 0);
    q = p->q->q40;
    p->q20 = q;
    copy = D_006D5390;
    first = copy;
    effects_playAt(&out, &first, q);
    p->f10 = 1.0f;
    return 1;
}
