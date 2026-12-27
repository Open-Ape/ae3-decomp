#include "common.h"
#include "m2c_macros.h"
#include "game/entity/DebugEntity.h"

M2C_UNK FileReader_endPreload();
s32 fileReader();
M2C_UNK Scene_deleteModel();
void *getSceneManager();
s32 SceneManager_getFirst();
M2C_UNK operator_delete();
M2C_UNK DebugTrigger_destruct();
extern M2C_UNK Entity_vtable;
extern M2C_UNK DebugEntity_vtable;

void DebugEntity_delete(DebugEntity *self) {
    M2C_UNK **var_s0;

    self->vtable = &DebugEntity_vtable;
    var_s0 = self;
    FileReader_endPreload(fileReader());
    Scene_deleteModel(SceneManager_getFirst(getSceneManager()), M2C_FIELD(var_s0, s32 *, 0x180));
    DebugTrigger_destruct((u8 *)var_s0 + 0x58);
    M2C_FIELD(var_s0, M2C_UNK **, 0) = &Entity_vtable;
    operator_delete(var_s0);
    return;
}
