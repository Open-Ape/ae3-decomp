#include "common.h"
#include "m2c_macros.h"
#include "game/enemies/enemy_EventMotion.h"

M2C_UNK Puppet_endClip(s32, M2C_UNK, M2C_UNK);

/* On an end-clip request, asks the puppet to finish the clips on layers zero and one. */
s32 enemy_EventMotion_endClip(enemy_EventMotion *self) {
    Puppet_endClip(M2C_FIELD(self->owner, s32 *, 0x14), 0, 0);
    Puppet_endClip(M2C_FIELD(self->owner, s32 *, 0x14), 1, 0);
    return 0;
}
