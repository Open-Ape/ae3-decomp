#include "common.h"
#include "game/enemies/enemy_Move2.h"

s32 zak_gnd_Machine_dispatch(s32, s32);

/* When completion is requested, sends the configured ground event and allows the movement action to finish. */
s32 enemy_Move2_tryComplete(enemy_Move2 *self) {
    zak_gnd_Machine_dispatch(self->unknown_8, self->unknown_C);
    return 1;
}
