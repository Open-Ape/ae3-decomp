#include "common.h"
#include "m2c_macros.h"
#include "quadword_pair.h"
#include "game/entity/DropableEntity.h"

void _ZdlPv(void *);
M2C_UNK Scene_deleteModel(s32, s32);
s32 getSceneManager();
s32 SceneManager_find(s32, QuadwordPair);
M2C_UNK EntityStateMachineHandle_destruct(void *);
void MessagePipe_destruct(void *);
M2C_UNK EntitySwitches_destruct(void *);
M2C_UNK DropableTrigger_destruct(void *);
extern M2C_UNK Entity_vtable;
extern M2C_UNK DropableEntity_vtable;
extern QuadwordPair D_00718060;

void DropableEntity_delete(DropableEntity *self) {
    void *temp_s0;

    self->vtable = &DropableEntity_vtable;
    Scene_deleteModel(SceneManager_find(getSceneManager(), COPY_QUADWORD_PAIR(D_00718060)), (s32)self->model);
    temp_s0 = self->states;
    if (temp_s0 != NULL) {
        EntityStateMachineHandle_destruct(temp_s0);
        _ZdlPv(temp_s0);
    }
    MessagePipe_destruct(&self->messages[0]);
    EntitySwitches_destruct(&self->visibility);
    DropableTrigger_destruct((u8 *)self + 0x58);
    self->vtable = &Entity_vtable;
    _ZdlPv(self);
}
