#include "common.h"
#include "m2c_macros.h"
#include "game/entity/BehindCameraEntity.h"

M2C_UNK cameras_remove();
void MessagePipe_destruct();
M2C_UNK operator_delete();
extern void *Entity_vtable;
extern void *BehindCameraEntity_vtable;

void BehindCameraEntity_delete(BehindCameraEntity *self) {
    void ***var_s0;

    var_s0 = self;
    M2C_FIELD(var_s0, void ***, 0) = &BehindCameraEntity_vtable;
    cameras_remove((s32)self->camera);
    MessagePipe_destruct((u8 *)var_s0 + 0xAC);
    M2C_FIELD(var_s0, void ***, 0) = &Entity_vtable;
    operator_delete(var_s0);
    return;
}
