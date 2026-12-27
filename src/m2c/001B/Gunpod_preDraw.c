#include "common.h"
#include "m2c_macros.h"
#include "game/enemies/Gunpod.h"

M2C_UNK Zenmai_preDraw();
M2C_UNK Puppet_onLocalMatricesChanged();
M2C_UNK Puppet_replaceTextureNumber();
struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);
M2C_UNK Puppet_preDraw();

/* Prepares the gun and its wind-up key for drawing in every frame, with the current colors of its color animation. */
s32 Gunpod_preDraw(Gunpod *self) {
    void *var_s0;

    var_s0 = self;
    Puppet_replaceTextureNumber((s32)self->model, self->unknown_510, M2C_FIELD((u8 *)var_s0 + (self->unknown_50C << 3), s32 *, 0x500));
    Zenmai_preDraw(var_s0 + 0x400);
    Puppet_onLocalMatricesChanged(M2C_FIELD(var_s0, s32 *, 0x10));
    Puppet_preDraw(M2C_FIELD(var_s0, s32 *, 0x10));
    return 0;
}
