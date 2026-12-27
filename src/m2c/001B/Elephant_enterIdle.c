#include "common.h"
#include "game/enemies/Elephant.h"

typedef struct { u8 pad[0x38]; s32 *a; s32 n; } X;
void Puppet_play(void *, s32, s32, s32);

/* bounded table read; inlined, so the bound stays in a register (li; slt) */
static inline s32 TableGet(X *x, s32 i)
{
    if (i < x->n) {
        return x->a[i];
    }
    return 0;
}

/* This probably unused idle entry plays clip 2 and sets a five-second timer without scheduling a state transition. */
s32 Elephant_enterIdle(Elephant *p) {
    Puppet_play(p->body, TableGet(p->table, 2), 0, 0);
    p->timer = 5.0f;
    return 0;
}
