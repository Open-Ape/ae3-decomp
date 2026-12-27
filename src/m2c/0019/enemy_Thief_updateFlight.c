#include "common.h"
#include "game/enemies/enemy_Thief.h"

s32 Puppet_getMatrix(s32);

/* Keeps the running effect aligned with the puppet while fleeing. */
s32 enemy_Thief_updateFlight(enemy_Thief *self) {
    enemyEffect_updateMatrix(&self->effect, Puppet_getMatrix((s32)self->body));
    return 0;
}
