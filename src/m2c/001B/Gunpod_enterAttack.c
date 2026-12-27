#include "common.h"
#include "game/enemies/Gunpod.h"

/* Begins the attack of the gun: a round of 5 seconds, in which it aims first and then fires every 0.1 seconds. */
s32 Gunpod_enterAttack(Gunpod *self) {
    self->timer = 5.0f;
    self->interval = (f32) 0.1f;
    return 0;
}
