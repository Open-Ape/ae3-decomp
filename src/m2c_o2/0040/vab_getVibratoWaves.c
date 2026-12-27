#include "common.h"
typedef struct { s32 a; s32 b; void *c; } In;
typedef struct { s32 f0[8]; In in; } S44;
extern S44 D_0074F840[];
/* Gives count, base and list of offsets of the vibrato waves of a bank, which its tones select by number; called when
 * a player is made. */
void *vab_getVibratoWaves(s32 i, s32 *a, s32 *b) {
    S44 *e = &D_0074F840[i];
    In *p = &e->in;
    s32 x = p->a;
    s32 y = p->b;
    *a = x;
    *b = y;
    return p->c;
}
