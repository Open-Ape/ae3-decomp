#include "common.h"
#include "m2c_macros.h"
#include "quadword_pair.h"
#include "game/entity/CannonEntity.h"

void _ZdlPv(void *);
M2C_UNK Scene_deleteModel(s32, s32);
s32 getSceneManager();
s32 SceneManager_find(s32, QuadwordPair);
M2C_UNK EntityStateMachineHandle_destruct(void *);
extern M2C_UNK Entity_vtable;
extern M2C_UNK CannonEntity_vtable;
extern QuadwordPair D_00716F60;
extern QuadwordPair D_00716F80;
extern QuadwordPair D_00716FA0;

void CannonEntity_delete(CannonEntity *self) {
    void *temp_s0;

    self->vtable = &CannonEntity_vtable;
    temp_s0 = self->states;
    if (temp_s0 != NULL) {
        EntityStateMachineHandle_destruct(temp_s0);
        _ZdlPv(temp_s0);
    }
    Scene_deleteModel(SceneManager_find(getSceneManager(), COPY_QUADWORD_PAIR(D_00716F60)), (s32)self->standModel);
    Scene_deleteModel(SceneManager_find(getSceneManager(), COPY_QUADWORD_PAIR(D_00716F80)), (s32)self->bodyModel);
    Scene_deleteModel(SceneManager_find(getSceneManager(), COPY_QUADWORD_PAIR(D_00716FA0)), (s32)self->barrelModel);
    self->vtable = &Entity_vtable;
    _ZdlPv(self);
}
