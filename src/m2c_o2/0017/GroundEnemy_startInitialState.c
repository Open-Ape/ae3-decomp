#include "common.h"

typedef struct { u8 pad[0x38]; s32 *a; s32 n; } X;
typedef struct { u8 pad[0x690]; s32 h690; s32 h694; } Y;
typedef struct { u8 pad[0x14]; void *h14; X *x; u8 pad2[0x48]; s32 h64; s32 h68; u8 pad3[4]; Y *y; u8 a74[4]; } S;
void Puppet_play(void *, s32, s32, s32);
int zak_gnd_Machine_dispatch(void *, s32);

/* Inlining keeps the table limit in a register. */
static inline s32 TableGet(X *x, s32 i)
{
    if (i < x->n) {
        return x->a[i];
    }
    return 0;
}

/* Applies the entrance and exit settings at startup, then requests appearance or plays the idle motion and requests
 * idle for entrance type zero. */
void GroundEnemy_startInitialState(S *p) {
    void *record = p->y;
    s32 state = p->h64;
    s32 value = p->h68;
    ((Y *)record)->h690 = state;
    ((Y *)record)->h694 = value;
    record = p->x;
    state = p->h64 == 0;
    if (state) {
        Puppet_play(p->h14, TableGet(record, 2), 0, 0);
        zak_gnd_Machine_dispatch(p->a74, 11);
    } else {
        zak_gnd_Machine_dispatch(p->a74, 1);
    }
}
