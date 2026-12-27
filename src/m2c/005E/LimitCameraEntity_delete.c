#include "common.h"
#include "m2c_macros.h"
#include "game/entity/LimitCameraEntity.h"

M2C_UNK cameras_remove();
void MessagePipe_destruct();
M2C_UNK operator_delete();
extern M2C_UNK Entity_vtable;
extern M2C_UNK LimitCameraEntity_vtable;

void LimitCameraEntity_delete(LimitCameraEntity *self) {
    M2C_UNK **var_s0;
    s32 temp_t6;

    self->vtable = &LimitCameraEntity_vtable;
    var_s0 = self;
    temp_t6 = (s32)self->camera;
    if (temp_t6 == 0) {
        goto block_2;
    }
    cameras_remove(temp_t6);
block_2:
    MessagePipe_destruct((u8 *)var_s0 + 0x1D0);
    M2C_FIELD(var_s0, M2C_UNK **, 0) = &Entity_vtable;
    operator_delete(var_s0);
    return;
}
