#include "common.h"
#include "m2c_macros.h"
#include "game/enemies/enemy_Shield.h"

M2C_UNK Puppet_draw(s32);

/* Draws the shield puppet during the render pass. */
s32 enemy_Shield_draw(enemy_Shield *self) {
    Puppet_draw((s32)self->base_second);
    return 0;
}
