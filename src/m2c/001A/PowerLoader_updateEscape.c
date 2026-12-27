#include "common.h"
#include "m2c_macros.h"
#include "game/enemies/PowerLoader.h"

M2C_UNK enemyEffect_updateMatrix(void *, s32);
s32 Puppet_getMatrix(s32);

/* Keeps the running effect aligned with the escaping loader while the effect is alive. */
s32 PowerLoader_updateEscape(PowerLoader *self) {
    enemyEffect_updateMatrix(&self->effect, Puppet_getMatrix((s32)self->body));
    return 0;
}
