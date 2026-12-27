#include "common.h"
#include "m2c_macros.h"
#include "game/enemies/enemy_Shield.h"

M2C_UNK Puppet_update();

/* Advances the current shield state, animation, flash, timer and puppet each update. */
s32 enemy_Shield_update(enemy_Shield *self, void *arg1) {
    void **temp_a0;
    void **temp_a0_2;
    void **temp_a0_3;
    void **temp_a0_4;

    temp_a0 = M2C_FIELD(arg1, void ***, 4);
    M2C_FIELD(*temp_a0, s32 (**)(void **, void *, s32), 0x1C)(temp_a0, arg1, M2C_FIELD(arg1, s32 *, 0));
    temp_a0_2 = self->linkA;
    M2C_FIELD(*temp_a0_2, s32 (**)(void **, void *), 0x40)(temp_a0_2, &self->linkA);
    temp_a0_3 = self->linkB;
    M2C_FIELD(*temp_a0_3, s32 (**)(void **, void *), 0x40)(temp_a0_3, &self->linkB);
    temp_a0_4 = self->linkC;
    M2C_FIELD(*temp_a0_4, s32 (**)(void **, void *), 0x40)(temp_a0_4, &self->linkC);
    Puppet_update((s32)self->base_second);
    return 0;
}
