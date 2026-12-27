#include "common.h"
#include "m2c_macros.h"
#include "quadword_pair.h"
#include "game/entity/BulletEntity_Cannon.h"

void _ZdlPv(void *);
M2C_UNK Scene_deleteModel(s32, s32);
s32 getSceneManager();
s32 SceneManager_find(s32, QuadwordPair);
extern M2C_UNK Entity_vtable;
extern M2C_UNK BulletEntity_Cannon_vtable;
extern QuadwordPair D_00716930;

/* Destroys a cannon ball with its model and frees its memory. */
void BulletEntity_Cannon_delete(BulletEntity_Cannon *self) {
    self->vtable = &BulletEntity_Cannon_vtable;
    if ((s32)self->model != 0) {
        Scene_deleteModel(SceneManager_find(getSceneManager(), COPY_QUADWORD_PAIR(D_00716930)), (s32)self->model);
    }
    self->vtable = &Entity_vtable;
    _ZdlPv(self);
}
