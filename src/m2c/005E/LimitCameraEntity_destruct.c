#include "common.h"
#include "m2c_macros.h"
#include "game/entity/LimitCameraEntity.h"

M2C_UNK cameras_remove(s32);
void MessagePipe_destruct(void *);
extern M2C_UNK Entity_vtable;
extern M2C_UNK LimitCameraEntity_vtable;

void LimitCameraEntity_destruct(LimitCameraEntity *self) {
    s32 temp_t6;

    self->vtable = &LimitCameraEntity_vtable;
    temp_t6 = (s32)self->camera;
    if (temp_t6 != 0) {
        cameras_remove(temp_t6);
    }
    MessagePipe_destruct(&self->messages[0]);
    self->vtable = &Entity_vtable;
}
