#include "common.h"
#include "m2c_macros.h"
#include "game/enemies/enemy_Camera.h"

/* Advances the timer action each frame during the camera's destruction. */
s32 enemy_Camera_updateDestruction(enemy_Camera *self) {
    void **temp_a0;

    temp_a0 = self->unknown_614;
    M2C_FIELD(*temp_a0, M2C_UNK (**)(void **, void *), 0x40)(temp_a0, &self->unknown_614);
    return 0;
}
