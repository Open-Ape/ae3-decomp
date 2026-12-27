#include "common.h"
#include "m2c_macros.h"
#include "quadword_pair.h"
#include "game/entity/MatTriggerEntity.h"

void _ZdlPv(void *);
M2C_UNK Scene_deleteModel(s32, s32);
s32 getSceneManager();
s32 SceneManager_find(s32, QuadwordPair);
void MessagePipe_destruct(void *);
M2C_UNK MatTriggerPart_destruct(void *);
extern M2C_UNK Entity_vtable;
extern M2C_UNK MatTriggerEntity_vtable;
extern QuadwordPair D_007197C0;
extern QuadwordPair D_007197E0;

void MatTriggerEntity_delete(MatTriggerEntity *self) {
    self->vtable = &MatTriggerEntity_vtable;
    if ((s32)self->model != 0) {
        Scene_deleteModel(SceneManager_find(getSceneManager(), COPY_QUADWORD_PAIR(D_007197C0)), (s32)self->model);
    }
    if ((s32)self->secondModel != 0) {
        Scene_deleteModel(SceneManager_find(getSceneManager(), COPY_QUADWORD_PAIR(D_007197E0)), (s32)self->secondModel);
    }
    MessagePipe_destruct(&self->messages[0]);
    MatTriggerPart_destruct((u8 *)self + 0x58);
    self->vtable = &Entity_vtable;
    _ZdlPv(self);
}
