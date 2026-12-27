#include "common.h"

typedef struct {
    u8 pad[0x30];
    void *anim;
    u8 pad34[0x7B8 - 0x34];
    s32 state;
} Actor;

u8 Puppet_isOnScreen(void *, s32);
s32 zak_btk_Machine_dispatch(Actor *, s32);

/* When the approach ends, requests impulse in mode 2 or while on screen and escape otherwise. */
void enemy_Butanko_ApproachMoveContinuation_run(s32 a0, s32 a1, Actor *self) {
    if (self->state == 2 || Puppet_isOnScreen(self->anim, 0) != 0)
        zak_btk_Machine_dispatch(self, 10);
    else
        zak_btk_Machine_dispatch(self, 7);
}
