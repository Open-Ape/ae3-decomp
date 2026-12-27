#include "common.h"
#include "m2c_macros.h"
#include "quadword_pair.h"
#include "game/entity/DraggableEntity.h"

void _ZdlPv(void *);
M2C_UNK Scene_deleteModel(s32, s32);
s32 getSceneManager();
s32 SceneManager_find(s32, QuadwordPair);
M2C_UNK EntityStateMachineHandle_destruct(void *);
M2C_UNK PathMotion_destruct(void *);
M2C_UNK DraggableTrigger_destruct(void *);
extern M2C_UNK Entity_vtable;
extern M2C_UNK DraggableEntity_vtable;
extern QuadwordPair D_00717F60;

void DraggableEntity_delete(DraggableEntity *self) {
    void *temp_s0;

    self->vtable = &DraggableEntity_vtable;
    Scene_deleteModel(SceneManager_find(getSceneManager(), COPY_QUADWORD_PAIR(D_00717F60)), (s32)self->model);
    temp_s0 = self->states;
    if (temp_s0 != NULL) {
        EntityStateMachineHandle_destruct(temp_s0);
        _ZdlPv(temp_s0);
    }
    PathMotion_destruct(&self->path[0]);
    DraggableTrigger_destruct((u8 *)self + 0x5C);
    self->vtable = &Entity_vtable;
    _ZdlPv(self);
}
