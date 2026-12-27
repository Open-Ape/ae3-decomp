#include "common.h"
#include "m2c_macros.h"
#include "game/enemies/GroundGenerator.h"

M2C_UNK Puppet_update(s32);

/* Advances the flash and animation actions and updates the puppet each frame during the damage reaction. */
s32 GroundGenerator_updateDamage(GroundGenerator *self) {
    void **temp_a0;
    void **temp_a0_2;

    temp_a0 = self->unknown_4C0;
    M2C_FIELD(*temp_a0, M2C_UNK (**)(void **, void *), 0x40)(temp_a0, &self->unknown_4C0);
    temp_a0_2 = (void **)self->ctrl;
    M2C_FIELD(*temp_a0_2, M2C_UNK (**)(void **, void *), 0x40)(temp_a0_2, &self->ctrl);
    Puppet_update((s32)self->resource);
    return 0;
}
