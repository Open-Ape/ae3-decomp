#include "common.h"
#include "m2c_macros.h"
#include "game/enemies/GroundGenerator.h"

M2C_UNK EnemyGenerator_update(void *);
struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);
M2C_UNK Puppet_update(void *);

/* Advances the animation action, spawn schedule and puppet each frame during generation. */
s32 GroundGenerator_updateGeneration(GroundGenerator *self) {
    void **temp_a0;

    temp_a0 = (void **)self->ctrl;
    M2C_FIELD(*temp_a0, M2C_UNK (**)(void **, void *), 0x40)(temp_a0, &self->ctrl);
    EnemyGenerator_update(&self->source);
    Puppet_update(self->resource);
    return 0;
}
