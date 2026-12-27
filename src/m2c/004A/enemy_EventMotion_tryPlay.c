#include "common.h"
#include "m2c_macros.h"
#include "game/enemies/enemy_EventMotion.h"

M2C_UNK Puppet_play(s32, s32, M2C_UNK, M2C_UNK);

/* On a play request, starts the selected clip on layer zero; without a clip it refuses and the motion machine stays
 * idle. */
s32 enemy_EventMotion_tryPlay(enemy_EventMotion *self) {
    s32 temp_t7;
    s32 var_v0;

    var_v0 = 0;
    temp_t7 = self->unknown_2C;
    if (temp_t7 != 0) {
        Puppet_play(M2C_FIELD(self->owner, s32 *, 0x14), temp_t7, 0, 0);
        var_v0 = 1;
    }
    return var_v0;
}
