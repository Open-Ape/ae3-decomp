#include "common.h"
#include "m2c_macros.h"
#include "game/enemies/enemy_Shield.h"

M2C_UNK Puppet_preDraw(s32);

/* Prepares the shield puppet for rendering before the draw pass. */
s32 enemy_Shield_preDraw(enemy_Shield *self) {
    Puppet_preDraw((s32)self->base_second);
    return 0;
}
