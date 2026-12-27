#include "common.h"
#include "m2c_macros.h"
#include "game/entity/MagnetCameraEntity.h"

M2C_UNK cameras_remove(s32);
M2C_UNK EntityStateMachineHandle_destruct(M2C_UNK **);
M2C_UNK operator_delete(M2C_UNK **);
extern M2C_UNK Entity_vtable;
extern M2C_UNK MagnetCameraEntity_vtable;

void MagnetCameraEntity_delete(MagnetCameraEntity *self) {
    M2C_UNK **temp_s0;
    s32 temp_t6;

    self->vtable = &MagnetCameraEntity_vtable;
    temp_t6 = (s32)self->camera;
    if (temp_t6 != 0) {
        cameras_remove(temp_t6);
    }
    temp_s0 = self->states;
    if (temp_s0 != NULL) {
        EntityStateMachineHandle_destruct(temp_s0);
        operator_delete(temp_s0);
    }
    self->vtable = &Entity_vtable;
    operator_delete(self);
}
