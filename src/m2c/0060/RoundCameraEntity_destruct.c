#include "common.h"
#include "m2c_macros.h"
#include "game/entity/RoundCameraEntity.h"

M2C_UNK cameras_remove(s32);
M2C_UNK EntityStateMachineHandle_destruct(M2C_UNK **);
M2C_UNK operator_delete(M2C_UNK **);
M2C_UNK RoundCameraTrigger_destruct(void *);
extern M2C_UNK Entity_vtable;
extern M2C_UNK RoundCameraEntity_vtable;

void RoundCameraEntity_destruct(RoundCameraEntity *self) {
    M2C_UNK **temp_s0;

    self->vtable = &RoundCameraEntity_vtable;
    temp_s0 = self->states;
    if (temp_s0 != NULL) {
        EntityStateMachineHandle_destruct(temp_s0);
        operator_delete(temp_s0);
    }
    cameras_remove((s32)self->camera);
    RoundCameraTrigger_destruct((u8 *)self + 0x110);
    self->vtable = &Entity_vtable;
}
