#include "common.h"
#include "m2c_macros.h"
#include "game/entity/RoundCameraEntity.h"

M2C_UNK cameras_remove();
M2C_UNK EntityStateMachineHandle_destruct();
M2C_UNK operator_delete();
M2C_UNK RoundCameraTrigger_destruct();
extern M2C_UNK Entity_vtable;
extern M2C_UNK RoundCameraEntity_vtable;

void RoundCameraEntity_delete(RoundCameraEntity *self) {
    M2C_UNK **var_s0;
    M2C_UNK **var_s1;

    var_s1 = self;
    self->vtable = &RoundCameraEntity_vtable;
    var_s0 = self->states;
    if (var_s0 == NULL) {
        goto block_2;
    }
    EntityStateMachineHandle_destruct(var_s0);
    operator_delete(var_s0);
block_2:
    cameras_remove(M2C_FIELD(var_s1, s32 *, 0x12C));
    RoundCameraTrigger_destruct((u8 *)var_s1 + 0x110);
    M2C_FIELD(var_s1, M2C_UNK **, 0) = &Entity_vtable;
    operator_delete(var_s1);
    return;
}
