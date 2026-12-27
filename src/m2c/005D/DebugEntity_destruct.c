#include "common.h"
#include "m2c_macros.h"
#include "game/entity/DebugEntity.h"

M2C_UNK FileReader_endPreload(s32);
s32 fileReader();
M2C_UNK Scene_deleteModel(s32, s32);
s32 getSceneManager();
s32 SceneManager_getFirst(s32);
M2C_UNK DebugTrigger_destruct(void *);
extern M2C_UNK Entity_vtable;
extern M2C_UNK DebugEntity_vtable;

void DebugEntity_destruct(DebugEntity *self) {
    self->vtable = &DebugEntity_vtable;
    FileReader_endPreload(fileReader());
    Scene_deleteModel(SceneManager_getFirst(getSceneManager()), (s32)self->model);
    DebugTrigger_destruct((u8 *)self + 0x58);
    self->vtable = &Entity_vtable;
}
