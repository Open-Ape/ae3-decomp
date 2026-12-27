#include "common.h"
#include "m2c_macros.h"
#include "game/enemies/enemy_Thief.h"

M2C_UNK enemyEffect_updateMatrix(void *, s32);
s32 Puppet_getMatrix(s32);

/* Keeps the running effect aligned with the thief while collecting items. */
s32 enemy_Thief_updateCollection(enemy_Thief *self) {
    enemyEffect_updateMatrix(&self->effect, Puppet_getMatrix((s32)self->body));
    return 0;
}
