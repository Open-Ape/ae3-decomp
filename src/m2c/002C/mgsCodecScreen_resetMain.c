#include "common.h"

typedef struct { s32 v; s32 pad[3]; } E_002CD310;
typedef struct {
    u8 pad0[8];
    E_002CD310 a[14];
    s32 mE8;
} Obj_002CD310;

/* Sets the animation of the radio's main picture back to its beginning. */
void mgsCodecScreen_resetMain(void *unused, Obj_002CD310 *o)
{
    s32 i;
    E_002CD310 *a;
    i = 0;

loop:
    a = o->a;
    a[i].v = 0;
    i++;
    if (i < 3) goto loop;
    for (i = 0; i < 6; i++) {
        o->a[3 + i].v = 0;
    }
    for (i = 0; i < 5; i++) {
        a[9 + i].v = 0;
    }
    o->mE8 = 0;
}
