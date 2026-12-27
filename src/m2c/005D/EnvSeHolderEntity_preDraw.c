#include "common.h"
#include "m2c_macros.h"
#include "game/entity/parts.h"
#include "game/entity/EnvSeHolderEntity.h"

M2C_UNK EnvSeHolder_preDraw();
extern s128 D_00718220; /* "iEnvSeHolder" */

void EnvSeHolderEntity_preDraw(EnvSeHolderEntity *self) {
    void *var_s0;

    var_s0 = self;
    if (self->started == 0) {
        EnvSeHolder_preDraw(((Entity *)self)->vtable->query((Entity *)self, D_00718220));
        M2C_FIELD(var_s0, u8 *, 0x84) = 1U;
    }
}
