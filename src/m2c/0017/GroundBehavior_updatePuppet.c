#include "common.h"
#include "game/enemies/GroundBehavior.h"

typedef int v4si __attribute__((vector_size(16)));
typedef struct { u8 pad[0x40]; v4si q40; } Q;
typedef struct { u8 pad[0x14]; Q *q; u8 pad2[0x34]; void *h4C; } T;
void Puppet_update(Q *);
v4si NavWalker_move(void *, v4si *);
void Puppet_setPosition(Q *, v4si *);

/* In the puppet state, advances the model and applies the position returned by the navigation walker. */
s32 GroundBehavior_updatePuppet(GroundBehavior *p) {
    v4si a, b;
    Puppet_update(((T *)p->actor)->q);
    a = ((T *)p->actor)->q->q40;
    b = NavWalker_move(((T *)p->actor)->h4C, &a);
    Puppet_setPosition(((T *)p->actor)->q, &b);
    return 0;
}
