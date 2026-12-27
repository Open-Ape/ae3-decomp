#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef struct { u128 a, b; } N;
typedef struct { u8 pad[0xA2]; u8 hA2; u8 pad2; s32 hA4; } O;
typedef struct { u8 pad[0x14]; u8 *h14; u8 pad2[0xC]; O *h24; u8 pad3[0x4C4]; s32 h4EC; } S;
extern N D_00732F80;
s32 Puppet_getMatrix(O *);
typedef struct { f32 x, y, z, w; } R;
void effects_playWithMatrix(R *, N *, s32);
void Puppet_show(O *, s32);
s32 getAreaValues(void);
void Variables_setNumber(s32, void *, s32);

/* Plays the destruction effect on each timer callback, hiding the puppet and setting its area variable when the count
 * reaches zero. */
void GroundGenerator_DestructionTimerContinuation_run(s32 a, s32 b, S *s) {
    R r;
    N n = D_00732F80;
    O *o = s->h24;
    effects_playWithMatrix(&r, &n, Puppet_getMatrix(o));
    if (s->h4EC == 0) {
        Puppet_show(o, 0);
        o->hA4 = 0;
        o->hA2 = 0;
        Variables_setNumber(getAreaValues(), s->h14 + 0x10, 1);
    }
}
