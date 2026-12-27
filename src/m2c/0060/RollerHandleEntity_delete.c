#include "common.h"
#include "m2c_macros.h"
#include "quadword_pair.h"
#include "game/entity/RollerHandleEntity.h"

void _ZdlPv(void *);
M2C_UNK Scene_deleteModel(s32, s32);
s32 getSceneManager();
s32 SceneManager_find(s32, QuadwordPair);
M2C_UNK EntityStateMachineHandle_destruct(void *);
M2C_UNK RollerHandleTrigger_destruct(void *);
extern M2C_UNK Entity_vtable;
extern M2C_UNK RollerHandleEntity_vtable;
extern QuadwordPair D_0071C050;
extern QuadwordPair D_0071C070;

void RollerHandleEntity_delete(RollerHandleEntity *self) {
    void *temp_s0;

    self->vtable = &RollerHandleEntity_vtable;
    temp_s0 = self->states;
    if (temp_s0 != NULL) {
        EntityStateMachineHandle_destruct(temp_s0);
        _ZdlPv(temp_s0);
    }
    if ((s32)self->model != 0) {
        Scene_deleteModel(SceneManager_find(getSceneManager(), COPY_QUADWORD_PAIR(D_0071C050)), (s32)self->model);
    }
    if ((s32)self->secondModel != 0) {
        Scene_deleteModel(SceneManager_find(getSceneManager(), COPY_QUADWORD_PAIR(D_0071C070)), (s32)self->secondModel);
    }
    RollerHandleTrigger_destruct((u8 *)self + 0x5C);
    self->vtable = &Entity_vtable;
    _ZdlPv(self);
}
