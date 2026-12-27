#include "common.h"
#include "m2c_macros.h"
#include "game/entity/RAfterCamEntity.h"

M2C_UNK cameras_remove();
void MessagePipe_destruct();
M2C_UNK operator_delete();
extern void *Entity_vtable;
extern void *RAfterCamEntity_vtable;

void RAfterCamEntity_delete(RAfterCamEntity *self) {
    s32 temp_t6;
    void ***temp_s0;
    void **temp_t7;

    self->vtable = &RAfterCamEntity_vtable;
    temp_t6 = (s32)self->camera;
    if (temp_t6 != 0) {
        cameras_remove(temp_t6);
    }
    temp_s0 = self->path;
    if (temp_s0 != NULL) {
        temp_t7 = *temp_s0;
        if (temp_t7 != NULL) {
            M2C_FIELD(*temp_t7, void (**)(void **), 4)(temp_t7);
        }
        operator_delete(temp_s0);
    }
    MessagePipe_destruct(&self->messages[0]);
    self->vtable = &Entity_vtable;
    operator_delete(self);
}
