#include "common.h"
#include "game/enemies/enemy_Thief.h"

s32 Puppet_getMatrix(s32);

/* Moves the running effect with the puppet and lets the thief be told again each frame that a wall blocks its dash. */
s32 enemy_Thief_updateImpulse(enemy_Thief *self) {
    self->flag = 0;
    enemyEffect_updateMatrix(&self->effect, Puppet_getMatrix((s32)self->body));
    return 0;
}
