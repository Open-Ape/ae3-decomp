#include "common.h"
#include "m2c_macros.h"
#include "quadword_pair.h"
#include "game/entity/ScalesEntity.h"

void _ZdlPv(void *);
M2C_UNK CollisionBody_destruct(void *);
M2C_UNK Scene_deleteModel(s32, s32);
s32 getSceneManager();
s32 SceneManager_find(s32, QuadwordPair);
M2C_UNK EntityStateMachineHandle_destruct(void *);
M2C_UNK ScalesTrigger_destruct(void *);
extern M2C_UNK Entity_vtable;
extern M2C_UNK ScalesEntity_vtable;
extern QuadwordPair D_0071C900;

void ScalesEntity_delete(ScalesEntity *self) {
    void *temp_s0;
    void *temp_s0_2;

    self->vtable = &ScalesEntity_vtable;
    temp_s0 = self->collision;
    if (temp_s0 != NULL) {
        CollisionBody_destruct(temp_s0);
        _ZdlPv(temp_s0);
        self->collision = NULL;
    }
    if ((s32)self->model != 0) {
        Scene_deleteModel(SceneManager_find(getSceneManager(), COPY_QUADWORD_PAIR(D_0071C900)), (s32)self->model);
    }
    temp_s0_2 = self->states;
    if (temp_s0_2 != NULL) {
        EntityStateMachineHandle_destruct(temp_s0_2);
        _ZdlPv(temp_s0_2);
    }
    ScalesTrigger_destruct((u8 *)self + 0x218);
    self->vtable = &Entity_vtable;
    _ZdlPv(self);
}
