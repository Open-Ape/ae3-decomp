#include "common.h"
#include "game/enemies/enemy_Camera.h"

typedef struct { u8 pad[0x38]; s32 *a; s32 n; } X;
void enemy_ActionMachine_dispatch(void *, s32);
void Puppet_play(void *, s32, s32, s32);

/* bounded table read; inlined, so the bound stays in a register (li; slt) */
static inline s32 TableGet(X *x, s32 i)
{
    if (i < x->n) {
        return x->a[i];
    }
    return 0;
}

/* Cancels movement and animation actions, plays motion slot 2 and starts a three-second wait on entering Generation. */
s32 enemy_Camera_enterGeneration(enemy_Camera *p) {
    *(s32 *)&p->firstTime = 0;
    enemy_ActionMachine_dispatch((u8 *)&p->first, 1);
    p->clip_time = 0;
    enemy_ActionMachine_dispatch((u8 *)&p->a5B8, 1);
    Puppet_play(p->body, TableGet(p->table, 2), 0, 0);
    p->unknown_7DC = 3.0f;
    return 0;
}
