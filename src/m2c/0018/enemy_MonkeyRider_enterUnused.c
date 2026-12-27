#include "common.h"
#include "game/enemies/enemy_MonkeyRider.h"

/* Entering the Unused state sets the rider's timer to 0.1 seconds. */
s32 enemy_MonkeyRider_enterUnused(enemy_MonkeyRider *self) {
    self->unknown_2A0 = 0.1f;
    return 0;
}
