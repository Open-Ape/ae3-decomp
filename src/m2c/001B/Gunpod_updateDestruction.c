#include "common.h"
#include "m2c_macros.h"
#include "game/enemies/Gunpod.h"

M2C_UNK Gunpod_aim(void *, M2C_UNK);
M2C_UNK Puppet_update(s32);

/* Runs the timer of the explosions while the gun breaks; it still follows the target. */
s32 Gunpod_updateDestruction(Gunpod *self) {
    void **temp_a0;

    temp_a0 = self->link3C4;
    M2C_FIELD(*temp_a0, M2C_UNK (**)(void **, void *), 0x40)(temp_a0, &self->link3C4);
    Puppet_update((s32)self->model);
    Gunpod_aim(self, 0);
    return 0;
}
