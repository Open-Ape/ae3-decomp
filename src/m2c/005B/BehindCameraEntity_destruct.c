#include "common.h"
#include "m2c_macros.h"
#include "game/entity/BehindCameraEntity.h"

M2C_UNK cameras_remove(s32);
void MessagePipe_destruct(void *);
extern M2C_UNK Entity_vtable;
extern M2C_UNK BehindCameraEntity_vtable;

void BehindCameraEntity_destruct(BehindCameraEntity *self) {
    self->vtable = &BehindCameraEntity_vtable;
    cameras_remove((s32)self->camera);
    MessagePipe_destruct(&self->messages[0]);
    self->vtable = &Entity_vtable;
}
