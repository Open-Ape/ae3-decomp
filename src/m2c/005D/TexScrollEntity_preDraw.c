#include "common.h"
#include "game/entity/TexScrollEntity.h"

s32 Scene_findModel(s32, void *);
s32 getSceneManager();
s32 SceneManager_getFirst(s32);

void TexScrollEntity_preDraw(TexScrollEntity *self) {
    if ((s32)self->target == 0) {
        *(s32 *)&self->target = Scene_findModel(SceneManager_getFirst(getSceneManager()), &self->targetName);
    }
}
