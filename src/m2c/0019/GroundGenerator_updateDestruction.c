#include "common.h"
#include "m2c_macros.h"
#include "game/enemies/GroundGenerator.h"

/* Advances the effect timer on each frame of the ground generator's destruction. */
s32 GroundGenerator_updateDestruction(GroundGenerator *self) {
    void **temp_a0;

    temp_a0 = self->unknown_4EC;
    M2C_FIELD(*temp_a0, M2C_UNK (**)(void **, void *), 0x40)(temp_a0, &self->unknown_4EC);
    return 0;
}
