#include "common.h"
#include "game/enemies/enemy_EventMotion.h"

s32 zak_gnd_Machine_dispatch(s32, s32);

/* When the motion is over, sends its follow-up event to the ground machine; returns true if it is refused, and the
 * motion machine then goes idle. */
s32 enemy_EventMotion_dispatchFollowUp(enemy_EventMotion *self) {
    return zak_gnd_Machine_dispatch(self->unknown_24, self->unknown_28) == 0;
}
