#include "common.h"
#include "m2c_macros.h"
#include "game/entity/MGSBombEntity.h"

M2C_UNK Scene_deleteModel();
s32 getSceneManager();
s32 SceneManager_find();
M2C_UNK Octaword_fromText();
M2C_UNK operator_delete();
M2C_UNK MGSBombEntity_removeFromList();
extern M2C_UNK Entity_vtable;
extern M2C_UNK MGSBombEntity_vtable;
extern M2C_UNK D_006F9918;

void MGSBombEntity_delete(MGSBombEntity *self) {
    u8 sp[0x20];
    s32 temp_s0;

    self->vtable = &MGSBombEntity_vtable;
    if ((s32)self->model != 0) {
        temp_s0 = getSceneManager();
        Octaword_fromText(sp, &D_006F9918);
        Scene_deleteModel(SceneManager_find(temp_s0, sp), (s32)self->model);
    }
    MGSBombEntity_removeFromList(self);
    self->vtable = &Entity_vtable;
    operator_delete(self);
}
