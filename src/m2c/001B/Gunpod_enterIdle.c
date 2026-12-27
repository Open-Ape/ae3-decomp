#include "common.h"
#include "game/enemies/Gunpod.h"

typedef struct { u8 pad[0x38]; s32 *a; s32 n; } X;
void Puppet_play(void *, s32, s32, s32);
void Pulse_start(void *);

/* bounded table read; inlined, so the bound stays in a register (li; slt) */
static inline s32 TableGet(X *x, s32 i)
{
    if (i < x->n) {
        return x->a[i];
    }
    return 0;
}

/* Plays the waiting motion and starts the pulse of the wind-up key when the gun becomes idle. */
s32 Gunpod_enterIdle(Gunpod *p) {
    Puppet_play(p->model, TableGet(p->clips, 2), 0, 0);
    Pulse_start(p->a4A0);
    return 0;
}
