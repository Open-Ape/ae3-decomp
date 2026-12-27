#include "common.h"

typedef struct { u8 pad[0x5EC]; u8 a5EC[0x14]; f32 f600; f32 f604; s32 h608; u8 pad2[8]; void *h614; u8 pad3[0x54]; u8 a66C[4]; } S;
extern f32 game_pictureTime;
extern u8 D_00733B50[];
void hit_level_Machine_dispatch(void *, s32);
void enemy_ActionMachine_dispatch(void *, s32);
void zak_pow_Machine_dispatch(S *, s32);

/* Requests hit recovery, starts a blinking timer with a count of 30 and requests Impulse when the damage animation
 * finishes. */
void PowerLoader_DamageAnimContinuation_run(void *a, void *b, S *p) {
    f32 v;
    hit_level_Machine_dispatch(p->a66C, 2);
    v = game_pictureTime;
    p->f604 = v;
    p->f600 = v;
    p->h614 = D_00733B50;
    p->h608 = 30;
    enemy_ActionMachine_dispatch(p->a5EC, 3);
    zak_pow_Machine_dispatch(p, 8);
}
