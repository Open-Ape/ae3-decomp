#include "common.h"
#include "m2c_macros.h"
#include "quadword_pair.h"
#include "game/entity/TieEntity.h"

void _ZdlPv(void *);
M2C_UNK Scene_deleteModel(s32, s32);
s32 getSceneManager();
s32 SceneManager_find(s32, QuadwordPair);
void MessagePipe_destruct(void *);
M2C_UNK TieTrigger_destruct(void *);
M2C_UNK vector_deleteEach_TieEntityJoint(s32, s32, M2C_UNK);
M2C_UNK vector_free_TieEntityJoint(s32, s32);
extern M2C_UNK Entity_vtable;
extern M2C_UNK TieEntity_vtable;
extern QuadwordPair D_0071CDA0;

void TieEntity_delete(TieEntity *self) {
    s32 temp_t7;

    self->vtable = &TieEntity_vtable;
    if ((s32)self->model != 0) {
        Scene_deleteModel(SceneManager_find(getSceneManager(), COPY_QUADWORD_PAIR(D_0071CDA0)), (s32)self->model);
    }
    vector_deleteEach_TieEntityJoint((s32)self->joints.begin, (s32)self->joints.end, 0);
    MessagePipe_destruct(&self->messages[0]);
    TieTrigger_destruct((u8 *)self + 0x1B4);
    temp_t7 = (s32)self->joints.begin;
    vector_free_TieEntityJoint(temp_t7, (s32) ((s32)self->joints.limit - temp_t7) >> 2);
    self->vtable = &Entity_vtable;
    _ZdlPv(self);
}
