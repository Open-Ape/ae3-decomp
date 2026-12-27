#include "common.h"
#include "m2c_macros.h"
#include "game/enemies/Gunpod.h"

M2C_UNK ClutAnimation_update();
struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);

/* Moves the gun on by one frame: its state, the flash after a hit and the color animation of its wind-up key. */
s32 Gunpod_update(Gunpod *self, void *arg1) {
    void **temp_a0;
    void **temp_a0_2;

    temp_a0 = M2C_FIELD(arg1, void ***, 4);
    M2C_FIELD(*temp_a0, s32 (**)(void **, void *, s32), 0x1C)(temp_a0, arg1, M2C_FIELD(arg1, s32 *, 0));
    temp_a0_2 = self->link398;
    M2C_FIELD(*temp_a0_2, s32 (**)(void **, void *), 0x40)(temp_a0_2, &self->link398);
    self->unknown_520 = (f32) self->unknown_4AC;
    ClutAnimation_update((u8 *)self + 0x4D0);
    return 0;
}
